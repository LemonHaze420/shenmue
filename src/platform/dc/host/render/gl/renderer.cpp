#define GL_GLEXT_PROTOTYPES 1
#include "renderer.hpp"
#include "renderer_types.hpp"
#include "shaders.hpp"
#include "platform/host.hpp"
#include "platform/dc/host/render/host_mt7.h"
#include "platform/dc/host/render/native_sampling.hpp"
#include <SDL.h>
#include <GL/gl.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace shenmue::host::gl {
namespace {

constexpr unsigned Width = 640, Height = 480;
constexpr unsigned FragmentCapacity = Width * Height * 8;
constexpr unsigned Coverage = 1, Parity = 2, Receiver = 128;
std::unordered_map<unsigned, TextureResource> textures;
GLuint framebuffer, colourTarget, depthTarget, copyFramebuffer, copies[2];
GLuint programs[5], vao, vertices, constants[2], lists[2];
bool sorting;
unsigned drawCount;
std::vector<GatherDraw> gatherDraws;
std::array<std::int32_t, 4> sortClip{0, 0, Width - 1, Height - 1};
SDL_Window *window;
SDL_GLContext context;

void Require(bool condition, const char *message) {
    if (!condition)
        throw std::runtime_error(message);
}
class CommandReader {
    const unsigned char *position;
    std::size_t remaining;

  public:
    CommandReader(const void *data, std::size_t bytes) : position(static_cast<const unsigned char *>(data)), remaining(bytes) {
    }
    const void *ReadBytes(std::size_t bytes) {
        Require(bytes <= remaining, "Truncated render command");
        const void *result = position;
        position += bytes;
        remaining -= bytes;
        return result;
    }
    template <class T> T Read() {
        T value;
        std::memcpy(&value, ReadBytes(sizeof(value)), sizeof(value));
        return value;
    }
    std::size_t RemainingBytes() const {
        return remaining;
    }
    const void *CurrentData() const {
        return position;
    }
};
GLuint CompileShader(GLenum type, const std::string &source) {
    const GLuint object = glCreateShader(type);
    const char *text = source.c_str();
    glShaderSource(object, 1, &text, nullptr);
    glCompileShader(object);
    GLint ready;
    glGetShaderiv(object, GL_COMPILE_STATUS, &ready);
    if (!ready) {
        char message[4096]{};
        glGetShaderInfoLog(object, sizeof(message), nullptr, message);
        glDeleteShader(object);
        throw std::runtime_error(message);
    }
    return object;
}
GLuint CreateShaderProgram(const char *vertex, const std::string &fragment, const char *geometry = nullptr) {
    const GLuint result = glCreateProgram();
    const std::string prefix = std::string(shader::Version) + shader::Constants;
    std::vector<GLuint> stages{CompileShader(GL_VERTEX_SHADER, prefix + vertex), CompileShader(GL_FRAGMENT_SHADER, fragment)};
    if (geometry)
        stages.push_back(CompileShader(GL_GEOMETRY_SHADER, prefix + geometry));
    for (GLuint stage : stages)
        glAttachShader(result, stage);
    glLinkProgram(result);
    for (GLuint stage : stages)
        glDeleteShader(stage);
    GLint ready;
    glGetProgramiv(result, GL_LINK_STATUS, &ready);
    if (!ready) {
        char message[4096]{};
        glGetProgramInfoLog(result, sizeof(message), nullptr, message);
        glDeleteProgram(result);
        throw std::runtime_error(message);
    }
    return result;
}
void CreateFramebuffer(GLuint &object, GLuint *attachments, bool renderbuffers) {
    glGenFramebuffers(1, &object);
    glBindFramebuffer(GL_FRAMEBUFFER, object);
    for (unsigned index = 0; index < 2; ++index) {
        const GLenum format = index ? GL_DEPTH32F_STENCIL8 : GL_RGBA8;
        const GLenum attachment = index ? GL_DEPTH_STENCIL_ATTACHMENT : GL_COLOR_ATTACHMENT0;
        if (renderbuffers) {
            glGenRenderbuffers(1, &attachments[index]);
            glBindRenderbuffer(GL_RENDERBUFFER, attachments[index]);
            glRenderbufferStorage(GL_RENDERBUFFER, format, Width, Height);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, attachment, GL_RENDERBUFFER, attachments[index]);
        } else {
            glGenTextures(1, &attachments[index]);
            glActiveTexture(GL_TEXTURE1 + index);
            glBindTexture(GL_TEXTURE_2D, attachments[index]);
            glTexStorage2D(GL_TEXTURE_2D, 1, format, Width, Height);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glFramebufferTexture2D(GL_FRAMEBUFFER, attachment, GL_TEXTURE_2D, attachments[index], 0);
        }
    }
    Require(glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE, "Incomplete render target");
}
void InitializeResources() {
    const std::string prefix = std::string(shader::Version) + shader::Constants;
    programs[0] = CreateShaderProgram(shader::Vertex, prefix + shader::Material, shader::Geometry);
    programs[1] = CreateShaderProgram(shader::Vertex, prefix + "#define GATHER\n" + shader::FragmentStorage + shader::Material, shader::Geometry);
    programs[2] = CreateShaderProgram(shader::Fullscreen, std::string(shader::Version) + shader::FragmentStorage + shader::Resolve);
    programs[3] = CreateShaderProgram(shader::Volume, std::string(shader::Version) + shader::NoColour);
    programs[4] = CreateShaderProgram(shader::Fullscreen, std::string(shader::Version) + shader::NoColour);
    GLuint attachments[2];
    CreateFramebuffer(framebuffer, attachments, true);
    colourTarget = attachments[0];
    depthTarget = attachments[1];
    CreateFramebuffer(copyFramebuffer, copies, false);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glActiveTexture(GL_TEXTURE0);
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vertices);
    glBindBuffer(GL_ARRAY_BUFFER, vertices);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(S2HostMT7Vertex), nullptr);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(S2HostMT7Vertex), reinterpret_cast<void *>(16));
    glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT, sizeof(S2HostMT7Vertex), reinterpret_cast<void *>(24));
    glVertexAttribIPointer(3, 1, GL_UNSIGNED_INT, sizeof(S2HostMT7Vertex), reinterpret_cast<void *>(28));
    for (unsigned index = 0; index < 4; ++index)
        glEnableVertexAttribArray(index);
    glGenBuffers(2, constants);
    for (unsigned index = 0; index < 2; ++index) {
        glBindBuffer(GL_UNIFORM_BUFFER, constants[index]);
        glBufferData(GL_UNIFORM_BUFFER, index ? sizeof(Fog) : sizeof(DrawConstants), nullptr, GL_STREAM_DRAW);
        glBindBufferBase(GL_UNIFORM_BUFFER, index, constants[index]);
    }
    glGenBuffers(2, lists);
    for (unsigned index = 0; index < 2; ++index) {
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, lists[index]);
        glBufferData(GL_SHADER_STORAGE_BUFFER, index ? FragmentCapacity * 48 : (1 + Width * Height) * sizeof(unsigned), nullptr, GL_DYNAMIC_COPY);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, index, lists[index]);
    }
    for (unsigned index = 1; index <= 2; ++index) {
        glUseProgram(programs[index]);
        glUniform1ui(8, Width);
    }
    glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);
    glViewport(0, 0, Width, Height);
    glFrontFace(GL_CW);
    glClearDepth(0);
    glClearStencil(0);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}
void ExecuteDraw(CommandReader &packet);
void ClearFragments() {
    const unsigned zero = 0;
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, lists[0]);
    glClearBufferData(GL_SHADER_STORAGE_BUFFER, GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, &zero);
    glMemoryBarrier(GL_BUFFER_UPDATE_BARRIER_BIT | GL_SHADER_STORAGE_BARRIER_BIT);
}
void BeginFragmentGather() {
    Require(!sorting, "Nested translucent pass");
    ClearFragments();
    gatherDraws.clear();
    sortClip = {0, 0, Width - 1, Height - 1};
    sorting = true;
    drawCount = 0;
}
unsigned ReadFragmentCount() {
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_BUFFER_UPDATE_BARRIER_BIT);
    unsigned count;
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, lists[0]);
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(count), &count);
    return count;
}
void ResolveFragments(const std::array<std::int32_t, 4> &clip) {
    glEnable(GL_SCISSOR_TEST);
    glScissor(clip[0], Height - clip[3] - 1, clip[2] - clip[0] + 1, clip[3] - clip[1] + 1);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glDisable(GL_STENCIL_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_ALWAYS);
    glUseProgram(programs[2]);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_BUFFER_UPDATE_BARRIER_BIT);
}
void GatherTileFragments(const std::array<std::int32_t, 4> &clip) {
    ClearFragments();
    sortClip = clip;
    for (const GatherDraw &draw : gatherDraws) {
        CommandReader packet(draw.data, draw.bytes);
        ExecuteDraw(packet);
    }
    if (ReadFragmentCount() < FragmentCapacity) {
        ResolveFragments(clip);
        return;
    }
    const unsigned axis = clip[2] - clip[0] >= clip[3] - clip[1] ? 0 : 1;
    Require(clip[axis] < clip[axis + 2], "Too many translucent fragments at one pixel");
    const int middle = clip[axis] + (clip[axis + 2] - clip[axis]) / 2;
    auto first = clip, second = clip;
    first[axis + 2] = middle;
    second[axis] = middle + 1;
    GatherTileFragments(first);
    GatherTileFragments(second);
}
void ResolveTranslucentPass() {
    Require(sorting, "Unbalanced translucent pass");
    const unsigned count = ReadFragmentCount();
    if (drawCount) {
        glDisable(GL_SCISSOR_TEST);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, copyFramebuffer);
        glBlitFramebuffer(0, 0, Width, Height, 0, 0, Width, Height, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
        if (count < FragmentCapacity)
            ResolveFragments(sortClip);
        else
            GatherTileFragments(sortClip);
    }
    gatherDraws.clear();
    sorting = false;
}
GLenum BlendFactor(unsigned mode, bool destination, bool alpha) {
    constexpr GLenum factors[]{
        GL_ZERO, GL_ONE, GL_DST_COLOR, GL_ONE_MINUS_DST_COLOR, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_DST_ALPHA, GL_ONE_MINUS_DST_ALPHA};
    if (mode == 2 || mode == 3) {
        if (alpha)
            return destination ? (mode == 2 ? GL_SRC_ALPHA : GL_ONE_MINUS_SRC_ALPHA) : (mode == 2 ? GL_DST_ALPHA : GL_ONE_MINUS_DST_ALPHA);
        if (destination)
            return mode == 2 ? GL_SRC_COLOR : GL_ONE_MINUS_SRC_COLOR;
    }
    return factors[mode & 7];
}
void SetCullAndScissor(unsigned isp, const std::int32_t *clip) {
    const unsigned cull = (isp >> 27) & 3;
    if (cull < 2)
        glDisable(GL_CULL_FACE);
    else {
        glEnable(GL_CULL_FACE);
        glCullFace(cull == 2 ? GL_BACK : GL_FRONT);
    }
    const int left = sorting ? std::max(clip[0], sortClip[0]) : clip[0];
    const int top = sorting ? std::max(clip[1], sortClip[1]) : clip[1];
    const int right = sorting ? std::min(clip[2], sortClip[2]) : clip[2];
    const int bottom = sorting ? std::min(clip[3], sortClip[3]) : clip[3];
    glEnable(GL_SCISSOR_TEST);
    glScissor(left, Height - bottom - 1, std::max(0, right - left + 1), std::max(0, bottom - top + 1));
}
void ExecuteDraw(CommandReader &packet) {
    const Draw draw = packet.Read<Draw>();
    const Fog fog = packet.Read<Fog>();
    Require(draw.count <= MaximumFrameBytes / sizeof(S2HostMT7Vertex), "Invalid vertex count");
    const auto bytes = std::size_t(draw.count) * sizeof(S2HostMT7Vertex);
    const void *data = packet.ReadBytes(bytes);
    glBindBuffer(GL_ARRAY_BUFFER, vertices);
    glBufferData(GL_ARRAY_BUFFER, bytes, data, GL_STREAM_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, constants[0]);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(draw.constants), &draw.constants);
    glBindBuffer(GL_UNIFORM_BUFFER, constants[1]);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(fog), &fog);
    glUseProgram(programs[sorting ? 1 : 0]);
    glActiveTexture(GL_TEXTURE0);
    if (draw.texture) {
        const auto found = textures.find(draw.texture);
        Require(found != textures.end(), "Missing texture");
        const TextureResource &texture = found->second;
        glBindTexture(GL_TEXTURE_2D, texture.object);
        native_sampling::Plan plan{};
        Require(native_sampling::Describe(texture.levels, draw.constants.tsp, plan, draw.constants.flags & 128) == native_sampling::Result::Accepted,
            "Unsupported native sampling mode");
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
            plan.trilinear    ? GL_LINEAR_MIPMAP_LINEAR :
                plan.bilinear ? GL_LINEAR_MIPMAP_NEAREST :
                                GL_NEAREST_MIPMAP_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, plan.bilinear ? GL_LINEAR : GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, plan.maximumLod);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, plan.lodBias);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
            draw.constants.tsp & 65536      ? GL_CLAMP_TO_EDGE :
                draw.constants.tsp & 262144 ? GL_MIRRORED_REPEAT :
                                              GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
            draw.constants.tsp & 32768      ? GL_CLAMP_TO_EDGE :
                draw.constants.tsp & 131072 ? GL_MIRRORED_REPEAT :
                                              GL_REPEAT);
    } else
        glBindTexture(GL_TEXTURE_2D, 0);
    const unsigned list = (draw.pcw >> 24) & 7;
    if (sorting) {
        glUniform1ui(4, draw.submission);
        glUniform1ui(5, draw.isp);
        ++drawCount;
    }
    if (list == 2 && !sorting) {
        glEnable(GL_BLEND);
        const unsigned source = draw.constants.tsp >> 29, destination = (draw.constants.tsp >> 26) & 7;
        glBlendFuncSeparate(
            BlendFactor(source, false, false), BlendFactor(destination, true, false), BlendFactor(source, false, true), BlendFactor(destination, true, true));
    } else
        glDisable(GL_BLEND);
    glColorMask(!sorting, !sorting, !sorting, !sorting);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(!sorting && !draw.shaded && !(draw.isp & (1u << 26)));
    glDepthFunc(draw.shaded ? GL_EQUAL : sorting || list == 4 ? GL_GEQUAL : GL_NEVER + (draw.isp >> 29));
    if (list == 0 || list == 4) {
        glEnable(GL_STENCIL_TEST);
        glStencilMask(draw.shaded ? 0 : Receiver);
        glStencilFunc(draw.shaded ? GL_EQUAL : GL_ALWAYS, draw.shaded ? Coverage | Receiver : draw.pcw & Receiver, draw.shaded ? Coverage | Receiver : 255);
        glStencilOp(GL_KEEP, GL_KEEP, draw.shaded ? GL_KEEP : GL_REPLACE);
    } else
        glDisable(GL_STENCIL_TEST);
    SetCullAndScissor(draw.isp, draw.clip);
    glDrawArrays(draw.primitive & 8 ? GL_TRIANGLES : GL_TRIANGLE_STRIP, 0, draw.count);
}
void DrawModifierVolume(CommandReader &packet) {
    const Modifier modifier = packet.Read<Modifier>();
    Require(modifier.count <= MaximumFrameBytes / sizeof(S2HostMT7Vertex), "Invalid modifier count");
    const auto bytes = std::size_t(modifier.count) * sizeof(S2HostMT7Vertex);
    const void *data = packet.ReadBytes(bytes);
    const DrawConstants values{float(modifier.width), float(modifier.height), 1, 0, 0, 1, modifier.depthScale, 0};
    glBindBuffer(GL_UNIFORM_BUFFER, constants[0]);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(values), &values);
    glBindBuffer(GL_ARRAY_BUFFER, vertices);
    glBufferData(GL_ARRAY_BUFFER, bytes, data, GL_STREAM_DRAW);
    glUseProgram(programs[3]);
    glDisable(GL_BLEND);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_GEQUAL);
    glDepthMask(GL_FALSE);
    glEnable(GL_STENCIL_TEST);
    glStencilMask(Parity);
    glStencilFunc(GL_ALWAYS, 0, 255);
    glStencilOp(GL_KEEP, GL_KEEP, GL_INVERT);
    SetCullAndScissor(modifier.isp, modifier.clip);
    glDrawArrays(GL_TRIANGLES, 0, modifier.count);
    const unsigned instruction = modifier.isp >> 29;
    if (instruction) {
        Require(instruction <= 2, "Invalid modifier instruction");
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        glUseProgram(programs[4]);
        glStencilMask(Coverage);
        glStencilFunc(GL_EQUAL, Parity | (instruction == 1 ? Coverage : 0), Parity);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glStencilMask(Parity);
        glStencilFunc(GL_ALWAYS, 0, 255);
        glStencilOp(GL_KEEP, GL_KEEP, GL_ZERO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
    }
}
void UploadTexture(CommandReader &packet) {
    const Texture texture = packet.Read<Texture>();
    Require(texture.id && texture.levels && texture.levels <= 16 && !textures.count(texture.id), "Invalid texture header");
    GLuint object;
    glGenTextures(1, &object);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, object);
    unsigned width = 0, height = 0;
    for (unsigned level = 0; level < texture.levels; ++level) {
        const Mip mip = packet.Read<Mip>();
        Require(mip.width && mip.height && std::uint64_t(mip.width) * mip.height * 4 == mip.bytes, "Invalid mip level");
        const void *data = packet.ReadBytes(mip.bytes);
        if (!level) {
            width = mip.width;
            height = mip.height;
            Require(texture.levels <= 1u + unsigned(std::numeric_limits<unsigned>::digits - __builtin_clz(std::max(width, height)) - 1), "Invalid mip count");
            glTexStorage2D(GL_TEXTURE_2D, texture.levels, GL_RGBA8, width, height);
        } else
            Require(mip.width == std::max(1u, width >> level) && mip.height == std::max(1u, height >> level), "Invalid mip dimensions");
        glTexSubImage2D(GL_TEXTURE_2D, level, 0, 0, mip.width, mip.height, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }
    textures.emplace(texture.id, TextureResource{object, texture.levels});
}
void PresentFramebuffer(CommandReader &packet, Capture *capture) {
    Require(!sorting, "Unfinished translucent pass");
    const unsigned readback = packet.Read<unsigned>();
    Require(glGetError() == GL_NO_ERROR, "OpenGL rendering failed");
    if (readback) {
        Require(capture, "Missing readback buffer");
        capture->image = {Width, Height, Width * Height * 4};
        auto &image = capture->pixels;
        image.resize(capture->image.bytes);
        glReadPixels(0, 0, Width, Height, GL_RGBA, GL_UNSIGNED_BYTE, image.data());
        for (unsigned row = 0; row < Height / 2; ++row)
            std::swap_ranges(image.begin() + row * Width * 4, image.begin() + (row + 1) * Width * 4, image.begin() + (Height - row - 1) * Width * 4);
        for (std::size_t index = 3; index < image.size(); index += 4)
            image[index] = 255;
    }
    glDisable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    int width, height;
    SDL_GL_GetDrawableSize(window, &width, &height);
    glBlitFramebuffer(0, 0, Width, Height, 0, 0, width, height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    SDL_GL_SwapWindow(window);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    glDepthMask(GL_TRUE);
    glStencilMask(255);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}
} // namespace

bool IsRendererReady() {
    return context != nullptr;
}

bool OpenRenderer(const char *title) {
    if (IsRendererReady())
        return true;
    if (!shenmue::host::Initialize())
        return false;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    window = static_cast<SDL_Window *>(CreateWindow(Width, Height, title));
    if (!window)
        return false;
    SDL_SetWindowTitle(window, title);
    context = SDL_GL_CreateContext(window);
    if (!context) {
        std::fprintf(stderr, "Cannot create OpenGL 4.5 context: %s\n", SDL_GetError());
        return false;
    }
    SDL_GL_SetSwapInterval(0);
    std::fprintf(stderr, "OpenGL renderer: %s\n", reinterpret_cast<const char *>(glGetString(GL_RENDERER)));
    try {
        InitializeResources();
    } catch (const std::exception &error) {
        std::fprintf(stderr, "OpenGL renderer: %s\n", error.what());
        SDL_GL_DeleteContext(context);
        context = nullptr;
        return false;
    }
    std::atexit(CloseRenderer);
    return true;
}

bool RenderFrame(std::vector<std::uint8_t> &commands, Capture *capture) {
    try {
        CommandReader frame(commands.data(), commands.size());
        while (frame.RemainingBytes()) {
            const Header header = frame.Read<Header>();
            CommandReader packet(frame.ReadBytes(header.bytes), header.bytes);
            switch (header.command) {
            case Command::Texture:
                UploadTexture(packet);
                break;
            case Command::DeleteTexture: {
                const unsigned id = packet.Read<unsigned>();
                const auto found = textures.find(id);
                Require(found != textures.end(), "Deleting unknown texture");
                glDeleteTextures(1, &found->second.object);
                textures.erase(found);
                break;
            }
            case Command::Draw:
                if (sorting)
                    gatherDraws.push_back({packet.CurrentData(), packet.RemainingBytes()});
                ExecuteDraw(packet);
                break;
            case Command::Clear: {
                const unsigned colour = packet.Read<unsigned>();
                glClearColor(float((colour >> 16) & 255) / 255, float((colour >> 8) & 255) / 255, float(colour & 255) / 255, 1);
                break;
            }
            case Command::Present:
                PresentFramebuffer(packet, capture);
                break;
            case Command::BeginShadows:
                glDisable(GL_SCISSOR_TEST);
                glStencilMask(255);
                glClear(GL_STENCIL_BUFFER_BIT);
                break;
            case Command::Modifier:
                DrawModifierVolume(packet);
                break;
            case Command::BeginSort:
                BeginFragmentGather();
                break;
            case Command::EndSort:
                ResolveTranslucentPass();
                break;
            case Command::Stop:
                return false;
            default:
                throw std::runtime_error("Unknown render command");
            }
            Require(!packet.RemainingBytes(), "Unexpected render command data");
        }
        return true;
    } catch (const std::exception &error) {
        std::fprintf(stderr, "OpenGL renderer: %s\n", error.what());
        return false;
    }
}

void CloseRenderer() {
    if (!context)
        return;
    for (const auto &[id, texture] : textures)
        glDeleteTextures(1, &texture.object);
    glDeleteProgram(programs[0]);
    glDeleteProgram(programs[1]);
    glDeleteProgram(programs[2]);
    glDeleteProgram(programs[3]);
    glDeleteProgram(programs[4]);
    glDeleteBuffers(1, &vertices);
    glDeleteBuffers(2, constants);
    glDeleteBuffers(2, lists);
    glDeleteVertexArrays(1, &vao);
    glDeleteTextures(2, copies);
    const GLuint targets[]{colourTarget, depthTarget};
    glDeleteRenderbuffers(2, targets);
    glDeleteFramebuffers(1, &framebuffer);
    glDeleteFramebuffers(1, &copyFramebuffer);
    SDL_GL_DeleteContext(context);
    context = nullptr;
    textures.clear();
    gatherDraws.clear();
    sorting = false;
}
} // namespace shenmue::host::gl
