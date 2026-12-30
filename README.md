# Fallenswen - New Lands

[![Build and tests](https://img.shields.io/github/actions/workflow/status/Rhanjie/Falleswen-New-Land/build.yml?branch=development&label=build%20%26%20tests&logo=githubactions&logoColor=white)](https://github.com/Rhanjie/Falleswen-New-Land/actions/workflows/build.yml?query=branch%3Adevelopment)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-informational)

The isometric strategy inspired by Stronghold and Empire Earth series

![](falleswen.png)

### Technology
- C++17
- Lua 5.4
- SFML 2.6.2 (https://www.sfml-dev.org/)
- Sol2 3.5.0 (https://github.com/ThePhD/sol2/)

### How to start (Linux)
Built and tested on Ubuntu 24.04. CMake 3.25 or newer is required.

1. Install the compiler, build tools and system libraries:
```
sudo apt update
sudo apt install git build-essential cmake ninja-build curl zip unzip tar \
    autoconf autoconf-archive automake libtool pkg-config \
    libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev
```
2. Install vcpkg and set the `VCPKG_ROOT` environment variable:
```
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.bashrc
export VCPKG_ROOT="$HOME/vcpkg"
```
3. Clone and build the project:
```
git clone https://github.com/Rhanjie/Falleswen-New-Land.git
cd Falleswen-New-Land
cmake --preset linux-release
cmake --build --preset linux-release
```
4. Run the tests and the game:
```
ctest --test-dir build/linux-release --output-on-failure
./build/linux-release/Falleswen
```

To use CLion or other IDE, open the project and enable the `linux-debug` preset.

### How to start (Windows)
1. Install Visual Studio Build Tools with the C++ workload and the vcpkg component
2. Set the `VCPKG_ROOT` environment variable to the vcpkg directory
3. Open the project in CLion and enable the `windows-debug` preset
4. Set the working directory of the run configuration to the project root

Or from the x64 Native Tools Command Prompt:
```
cmake --preset windows-release
cmake --build --preset windows-release
```

### Acknowledgments
- *Marcin '@RhAnjiE' Dyla* - Main developer of the game, programming
- *Jakub '@seamonster131' Wegner* - Graphics and programming at the initial stage
- *Bartłomiej '@Arc' Piet* - Graphical user interface and compiling the project on windows
- *Natalia '@Esmira' Praska* - Current graphics and creator of the season change system