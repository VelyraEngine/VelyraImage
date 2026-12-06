#pragma once

#include <VelyraUtils/PlatformDetection.hpp>

/*
 * The AVX2 code paths only exist on x86-64. They are picked at runtime by findBestMode(), which only selects them when
 * the CPU reports AVX2, so the rest of the library is built for the baseline instruction set of the target. On other
 * architectures (e.g. ARM64 on a Raspberry Pi) VL_IMAGE_HAS_AVX2 is not defined and only the scalar paths are built.
 */
#if defined(VL_ARCH_X86_64)
    #define VL_IMAGE_HAS_AVX2

    #include <immintrin.h>

    #if defined(VL_COMPILER_GCC) || defined(VL_COMPILER_CLANG)
        // Lets GCC/Clang emit AVX2 instructions in this function only, without -mavx2 for the whole target
        #define VL_TARGET_AVX2 __attribute__((target("avx2")))
    #else
        // MSVC accepts AVX2 intrinsics without /arch:AVX2
        #define VL_TARGET_AVX2
    #endif
#endif
