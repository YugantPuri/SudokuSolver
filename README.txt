What’s inside this project

    - CMakeLists.txt : tells CMake how to build the project
    - src/ : contains the game’s source code (.cpp and .h files)
    - assets/ : contains required files like font.ttf
    - README.txt : this file you’re reading now

Note: There is no build/ folder in the ZIP. You will create it yourself when compiling.

==========================================================================================

How to Run on Windows:

    1. Install prerequisites:

        - Install CMake (https://cmake.org/download/)
        - Install a C++ compiler (e.g., MinGW or Visual Studio with C++ support)
        - Install SFML 2.6+ (https://www.sfml-dev.org/download.php)

    2. Extract this project ZIP somewhere (e.g., C:\SudokuGame).

        - Open Command Prompt or PowerShell and go to the project folder:
            cd C:\SudokuGame

    3. Create a build folder (this is where compiled files will go):
        mkdir build
        cd build

    5. Run CMake to generate build files:

        - If using MinGW:
            cmake .. -G "MinGW Makefiles" -DSFML_DIR="path\to\SFML\lib\cmake\SFML"
            cmake --build .

        - If using Visual Studio:
            cmake .. -G "Visual Studio 17 2022" -DSFML_DIR="path\to\SFML\lib\cmake\SFML"
            cmake --build . --config Release

        (replace path\to\SFML with where you installed SFML)

    5. After building, you will get an executable (for example SudokuGame.exe). Run it:
        ./SudokuGame.exe

==========================================================================================

How to Run on macOS

    1. Install prerequisites:

        - Install Homebrew (https://brew.sh/) if not already installed
        - Install dependencies:
            brew install cmake sfml

    2. Extract this project ZIP somewhere (e.g., ~/SudokuGame).

        Open Terminal and go to the project folder:
            cd ~/SudokuGame

    3. Create a build folder:
        mkdir build
        cd build

    4. Run CMake and build:
        cmake .. -DSFML_DIR=/opt/homebrew/opt/sfml/lib/cmake/SFML
        cmake --build .

    5. Run the game:
        ./SudokuGame

==========================================================================================

Notes: 

- Always create a fresh build/ folder instead of reusing one.
- If you see errors about SFML not found, double-check the SFML_DIR path.
- On Windows, you may need to copy SFML .dll files into the same folder as the executable.