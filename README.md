# Fallenswen - New Lands
The isometric strategy inspired by Stronghold and Empire Earth series

![](falleswen.png)

### Technology
- C++17
- Lua 5.1
- SFML 2.5.1 (https://www.sfml-dev.org/)
- Sol2 2.20.6 (https://github.com/ThePhD/sol2/)

### How to start (Ubuntu)
1. Install Git:<br>
`sudo apt install git`
2. Clone the project using command:<br>
`git clone https://github.com/Rhanjie/Falleswen-New-Land.git`
3. Download the latest SFML Library:<br>
`sudo apt install libsfml-dev`
4. Download the Lua using:<br>
`sudo apt install lua5.1`<br>
`sudo apt install liblua5.1-0`<br>
`sudo apt install liblua5.1-0-dev`<br>
5. Remove `.example` from `./cmake-modules/Config.cmake.example` file.
6. Optionally modify library paths if you need.
7. After this click `File -> Reload CMake Project`, if you using CLion
8. Try compile and after that click stop
9. Copy `assets` directory to `bin` directory.
10. Create `logs` directory inside `./bin/assets`
11. Now compile should work

### Acknowledgments
- **Jakub '@seamonster131' Wegner** - Graphics and programming at the initial stage
- **Bartłomiej '@Arc' Piet** - Graphical user interface and compiling the project on windows
