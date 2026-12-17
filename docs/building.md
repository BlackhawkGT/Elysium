## Building

### Dependencies

* [CMake 3.24 or newer](https://cmake.org)
* Visual Studio 2022 or newer on Windows, GCC 13 or newer (or Clang) on Linux, and the Xcode command line tools on macOS.
* [Ninja](https://ninja-build.org) on Linux
* A graphics card with Vulkan 1.2 or newer. On macOS, MoltenVK gives Vulkan through Metal.

### Resources

The icon, the launcher's menu and the subtitles are in a submodule, so please clone with `--recursive`.

### Windows

1. Configure and build:

   ```powershell
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Debug --parallel
   ```

2. Run `build\Debug\Elysium.exe`.

### Linux

Ubuntu or Debian:

```bash
sudo apt install build-essential cmake ninja-build pkg-config libasound2-dev libpulse-dev libpipewire-0.3-dev libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev wayland-protocols libdecor-0-dev libegl1-mesa-dev libdrm-dev libgbm-dev libdbus-1-dev libudev-dev libibus-1.0-dev
```

Fedora:

```bash
sudo dnf install gcc gcc-c++ cmake ninja-build alsa-lib-devel fribidi-devel pulseaudio-libs-devel pipewire-devel libX11-devel libXext-devel libXrandr-devel libXcursor-devel libXfixes-devel libXi-devel libXScrnSaver-devel libXtst-devel dbus-devel ibus-devel systemd-devel mesa-libGL-devel libxkbcommon-devel mesa-libGLES-devel mesa-libEGL-devel vulkan-devel wayland-devel wayland-protocols-devel libdrm-devel mesa-libgbm-devel libusb1-devel libdecor-devel pipewire-jack-audio-connection-kit-devel libthai-devel zlib-ng-compat-static
```

Arch:

```bash
sudo pacman -S base-devel cmake ninja alsa-lib hidapi ibus jack libdecor libthai fribidi libgl libpulse libusb libx11 libxcursor libxext libxfixes libxi libxinerama libxkbcommon libxrandr libxrender libxss libxtst mesa pipewire sndio vulkan-driver vulkan-headers wayland wayland-protocols
```

1. Configure and build:

   ```bash
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```

2. Run `build/Elysium`.

### macOS

1. Configure and build:

   ```bash
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --parallel
   ```

2. Run `build/Elysium`.