/* Cross-platform compatibility header */
/* By Your Name, 2023 */

#ifndef CROSS_PLATFORM_H
#define CROSS_PLATFORM_H

// Detect compiler and platform
#if defined(_MSC_VER)
    #define COMPILER_MSVC
#elif defined(__GNUC__)
    #define COMPILER_GCC
#elif defined(__clang__)
    #define COMPILER_CLANG
#endif

// Handle C99 bool type for old MSVC
#if defined(COMPILER_MSVC) && (_MSC_VER < 1800) && !defined(__cplusplus)
    typedef unsigned char bool;
    #define false 0
    #define true 1
#else
    #include <stdbool.h>
#endif

// Handle integer types for platforms without stdint.h
#if (defined(COMPILER_MSVC) && (_MSC_VER < 1600)) || defined(_KERNEL_MODE)
    typedef signed char      int8_t;
    typedef signed short     int16_t;
    typedef signed int       int32_t;
    typedef unsigned char    uint8_t;
    typedef unsigned short   uint16_t;
    typedef unsigned int     uint32_t;
    
    #if defined(COMPILER_MSVC)
        typedef signed __int64       int64_t;
        typedef unsigned __int64    uint64_t;
    #else
        typedef signed long long     int64_t;
        typedef unsigned long long   uint64_t;
    #endif

    // Limits
    #define INT8_MIN    (-127i8 - 1)
    #define INT16_MIN   (-32767i16 - 1)
    #define INT32_MIN   (-2147483647i32 - 1)
    #define INT64_MIN   (-9223372036854775807i64 - 1)
    #define INT8_MAX    127i8
    #define INT16_MAX   32767i16
    #define INT32_MAX   2147483647i32
    #define INT64_MAX   9223372036854775807i64
    #define UINT8_MAX   0xffui8
    #define UINT16_MAX  0xffffui16
    #define UINT32_MAX  0xffffffffui32
    #define UINT64_MAX  0xffffffffffffffffui64
#else
    #include <stdint.h>
#endif

// Format specifiers for printf
#if !defined(__STDC_FORMAT_MACROS)
    #define __STDC_FORMAT_MACROS
#endif

#if !defined(PRIu64) && !defined(__STDC_FORMAT_MACROS)
    #if defined(COMPILER_MSVC)
        #define PRIu64 "I64u"
        #define PRIx64 "I64x"
        // ... other MSVC-specific format specifiers
    #else
        #define PRIu64 "llu"
        #define PRIx64 "llx"
        // ... other standard format specifiers
    #endif
#endif

// String conversion functions
#if defined(COMPILER_MSVC)
    #define strtoull _strtoui64
    #define strtoll  _strtoi64
#endif

// Platform-specific alignment
#if defined(COMPILER_MSVC)
    #define ALIGNED(x) __declspec(align(x))
#else
    #define ALIGNED(x) __attribute__((aligned(x)))
#endif

#endif // CROSS_PLATFORM_H