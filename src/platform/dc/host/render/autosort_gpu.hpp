#pragma once
#include <cstddef>
#include <d3d11.h>

namespace native_autosort {
enum class Completion { Ready, Retry, Failed };
bool Initialize(ID3D11Device *device, const char *ordinaryShader, std::size_t bytes);
bool Begin(ID3D11DeviceContext *context, unsigned width, unsigned height, unsigned initialCapacity = 0);
bool BindGather(ID3D11DeviceContext *context, unsigned submission, unsigned tsp, unsigned isp);
void UnbindGather(ID3D11DeviceContext *context);
Completion FinishGather(ID3D11DeviceContext *context);
bool Resolve(ID3D11DeviceContext *context);
void End();
ID3D11PixelShader *GatherShader();
unsigned Capacity();
unsigned Used();
} // namespace native_autosort
