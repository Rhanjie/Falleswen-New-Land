# Fallenswen - New Lands
The isometric strategy inspired by Stronghold and Empire Earth series

![](falleswen.png)

### Technology
- C++17
- Lua 5.3
- SFML 2.5.1 (https://www.sfml-dev.org/)
- Sol2 3.2.2 (https://github.com/ThePhD/sol2/)

### How to start (Ubuntu) /By RhAnjiE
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

### How to start (Windows) /By Arc (prototype)
1. Install Git<br>
2. Install Visual Studio (preferred version 2019)<br>
3. Clone the project using command:<br>
`git clone https://github.com/Rhanjie/Falleswen-New-Land.git`<br>
4. Download the latest SFML Library:<br>
`https://sfml-dev.org/download/sfml/2.5.1/`
5. Download the Lua using:<br>
`http://luabinaries.sourceforge.net/download.html`<br>
6. Download the sol2 library from:<br>
`https://github.com/ThePhD/sol2/releases/tag/v2.20.6`<br>
7. Create empty console app in visual studio<br>
8. Important! Change x86 mode to x64 and then compile `Hello World` first time<br>
9. Copy files from downloaded repo to subdirectory with project name in visual project<br>
10. Select all files from source directory and drag them to project name in Solution Explorer<br>
11. Click PPM to project name in solution explorer and choose properties<br>
12. In additional window go to C/C++ -> General -> Additional Include Directories and add path to all external libraries<br>
13. Go to C/C++ -> Language and change C++ Language Standard to `ISO C++17 Standard (/std:c++17)`<br>
14. Go to C/C++ => Preprocessor -> Preprocessor Definitions and paste these additional makros:<br>
`SFML_STATIC`<br>
`_SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING`<br>
`_CRT_SECURE_NO_WARNINGS`<br>
16. Go to Linker -> General -> Additional Library Directories and add path to all external libraries<br>
17. Go to Linker -> Input -> Additional Dependencies and add these names:<br>
`flac.lib`<br>
`freetype.lib`<br>
`ogg.lib`<br>
`openal32.lib`<br>
`sfml-audio-s-d.lib`<br>
`sfml-graphics-s-d.lib`<br>
`sfml-main-d.lib`<br>
`sfml-network-s-d.lib`<br>
`sfml-system-s-d.lib`<br>
`sfml-window-s-d.lib`<br>
`vorbis.lib`<br>
`vorbisenc.lib`<br>
`vorbisfile.lib`<br>
`opengl32.lib`<br>
`Winmm.lib`<br>
`lua.lib`<br>
16. Try compile.<br>
17. If you did everything correct, you should see compiled game.<br>

### Acknowledgments
- *Marcin '@RhAnjiE' Dyla* - Main developer of the game, programming
- *Jakub '@seamonster131' Wegner* - Graphics and programming at the initial stage
- *Bartłomiej '@Arc' Piet* - Graphical user interface and compiling the project on windows
- *Natalia '@Esmira' Praska* - Current graphics and creator of the season change system

### Files with modifications necessary for the season change system
- **SeasonsManager.h**
- **SeasonType.h**
- **ResourceManager.h**
- **MapRenderedObject.h**
- **MapObject.h**
- **MapTile.h**
- **Map.h**
- **SeasonsManager.cpp**
- **ResourceManager.cpp**
- **MapRenderedObject.cpp**
- **MapObject.cpp**
- **MapTile.cpp**
- **Map.cpp**
- **MapGenerator.cpp**
