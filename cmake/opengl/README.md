# SDL2/OpenGL (Linux)

## Dreamcast

```sh
cmake -S . -B build/native-gl -DVERSION=S2_DC_GAMEJAM -DPLATFORM=LINUX \
  -DCMAKE_TOOLCHAIN_FILE="$LINUX_I686_TOOLCHAIN" \
  -DSHENMUE_DC_SDK_INCLUDE="$KATANA_INCLUDE" \
  -DSHENMUE_DC_DEBUG_FONT_SOURCE="$DC_DEBUG_FONT"
cmake --build build/native-gl --parallel 4
```

## WSL / 64-bit OpenGL helper

```sh
cmake -S . -B build/native-gl-helper -DVERSION=S2_DC_GAMEJAM -DPLATFORM=LINUX \
  -DCMAKE_TOOLCHAIN_FILE="$LINUX_I686_TOOLCHAIN" \
  -DSHENMUE_GFX_OPENGL_HELPER=ON \
  -DSHENMUE_DC_SDK_INCLUDE="$KATANA_INCLUDE" \
  -DSHENMUE_DC_DEBUG_FONT_SOURCE="$DC_DEBUG_FONT"
cmake --build build/native-gl-helper --parallel 4
GALLIUM_DRIVER=d3d12 build/native-gl-helper/gamejam-native "/path/to/disc.gdi"
```
