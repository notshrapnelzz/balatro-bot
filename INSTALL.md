# 🚀 C++ Project Setup (vcpkg + CMake + curl + json + magic_enum)

## 📦 Dependencies

* vcpkg
* CMake
* Git
* C++ compiler

---

# 🪟 WINDOWS SETUP (PowerShell / CMD)

## 1. Install tools

* Install Git: https://git-scm.com/downloads
* Install CMake: https://cmake.org/download/ (✔ Add to PATH)

## 2. Install vcpkg

git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

## 3. Go to project

cd balatro-bot

## 4. Install dependencies

~\vcpkg\vcpkg install

## 5. Clean build

rmdir /s /q build

## 6. Configure

cmake -B build -S . ^
-DCMAKE_TOOLCHAIN_FILE=~/vcpkg/scripts/buildsystems/vcpkg.cmake ^
-DVCPKG_TARGET_TRIPLET=x64-windows

## 7. Build

cmake --build build

## 8. Run

.\build\Debug\main.exe

---

# 🍎 macOS SETUP (Terminal)

## 1. Install tools (using Homebrew)

brew install git cmake

## 2. Install vcpkg

git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh

## 3. Go to project

cd ~/balatro-bot

## 4. Install dependencies

~/vcpkg/vcpkg install

## 5. Clean build

rm -rf build

## 6. Configure

cmake -B build -S . 
-DCMAKE_TOOLCHAIN_FILE=~/vcpkg/scripts/buildsystems/vcpkg.cmake 
-DVCPKG_TARGET_TRIPLET=x64-osx

## 7. Build

cmake --build build

## 8. Run

./build/main

---

# 🐧 LINUX SETUP (Ubuntu/Debian)

## 1. Install tools

sudo apt update
sudo apt install -y git cmake build-essential

## 2. Install vcpkg

git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh

## 3. Go to project

cd ~/balatro-bot

## 4. Install dependencies

~/vcpkg/vcpkg install

## 5. Clean build

rm -rf build

## 6. Configure

cmake -B build -S . 
-DCMAKE_TOOLCHAIN_FILE=~/vcpkg/scripts/buildsystems/vcpkg.cmake 
-DVCPKG_TARGET_TRIPLET=x64-linux

## 7. Build

cmake --build build

## 8. Run

./build/main

---

# ⚠️ COMMON FIXES

* Always delete `build/` before reconfiguring
* Always pass `CMAKE_TOOLCHAIN_FILE` on first run
* Ensure `vcpkg.json` exists with dependencies:

  * curl
  * nlohmann-json
  * magic-enum

---

# ✅ DONE

You should now have a working binary.
