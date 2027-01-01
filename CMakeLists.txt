# Rayman 3, built with a current compiler: 32 bits, SSE2; or 64 bits (docs/WIDE.md).
#
#   cmake -G Ninja -S . -B build/msvc -DCMAKE_BUILD_TYPE=Release      in an x86 prompt; tools/build.py does both
#   cmake -G Ninja -S . -B build/linux -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=tools/linux-i686.cmake -DCMAKE_PREFIX_PATH=<FFmpeg>
#
# R3_DX8, R3_D3DX81   folders with the import libraries of the DirectX 8 SDK and with d3dx8.lib of 8.1: with both the program has the Direct3D 8 renderer, too
cmake_minimum_required(VERSION 3.25)
project(Rayman3 C CXX)
if(WIN32)
    enable_language(RC)
endif()

set(R3_DX8 "" CACHE PATH "DirectX 8 import libraries")
set(R3_D3DX81 "" CACHE PATH "folder of d3dx8.lib")

if(NOT MSVC AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "Windows with MSVC or clang-cl, Linux with gcc or clang.")
endif()

if(MSVC)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
set(R3_OPTIMIZE "/O2" CACHE STRING "tools/ref/order.py reads a build with -O1 -Ob1 -Oi")
set(CMAKE_C_FLAGS_RELEASE "${R3_OPTIMIZE}")
set(CMAKE_CXX_FLAGS_RELEASE "${R3_OPTIMIZE}")

# Every operation rounds to `float` as on the original's FPU at 24 bits (docs/PLAN.md, "Arithmetic")
add_compile_options(/fp:precise /Gy)
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    add_compile_options(/arch:SSE2)
endif()
if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
    # lld makes a wrong import table of the DirectX SDK's old libraries: the first call of Direct3D goes nowhere
    set(CMAKE_LINKER "${CMAKE_LINKER_LINK}")
    add_compile_options(-ffp-contract=off -fno-strict-aliasing)
endif()
option(R3_RTC "/RTC1, unoptimized: variables used before they are set; reports like the sanitizer's" OFF)
if(R3_RTC)
    set(CMAKE_C_FLAGS_RELEASE "/Od /RTC1 /Zi")
    set(CMAKE_CXX_FLAGS_RELEASE "/Od /RTC1 /Zi")
endif()
option(R3_UBSAN "undefined behaviour, clang only (a NAME like clang-ubsan); reports like the sanitizer's" OFF)
option(R3_SANITIZE "AddressSanitizer; tools/ref/run.py puts its report into build/ref/run/NAME.asan.*" OFF)
if(R3_SANITIZE)
    add_compile_options(/Zi)
    add_link_options(/DEBUG)
endif()
add_compile_definitions(WIN32 _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
else()
    set(CMAKE_C_STANDARD 11)
    set(CMAKE_CXX_STANDARD 14)
    set(CMAKE_C_FLAGS_RELEASE "-O2")
    set(CMAKE_CXX_FLAGS_RELEASE "-O2")
    # each operation rounds to its type: no fused ones; 32 bits need more, tools/linux-i686.cmake. char has a sign, on ARM too
    add_compile_options(-ffp-contract=off -fsigned-char -fms-extensions -fno-strict-aliasing -w)
    add_compile_definitions(_GNU_SOURCE _FILE_OFFSET_BITS=64 __cdecl= __stdcall= __fastcall=)
    add_link_options(-no-pie)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.c src/*.cpp GliShared/src/*.c GliGL3vf.dll/src/*.c)
list(FILTER SOURCES EXCLUDE REGEX "/LNX_[^/]*$")        # Linux: in place of the PC_ file of the same name
if(NOT WIN32)
    file(GLOB_RECURSE OWN CONFIGURE_DEPENDS src/LNX_*)
    foreach(FILE ${OWN})
        string(REPLACE "/LNX_" "/PC_" OTHER "${FILE}")
        list(REMOVE_ITEM SOURCES "${OTHER}")
        list(APPEND SOURCES "${FILE}")
    endforeach()
endif()
if(WIN32 AND R3_DX8 AND R3_D3DX81 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(R3_DIRECT3D8 ON)
else()
    set(R3_DIRECT3D8 OFF)
    list(FILTER SOURCES EXCLUDE REGEX "/PC_DriverD3D8.c$")
endif()
# the OpenGL driver carries its shaders
set(GL_SHADERS "${CMAKE_SOURCE_DIR}/GliShared/shaders")
set(GL_SHADERS_H "${CMAKE_BINARY_DIR}/shaders/GliGL3vf/GLI_Shaders.h")
add_custom_command(OUTPUT "${GL_SHADERS_H}"
    COMMAND "${CMAKE_COMMAND}" "-DOUT=${GL_SHADERS_H}" "-DNAMES=gs_szSharedShader;gs_szVertexShader;gs_szPixelShader"
        "-DFILES=${GL_SHADERS}/GLI_FixedFunction.glsl;${GL_SHADERS}/GLI_FixedFunction.vert;${GL_SHADERS}/GLI_FixedFunction.frag" -P "${GL_SHADERS}/embed.cmake"
    DEPENDS "${GL_SHADERS}/GLI_FixedFunction.glsl" "${GL_SHADERS}/GLI_FixedFunction.vert" "${GL_SHADERS}/GLI_FixedFunction.frag" "${GL_SHADERS}/embed.cmake" VERBATIM)
# the Vulkan driver: with the Vulkan SDK (or the packages vulkan-headers and shaderc); without it the program has no such renderer
find_path(VULKAN_INCLUDE vulkan/vulkan.h HINTS "$ENV{VULKAN_SDK}/Include" "$ENV{VULKAN_SDK}/include")
find_program(GLSLC glslc HINTS "$ENV{VULKAN_SDK}/Bin" "$ENV{VULKAN_SDK}/bin")
set(VK_SHADERS_H)
if(VULKAN_INCLUDE AND GLSLC)
    file(GLOB_RECURSE VK_SOURCES CONFIGURE_DEPENDS GliVKvf.dll/src/*.c)
    list(APPEND SOURCES ${VK_SOURCES})
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/shaders/GliVKvf")
    foreach(KIND vert frag)
        set(OUT "${CMAKE_BINARY_DIR}/shaders/GliVKvf/GLI_FixedFunction.${KIND}.h")
        # SPIR-V of 1.2: there "discard" ends the shader as in OpenGL
        add_custom_command(OUTPUT "${OUT}"
            COMMAND "${GLSLC}" --target-env=vulkan1.2 -O -mfmt=num -I "${GL_SHADERS}" -o "${OUT}" "${CMAKE_SOURCE_DIR}/GliVKvf.dll/shaders/GLI_FixedFunctionVK.${KIND}"
            DEPENDS "${CMAKE_SOURCE_DIR}/GliVKvf.dll/shaders/GLI_FixedFunctionVK.${KIND}" "${GL_SHADERS}/GLI_FixedFunction.glsl" "${GL_SHADERS}/GLI_FixedFunction.${KIND}" VERBATIM)
        list(APPEND VK_SHADERS_H "${OUT}")
    endforeach()
else()
    message(STATUS "no Vulkan SDK: the program is built without the Vulkan renderer")
endif()
# the icon is drawn by a script: the repository has no picture of it
set(ICON)
if(WIN32)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/Rayman3.ico" COMMAND Python3::Interpreter -I "${CMAKE_SOURCE_DIR}/tools/make_icon.py" "${CMAKE_BINARY_DIR}/Rayman3.ico"
        DEPENDS tools/make_icon.py VERBATIM)
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/Rayman3.rc" CONTENT "1 ICON \"Rayman3.ico\"\n")
    set_source_files_properties("${CMAKE_BINARY_DIR}/Rayman3.rc" PROPERTIES OBJECT_DEPENDS "${CMAKE_BINARY_DIR}/Rayman3.ico" INCLUDE_DIRECTORIES "${CMAKE_BINARY_DIR}")
    set(ICON "${CMAKE_BINARY_DIR}/Rayman3.rc" "${CMAKE_BINARY_DIR}/Rayman3.ico")
endif()
add_executable(Rayman3 WIN32 ${ICON} ${SOURCES} "${GL_SHADERS_H}" ${VK_SHADERS_H} $<$<BOOL:${MSVC}>:${CMAKE_SOURCE_DIR}/src/rm3/Specif/PC_Rayman3.manifest>)
if(R3_RTC)
    target_sources(Rayman3 PRIVATE tools/ref/rtc.cpp)
endif()
if(R3_UBSAN)
    target_sources(Rayman3 PRIVATE tools/ref/ubsan.c)
    # misaligned data is left out: x86 and aarch64 read it, and the level files are full of it
    set_source_files_properties(${SOURCES} PROPERTIES COMPILE_OPTIONS
        "-fsanitize=undefined,float-divide-by-zero;-fno-sanitize=alignment;-fsanitize-minimal-runtime;-fsanitize-recover=all")
    target_compile_options(Rayman3 PRIVATE -gline-tables-only)
    target_link_options(Rayman3 PRIVATE /DEBUG /OPT:REF /NODEFAULTLIB:clang_rt.ubsan_standalone.lib /NODEFAULTLIB:clang_rt.ubsan_standalone_cxx.lib)
endif()
if(R3_SANITIZE)
    set(CHECKED ${SOURCES})
    list(FILTER CHECKED EXCLUDE REGEX "/MMG/cpammg.c$")     # reads the headers it hides from everybody else
    set_source_files_properties(${CHECKED} PROPERTIES COMPILE_OPTIONS /fsanitize=address)
    target_compile_definitions(Rayman3 PRIVATE R3_SANITIZE)
endif()
target_include_directories(Rayman3 PRIVATE include src GliShared/include GliGL3vf.dll/include "${CMAKE_BINARY_DIR}/shaders")
if(VK_SHADERS_H)
    target_include_directories(Rayman3 PRIVATE GliVKvf.dll/include "${VULKAN_INCLUDE}")
    target_compile_definitions(Rayman3 PRIVATE GLI_VULKAN)
endif()
find_library(AVFORMAT avformat REQUIRED)     # ports/ffmpeg: only what reads Bink files
find_library(AVCODEC avcodec REQUIRED)
find_library(AVUTIL avutil REQUIRED)
find_path(AV_INCLUDE libavformat/avformat.h REQUIRED)
set_source_files_properties("${CMAKE_SOURCE_DIR}/src/VID/Specif/sdl_video.c" PROPERTIES INCLUDE_DIRECTORIES "${AV_INCLUDE}")
find_package(SDL3 CONFIG REQUIRED)       # tools/build.py: from vcpkg.json, into build/vcpkg
target_link_libraries(Rayman3 PRIVATE SDL3::SDL3)
find_package(JPEG REQUIRED)               # libjpeg-turbo
target_link_libraries(Rayman3 PRIVATE JPEG::JPEG)
# a call without a declaration, or against it, is an error (tools/syntax.py)
if(NOT MSVC)
    target_compile_options(Rayman3 PRIVATE $<$<COMPILE_LANGUAGE:C>:-Werror=implicit-function-declaration -Werror=incompatible-pointer-types -Werror=int-conversion>)
elseif(CMAKE_C_COMPILER_ID STREQUAL "Clang")
    target_compile_options(Rayman3 PRIVATE /W0)
else()
    target_compile_options(Rayman3 PRIVATE /W0 $<$<COMPILE_LANGUAGE:C>:/we4013 /we4020 /we4024 /we4028 /we4029 /we4047 /we4133>)
endif()
if(MSVC)
    target_link_options(Rayman3 PRIVATE /MAP /INCREMENTAL:NO)
    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
        target_link_options(Rayman3 PRIVATE /SAFESEH:NO /BASE:0x400000 /FIXED /DYNAMICBASE:NO)
    endif()
endif()

option(R3_WIDEN "rebuild the structures of the levels as a 64-bit program must, to test it in this one (src/MNC/load/WideArea.c)" OFF)
if(R3_WIDEN)
    target_compile_definitions(Rayman3 PRIVATE MNC_WIDEN)
endif()

if(R3_DIRECT3D8)
    target_compile_definitions(Rayman3 PRIVATE GLI_DIRECT3D8)
    target_link_options(Rayman3 PRIVATE /NODEFAULTLIB:libci)       # d3dx8.lib names the old compiler's stream library, but uses nothing of it
    target_link_directories(Rayman3 PRIVATE "${R3_D3DX81}" "${R3_DX8}")     # in this order: the SDK has an older d3dx8.lib too
    target_link_libraries(Rayman3 PRIVATE d3d8 dxguid d3dx8)
endif()
if(MSVC)
    target_link_libraries(Rayman3 PRIVATE ${AVFORMAT} ${AVCODEC} ${AVUTIL} bcrypt
    legacy_stdio_definitions winmm shlwapi ole32 uuid)
else()
    target_link_libraries(Rayman3 PRIVATE ${AVFORMAT} ${AVCODEC} ${AVUTIL} m)
endif()
