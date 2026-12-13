#include "internal.hpp"
#include <vkd3d_shader.h>
#include <cstdio>
#include <cstring>

using namespace shenmue::gl;

namespace {
HRESULT TranslateShaderToSpirv(const void *data, SIZE_T size, GLenum stage, ID3D11VertexShader **out) {
    *out = nullptr;
    vkd3d_shader_scan_combined_resource_sampler_info pairs{};
    pairs.type = VKD3D_SHADER_STRUCTURE_TYPE_SCAN_COMBINED_RESOURCE_SAMPLER_INFO;
    vkd3d_shader_scan_descriptor_info descriptors{};
    descriptors.type = VKD3D_SHADER_STRUCTURE_TYPE_SCAN_DESCRIPTOR_INFO;
    descriptors.next = &pairs;
    vkd3d_shader_compile_info info{};
    info.type = VKD3D_SHADER_STRUCTURE_TYPE_COMPILE_INFO;
    info.next = &descriptors;
    info.source = {.code = data, .size = size};
    info.source_type = VKD3D_SHADER_SOURCE_DXBC_TPF;
    info.target_type = VKD3D_SHADER_TARGET_SPIRV_BINARY;
    info.log_level = VKD3D_SHADER_LOG_ERROR;
    if (vkd3d_shader_scan(&info, nullptr) < 0)
        return E_INVALIDARG;

    std::unique_ptr<ID3D11VertexShader> shader(new ID3D11VertexShader);
    shader->stage = stage;
    const UINT base = stage == GL_VERTEX_SHADER ? 0 : 16;
    std::vector<vkd3d_shader_resource_binding> bindings;
    std::vector<vkd3d_shader_combined_resource_sampler> combined;
    for (UINT i = 0; i < descriptors.descriptor_count; ++i) {
        const vkd3d_shader_descriptor_info &d = descriptors.descriptors[i];
        const UINT slot = d.register_index;
        const bool buffer = d.resource_type == VKD3D_SHADER_RESOURCE_BUFFER;
        if (d.type == VKD3D_SHADER_DESCRIPTOR_TYPE_SAMPLER)
            continue;
        if (d.type == VKD3D_SHADER_DESCRIPTOR_TYPE_SRV) {
            for (UINT j = 0; j < pairs.combined_sampler_count; ++j) {
                const vkd3d_shader_combined_resource_sampler_info &pair = pairs.combined_samplers[j];
                if (pair.resource_index != slot)
                    continue;
                const UINT unit = base + UINT(combined.size());
                shader->textures.push_back({.slot = slot, .sampler = pair.sampler_index, .unit = unit, .buffer = buffer});
                combined.push_back({.resource_space = 0,
                    .resource_index = slot,
                    .sampler_space = 0,
                    .sampler_index = pair.sampler_index,
                    .shader_visibility = VKD3D_SHADER_VISIBILITY_ALL,
                    .flags = buffer ? VKD3D_SHADER_BINDING_FLAG_BUFFER : VKD3D_SHADER_BINDING_FLAG_IMAGE,
                    .binding = {.set = 0, .binding = unit, .count = 1}});
            }
            continue;
        }
        const bool constant = d.type == VKD3D_SHADER_DESCRIPTOR_TYPE_CBV;
        if (constant)
            shader->constants.push_back(slot);
        else
            shader->images.push_back(slot);
        bindings.push_back({.type = d.type,
            .register_space = 0,
            .register_index = slot,
            .shader_visibility = VKD3D_SHADER_VISIBILITY_ALL,
            .flags = (constant || buffer) ? VKD3D_SHADER_BINDING_FLAG_BUFFER : VKD3D_SHADER_BINDING_FLAG_IMAGE,
            .binding = {.set = 0, .binding = constant ? base + slot : slot, .count = 1}});
    }
    vkd3d_shader_free_scan_combined_resource_sampler_info(&pairs);
    vkd3d_shader_free_scan_descriptor_info(&descriptors);
    for (const Binding &binding : shader->textures)
        if (binding.slot >= 32 || binding.unit >= base + 16)
            return E_INVALIDARG;
    for (UINT slot : shader->constants)
        if (slot >= 16)
            return E_INVALIDARG;
    for (UINT slot : shader->images)
        if (slot >= 8)
            return E_INVALIDARG;
    vkd3d_shader_spirv_target_info target{};
    target.type = VKD3D_SHADER_STRUCTURE_TYPE_SPIRV_TARGET_INFO;
    target.environment = VKD3D_SHADER_SPIRV_ENVIRONMENT_OPENGL_4_5;
    vkd3d_shader_interface_info interfaceInfo{};
    interfaceInfo.type = VKD3D_SHADER_STRUCTURE_TYPE_INTERFACE_INFO;
    interfaceInfo.next = &target;
    interfaceInfo.bindings = bindings.data();
    interfaceInfo.binding_count = UINT(bindings.size());
    interfaceInfo.combined_samplers = combined.data();
    interfaceInfo.combined_sampler_count = UINT(combined.size());
    info.next = &interfaceInfo;
    const vkd3d_shader_compile_option origin = {
        .name = VKD3D_SHADER_COMPILE_OPTION_FRAGMENT_COORDINATE_ORIGIN, .value = VKD3D_SHADER_COMPILE_OPTION_FRAGMENT_COORDINATE_ORIGIN_LOWER_LEFT};
    info.options = &origin;
    info.option_count = 1;
    char *messages = nullptr;
    vkd3d_shader_code code{};
    int result = vkd3d_shader_compile(&info, &code, &messages);
    if (messages) {
        std::fputs(messages, stderr);
        vkd3d_shader_free_messages(messages);
    }
    if (result < 0)
        return E_FAIL;
    shader->words.resize(code.size / 4);
    std::memcpy(shader->words.data(), code.code, code.size);
    vkd3d_shader_free_shader_code(&code);
    *out = shader.release();
    return S_OK;
}
} // namespace

GLuint shenmue::gl::GetOrCreateProgram(ID3D11VertexShader *shader) {
    if (!shader || shader->program || shader->words.empty())
        return shader ? shader->program : 0;
    const GLuint object = glCreateShader(shader->stage);
    glShaderBinary(1, &object, GL_SHADER_BINARY_FORMAT_SPIR_V, shader->words.data(), GLsizei(shader->words.size() * 4));
    shader->words.clear();
    renderer.specialize(object, "main", 0, nullptr, nullptr);
    GLint ok = 0;
    glGetShaderiv(object, GL_COMPILE_STATUS, &ok);
    char log[2048]{};
    if (ok) {
        shader->program = glCreateProgram();
        glProgramParameteri(shader->program, GL_PROGRAM_SEPARABLE, GL_TRUE);
        glAttachShader(shader->program, object);
        glLinkProgram(shader->program);
        glDetachShader(shader->program, object);
        glGetProgramiv(shader->program, GL_LINK_STATUS, &ok);
        if (!ok) {
            glGetProgramInfoLog(shader->program, sizeof(log), nullptr, log);
            glDeleteProgram(shader->program);
            shader->program = 0;
        }
    } else
        glGetShaderInfoLog(object, sizeof(log), nullptr, log);
    glDeleteShader(object);
    if (!ok)
        std::fprintf(stderr, "OpenGL shader compilation failed: %s\n", log);
    return shader->program;
}
ID3D11VertexShader::~ID3D11VertexShader() {
    if (program)
        QueueCommand([id = program] { glDeleteProgram(id); });
}
HRESULT ID3D11Device::CreateVertexShader(const void *data, SIZE_T size, void *, ID3D11VertexShader **out) {
    return TranslateShaderToSpirv(data, size, GL_VERTEX_SHADER, out);
}
HRESULT ID3D11Device::CreatePixelShader(const void *data, SIZE_T size, void *, ID3D11PixelShader **out) {
    return TranslateShaderToSpirv(data, size, GL_FRAGMENT_SHADER, out);
}
HRESULT ID3D11Device::CreateComputeShader(const void *data, SIZE_T size, void *, ID3D11ComputeShader **out) {
    return TranslateShaderToSpirv(data, size, GL_COMPUTE_SHADER, out);
}
HRESULT ID3D11Device::CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC *items, UINT count, const void *data, SIZE_T size, ID3D11InputLayout **out) {
    vkd3d_shader_code code{.code = data, .size = size};
    vkd3d_shader_signature signature{};
    if (vkd3d_shader_parse_input_signature(&code, &signature, nullptr) < 0)
        return E_FAIL;
    ID3D11InputLayout *layout = new ID3D11InputLayout;
    for (UINT i = 0; i < count; ++i) {
        const D3D11_INPUT_ELEMENT_DESC &e = items[i];
        if (!e.SemanticName)
            continue;
        const vkd3d_shader_signature_element *input = vkd3d_shader_find_signature_element(&signature, e.SemanticName, e.SemanticIndex, 0);
        if (input && input->register_index < 16 && e.InputSlot < 32)
            layout->attributes.push_back(
                {.location = input->register_index, .slot = e.InputSlot, .offset = e.AlignedByteOffset, .divisor = e.InstanceDataStepRate, .format = e.Format});
    }
    vkd3d_shader_free_shader_signature(&signature);
    *out = layout;
    return S_OK;
}
