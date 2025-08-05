/* Portable Platform Compatibility Header */
/* By Your Name <your@email.com>, 2023 */

#ifndef MYPROJECT_PLATFORM_H
#define MYPROJECT_PLATFORM_H

// =============================================
// Boolean type handling
// =============================================

// Handle systems without proper C99 support (primarily older MSVC)
#if defined(_MSC_VER) && (_MSC_VER < 1800) && !defined(__cplusplus)
    // Pre-Visual Studio 2013 doesn't have stdbool.h in C mode
    typedef unsigned char bool;
    #define false 0
    #define true 1
#else
    // Modern compilers and C++ have proper bool support
    #include <stdbool.h>
#endif

// =============================================
// Integer type definitions
// =============================================

// First try to use standard headers
#if !defined(_WIN32) || (_MSC_VER >= 1600 && !defined(_KERNEL_MODE))
    #include <stdint.h>
#else
    // Fallback definitions for older Windows platforms
    typedef signed char        int8_t;
    typedef short              int16_t;
    typedef int                int32_t;
    typedef long long          int64_t;
    typedef unsigned char      uint8_t;
    typedef unsigned short     uint16_t;
    typedef unsigned int       uint32_t;
    typedef unsigned long long uint64_t;

    // Integer limits
    #define INT8_MIN   (-127i8 - 1)
    #define INT16_MIN  (-32767i16 - 1)
    #define INT32_MIN  (-2147483647i32 - 1)
    #define INT64_MIN  (-9223372036854775807i64 - 1)
    #define INT8_MAX   127i8
    #define INT16_MAX  32767i16
    #define INT32_MAX  2147483647i32
    #define INT64_MAX  9223372036854775807i64
    #define UINT8_MAX  0xffui8
    #define UINT16_MAX 0xffffui16
    #define UINT32_MAX 0xffffffffui32
    #define UINT64_MAX 0xffffffffffffffffui64
#endif

// =============================================
// Format specifiers for printf/scanf
// =============================================

#ifndef PRIu64
    #ifdef _WIN32
        #define PRIu64 "I64u"
        #define PRIx64 "I64x"
        #define PRId64 "I64d"
    #else
        #define PRIu64 "llu"
        #define PRIx64 "llx"
        #define PRId64 "lld"
    #endif
#endif

#ifndef PRIu32
    #define PRIu32 "u"
    #define PRIx32 "x"
    #define PRId32 "d"
#endif

#ifndef PRIu16
    #define PRIu16 "hu"
    #define PRIx16 "hx"
    #define PRId16 "hd"
#endif

#ifndef PRIu8
    #define PRIu8 "hhu"
    #define PRIx8 "hhx"
    #define PRId8 "hhd"
#endif

// =============================================
// Utility macros
// =============================================

// Macro to mark unused parameters
#define UNUSED(x) (void)(x)

// Macro for static assertions (C11 and later have _Static_assert)
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
    #define STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
    #define STATIC_ASSERT(cond, msg) typedef char static_assert_##msg[(cond)?1:-1]
#endif

// Force inline macro
#if defined(_MSC_VER)
    #define FORCE_INLINE __forceinline
#elif defined(__GNUC__)
    #define FORCE_INLINE inline __attribute__((always_inline))
#else
    #define FORCE_INLINE inline
#endif

// =============================================
// Endianness detection
// =============================================

#if defined(__BYTE_ORDER__)
    #if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        #define IS_LITTLE_ENDIAN 1
        #define IS_BIG_ENDIAN 0
    #else
        #define IS_LITTLE_ENDIAN 0
        #define IS_BIG_ENDIAN 1
    #endif
#elif defined(_WIN32) || defined(__i386__) || defined(__x86_64__)
    // Windows and x86/x64 are little-endian
    #define IS_LITTLE_ENDIAN 1
    #define IS_BIG_ENDIAN 0
#else
    // Fallback runtime detection
    static int isLittleEndian() {
        const int num = 1;
        return (*(char*)&num == 1);
    }
    #define IS_LITTLE_ENDIAN isLittleEndian()
    #define IS_BIG_ENDIAN (!isLittleEndian())
#endif

// =============================================
// Alignment macros
// =============================================

#if defined(_MSC_VER)
    #define ALIGN(n) __declspec(align(n))
#elif defined(__GNUC__)
    #define ALIGN(n) __attribute__((aligned(n)))
#else
    #define ALIGN(n)
#endif

#endif // MYPROJECT_PLATFORM_H