### 🔥 How To Build (Windows MinGW)

    From project root:

    mkdir build
    cd build
    cmake -G "MinGW Makefiles" ..
    cmake --build . -j


    Executable will be inside:

        build/cleaner.exe

### 🔥 Debug Build
        cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug ..
        cmake --build .

### 🔥 Release Build
        cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
        cmake --build .

### 🔥 Enable LTO
        cmake -G "MinGW Makefiles" -DENABLE_LTO=ON ..
        cmake --build .

### 🔥 Enable AddressSanitizer
        cmake -G "MinGW Makefiles" -DENABLE_ASAN=ON -DCMAKE_BUILD_TYPE=Debug ..
        cmake --build .

### 🔥 PGO (Correct Workflow)
        Step 1 — Generate profile
        cmake -G "MinGW Makefiles" -DENABLE_PGO_GENERATE=ON ..
        cmake --build .


Run program normally:

build\cleaner.exe "D:\Testing" --recursive

Step 2 — Use profile

Delete build folder completely.

Then:

cmake -G "MinGW Makefiles" -DENABLE_PGO_USE=ON ..
cmake --build .


Done.

🔥 Linux Build

On Linux:

mkdir build
cd build
cmake ..
make -j


No changes needed.

What You Just Gained

✔ Cross-platform without shell hacks
✔ Automatic dependency handling
✔ Clean Debug/Release separation
✔ IDE compatibility
✔ MSVC support instantly
✔ Production-ready configuration