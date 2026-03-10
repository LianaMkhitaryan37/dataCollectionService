Install Dependencies

* conan profile detect
* conan install . --output-folder=build --build=missing


Configure cmake 

cmake -B build -S . \
 -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
 -DCMAKE_BUILD_TYPE=Release

Build

cmake --build build

Run

/build/src/data_collector