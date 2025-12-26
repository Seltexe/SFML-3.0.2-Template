# SFML 3.0.2 Template (CMake + vcpkg)

Minimal cross-platform C++ template project using **SFML 3.0.2**,
**CMake**, and **vcpkg**.\
Perfect as a starting point for small games, prototypes, or learning
SFML.

------------------------------------------------------------------------

## 📁 Project Structure

    .
    ├── CMakeLists.txt
    ├── README.md
    ├── src/
    │   └── main.cpp
    ├── include/
    └── build/

------------------------------------------------------------------------

## 🔧 Requirements

-   **CMake** ≥ 3.15\
-   **C++20 compatible compiler**
    -   MSVC 2022 / GCC 12+ / Clang 15+
-   **vcpkg**
-   **SFML 3.0.2**

------------------------------------------------------------------------

## 📦 Installing Dependencies (vcpkg)

``` bash
vcpkg install sfml:x64-windows
```

For other platforms:

``` bash
vcpkg install sfml
```

------------------------------------------------------------------------

## 🛠️ Build Instructions

### Windows (MSVC)

``` bash
cmake -B build -S . ^
  -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake

cmake --build build --config Release
```

### Linux / macOS

``` bash
cmake -B build -S .   -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake

cmake --build build
```

------------------------------------------------------------------------

## ▶️ Run

After building:

``` bash
./build/PongAI
```

(On Windows: `PongAI.exe`)

------------------------------------------------------------------------

## 📜 License

MIT License --- free to use, modify, and distribute.

------------------------------------------------------------------------

## ❤️ Credits

-   SFML
-   vcpkg
