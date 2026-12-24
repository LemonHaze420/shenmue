# Linux AppImages

[AppImage type 2 runtime](https://github.com/AppImage/type2-runtime/releases)

```sh
sudo apt install python3 patchelf squashfs-tools
cmake -S . -B build/native-gl -DSHENMUE_APPIMAGE_RUNTIME="$HOME/Downloads/runtime-x86_64"
cmake --build build/native-gl --target appimage --parallel 4
./build/native-gl/s2_dc_gamejam.AppImage "/path/to/disc.gdi"
```
