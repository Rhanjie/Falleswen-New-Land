# Fallenswen - New Lands
The isometric strategy inspired by Stronghold and Empire Earth series

![](falleswen.png)

### Technology
- C++17
- Lua 5.3
- SFML 2.5.1 (https://www.sfml-dev.org/)
- Sol2 3.2.2 (https://github.com/ThePhD/sol2/)

### How to start (Linux) (Deprecated for now)
1. Install Git:<br>
`sudo apt install git`
2. Clone the project using command:<br>
`git clone https://github.com/Rhanjie/Falleswen-New-Land.git`
3. Download the latest SFML Library:<br>
`sudo apt install libsfml-dev`
4. Download the Lua using:<br>
`sudo apt install lua5.3`<br>
`sudo apt install liblua5.3-dev`<br>
5. Remove `.example` from `./cmake-modules/Config.cmake.example` file.
6. Optionally modify library paths if you need.
7. After this click `File -> Reload CMake Project`, if you using CLion
8. Try compile and after that click stop
9. Copy `assets` directory to `bin` directory.
10. Now compile should work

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