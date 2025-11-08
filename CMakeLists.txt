set(CMAKE_TOOLCHAIN_FILE "C:/Users/kocha/CLionProjects/projektseminar-kom/vcpkg/scripts/buildsystems/vcpkg.cmake")

cmake_minimum_required(VERSION 3.29)
project(projektseminar_kom)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)



set(nlohmann_json_DIR "C:/Users/kocha/CLionProjects/projektseminar-kom/vcpkg/installed/x64-windows/share/nlohmann_json")
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(projektseminar_kom
        main.cpp
        IOTasks.cpp
        CPUTask.cpp
        MemoryAllocator.cpp
        TransferRateController.cpp
        JsonParsers.cpp)

target_include_directories(projektseminar_kom PRIVATE "C:/Users/kocha/CLionProjects/projektseminar-kom/vcpkg/installed/x64-windows/include")
target_link_libraries(projektseminar_kom PRIVATE nlohmann_json::nlohmann_json)
set(CMAKE_EXE_LINKER_FLAGS "-Wl,-subsystem,console")