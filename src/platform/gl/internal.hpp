#pragma once
#include "device.hpp"
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/glext.h>
#include <SDL.h>
namespace shenmue::gl {
struct Format {
    GLenum storage, layout, type;
    UINT bytes;
    bool block = false;
};
struct Renderer {
    GLuint framebuffer = 0, read = 0, write = 0, vao = 0, pipeline = 0;
    PFNGLSPECIALIZESHADERPROC specialize = nullptr;
    int interval = -1;
};
extern Renderer renderer;
void QueueCommand(Command command);
void ExecutePendingCommands();
Format GetTextureFormat(DXGI_FORMAT);
GLuint GetTextureHandle(ID3D11View *);
GLuint GetOrCreateProgram(ID3D11VertexShader *);
void AttachFramebufferView(GLuint fbo, GLenum attachment, ID3D11View *);
} // namespace shenmue::gl
