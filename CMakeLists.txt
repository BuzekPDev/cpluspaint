cmake_minimum_required(VERSION 3.23)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force MinGW cross-compilation on Linux/WSL (must be BEFORE project())
if(CMAKE_HOST_UNIX AND NOT WIN32)
    set(CMAKE_SYSTEM_NAME Windows)
    set(CMAKE_C_COMPILER /usr/bin/x86_64-w64-mingw32-gcc)
    set(CMAKE_CXX_COMPILER /usr/bin/x86_64-w64-mingw32-g++)
    set(CMAKE_RC_COMPILER /usr/bin/x86_64-w64-mingw32-windres)
endif()

project(CPlusPaint)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(program src/main.cpp)

if(MINGW)
    target_link_options(program PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
        -mwindows
    )

    target_link_libraries(program PRIVATE
        user32
        gdi32
        comdlg32
    )
endif()
