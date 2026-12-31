# Rayman 3, built with a current compiler: 32 bits, SSE2, still on Direct3D 8 like the original.
#
#   cmake -G Ninja -S . -B build/msvc -DCMAKE_BUILD_TYPE=Release      in an x86 prompt; tools/build.py does both
#
# R3_DX8, R3_D3DX81   folders with the import libraries of the DirectX 8 SDK and with d3dx8.lib of 8.1
# R3_THIRDPARTY       sources of jpeg-6b, libpng-1.0.9, zlib-1.1.3 and maplay, as tools/ref/libs.py prepares them
cmake_minimum_required(VERSION 3.25)
project(Rayman3 C CXX)

set(R3_DX8 "" CACHE PATH "DirectX 8 import libraries")
set(R3_D3DX81 "" CACHE PATH "folder of d3dx8.lib")
set(R3_THIRDPARTY "${CMAKE_SOURCE_DIR}/build/ref/lib" CACHE PATH "prepared third-party sources")

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "The level data holds 32-bit pointers: build for x86.")
endif()
if(NOT MSVC)
    message(FATAL_ERROR "Only MSVC and clang-cl so far.")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
set(R3_OPTIMIZE "/O2" CACHE STRING "tools/ref/order.py reads a build with -O1 -Ob1 -Oi")
set(CMAKE_C_FLAGS_RELEASE "${R3_OPTIMIZE}")
set(CMAKE_CXX_FLAGS_RELEASE "${R3_OPTIMIZE}")

# Every operation rounds to `float` as on the original's FPU at 24 bits (docs/PLAN.md, "Arithmetic")
add_compile_options(/arch:SSE2 /fp:precise /Gy)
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

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.c src/*.cpp GliShared/src/*.c GliGL3vf.dll/src/*.c)
list(FILTER SOURCES EXCLUDE REGEX "/LNX_[^/]*$")        # Linux: in place of the PC_ file of the same name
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
add_executable(Rayman3 WIN32 ${SOURCES} "${GL_SHADERS_H}" ${VK_SHADERS_H} src/rm3/Specif/PC_Rayman3.manifest)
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
find_package(SDL3 CONFIG REQUIRED)       # tools/build.py: from vcpkg.json, into build/vcpkg
target_link_libraries(Rayman3 PRIVATE SDL3::SDL3)
# a call without a declaration, or against it, is an error (tools/syntax.py)
if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
    target_compile_options(Rayman3 PRIVATE /W0)
else()
    target_compile_options(Rayman3 PRIVATE /W0 $<$<COMPILE_LANGUAGE:C>:/we4013 /we4020 /we4024 /we4028 /we4029 /we4047 /we4133>)
endif()
target_link_options(Rayman3 PRIVATE /SAFESEH:NO /BASE:0x400000 /FIXED /DYNAMICBASE:NO /MAP /INCREMENTAL:NO)

function(thirdparty name folder)
    list(TRANSFORM ARGN PREPEND "${R3_THIRDPARTY}/${folder}/")
    add_library(${name} STATIC ${ARGN})
    target_include_directories(${name} PUBLIC "${R3_THIRDPARTY}/${folder}")
    target_compile_options(${name} PRIVATE /W0 $<$<BOOL:${R3_SANITIZE}>:/fsanitize=address>)
    target_link_libraries(Rayman3 PRIVATE $<LINK_ONLY:${name}>)
endfunction()
thirdparty(zlib zlib-1.1.3
    adler32.c crc32.c deflate.c infblock.c infcodes.c inffast.c inflate.c inftrees.c infutil.c trees.c zutil.c)
thirdparty(png libpng-1.0.9
    png.c pngerror.c pngget.c pngmem.c pngread.c pngrio.c pngrtran.c pngrutil.c pngset.c pngtrans.c pngwio.c pngwrite.c
    pngwtran.c pngwutil.c)
thirdparty(jpeg jpeg-6b
    jcapimin.c jcapistd.c jccoefct.c jccolor.c jcdctmgr.c jchuff.c jcinit.c jcmainct.c jcmarker.c jcmaster.c jcomapi.c
    jcparam.c jcphuff.c jcprepct.c jcsample.c jdapimin.c jdapistd.c jdatadst.c jdatasrc.c jdcoefct.c jdcolor.c
    jddctmgr.c jdhuff.c jdinput.c jdmainct.c jdmarker.c jdmaster.c jdmerge.c jdphuff.c jdpostct.c jdsample.c jerror.c
    jfdctflt.c jfdctfst.c jfdctint.c jidctflt.c jidctfst.c jidctint.c jidctred.c jmemmgr.c jmemnobs.c jquant1.c
    jquant2.c jutils.c)
thirdparty(maplay maplay
    bit_res.cpp crc.cpp header.cpp huffman.cpp ibitstr.cpp inv_mdct.cpp l3table.cpp layer3.cpp scalfact.cpp sublay1.cpp
    sublay2.cpp synfilt.cpp)
target_compile_definitions(png PRIVATE PNG_USER_MEM_SUPPORTED PNG_NO_STDIO)
target_link_libraries(png PRIVATE zlib)
target_compile_definitions(jpeg PRIVATE FUN_0055e220=FIL_fn_ulReadPictureFile FUN_0055e270=FIL_fn_ulWritePictureFile)
target_compile_definitions(maplay PRIVATE DAMN_INTEL_BYTE_ORDER INTEL386)     # GPL: to be replaced before anything is published
target_compile_options(maplay PRIVATE /Zc:forScope-)
file(WRITE "${CMAKE_BINARY_DIR}/old/iostream.h" "#include <iostream>\nusing namespace std;\n")     # maplay is older than the standard
target_include_directories(maplay PRIVATE "${CMAKE_BINARY_DIR}/old")
target_link_options(Rayman3 PRIVATE /NODEFAULTLIB:libci)       # d3dx8.lib names the old compiler's stream library, but uses nothing of it
target_link_directories(Rayman3 PRIVATE "${R3_D3DX81}" "${R3_DX8}")     # in this order: the SDK has an older d3dx8.lib too
target_link_libraries(Rayman3 PRIVATE d3d8 dxguid d3dx8 ${AVFORMAT} ${AVCODEC} ${AVUTIL} bcrypt
    legacy_stdio_definitions winmm shlwapi ole32 uuid)
