# Linux, 32 bits: the level data holds 32-bit pointers. Needs gcc-multilib, g++-multilib and libsdl3-dev:i386
set(CMAKE_SYSTEM_PROCESSOR i686)
# each operation rounds to its type, as with /arch:SSE2; the x87, gcc's choice for i386, and fused operations give other values
set(CMAKE_C_FLAGS_INIT "-m32 -msse2 -mfpmath=sse -ffp-contract=off")
set(CMAKE_CXX_FLAGS_INIT "-m32 -msse2 -mfpmath=sse -ffp-contract=off")
set(CMAKE_EXE_LINKER_FLAGS_INIT -m32)
set(CMAKE_LIBRARY_ARCHITECTURE i386-linux-gnu)      # where find_package looks for SDL
