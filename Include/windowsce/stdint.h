#if defined(_MSC_VER) && defined(_WIN32_WCE) && (_WIN32_WCE < 0x800) && !defined(_STDINT_H_) && !defined(_STDINT)
#define _STDINT_H_

typedef signed __int8
    int8_t,
    int_least8_t;

typedef signed __int16
    int16_t,
    int_least16_t;

typedef signed __int32
    int32_t,
    int_least32_t,
    int_fast8_t,    // Typically same as int32_t for fast types
    int_fast16_t,
    int_fast32_t;
    
typedef signed __int64
    int64_t,
    intmax_t,
    int_least64_t,
    int_fast64_t;

typedef unsigned __int8
    uint8_t,
    uint_least8_t;
    
typedef unsigned __int16
    uint16_t,
    uint_least16_t;
    
typedef unsigned __int32
    uint32_t,
    uint_least32_t,
    uint_fast8_t,   // Typically same as uint32_t for fast types
    uint_fast16_t,
    uint_fast32_t;
    
typedef unsigned __int64
    uint64_t,
    uintmax_t,
    uint_least64_t,
    uint_fast64_t;

#ifndef _INTPTR_T_DEFINED
#define _INTPTR_T_DEFINED
#ifdef _WIN64
typedef __int64     intptr_t;
#else
typedef __int32     intptr_t;
#endif
#endif

#ifndef _UINTPTR_T_DEFINED
#define _UINTPTR_T_DEFINED
#ifdef _WIN64
typedef unsigned __int64    uintptr_t;
#else
typedef unsigned __int32    uintptr_t;
#endif
#endif

// Limits for exact-width types
#define INT8_MIN         (-128)
#define INT16_MIN        (-32768)
#define INT32_MIN        (-2147483647 - 1)
#define INT64_MIN        (-9223372036854775807LL - 1)
#define INT8_MAX         127
#define INT16_MAX        32767
#define INT32_MAX        2147483647
#define INT64_MAX        9223372036854775807LL
#define UINT8_MAX        0xFFU
#define UINT16_MAX       0xFFFFU
#define UINT32_MAX       0xFFFFFFFFU
#define UINT64_MAX       0xFFFFFFFFFFFFFFFFULL

// Limits for least-width types (same as exact-width in this implementation)
#define INT_LEAST8_MIN   INT8_MIN
#define INT_LEAST16_MIN  INT16_MIN
#define INT_LEAST32_MIN  INT32_MIN
#define INT_LEAST64_MIN  INT64_MIN
#define INT_LEAST8_MAX   INT8_MAX
#define INT_LEAST16_MAX  INT16_MAX
#define INT_LEAST32_MAX  INT32_MAX
#define INT_LEAST64_MAX  INT64_MAX
#define UINT_LEAST8_MAX  UINT8_MAX
#define UINT_LEAST16_MAX UINT16_MAX
#define UINT_LEAST32_MAX UINT32_MAX
#define UINT_LEAST64_MAX UINT64_MAX

// Limits for fast-width types
#define INT_FAST8_MIN    INT32_MIN
#define INT_FAST16_MIN   INT32_MIN
#define INT_FAST32_MIN   INT32_MIN
#define INT_FAST64_MIN   INT64_MIN
#define INT_FAST8_MAX    INT32_MAX
#define INT_FAST16_MAX   INT32_MAX
#define INT_FAST32_MAX   INT32_MAX
#define INT_FAST64_MAX   INT64_MAX
#define UINT_FAST8_MAX   UINT32_MAX
#define UINT_FAST16_MAX  UINT32_MAX
#define UINT_FAST32_MAX  UINT32_MAX
#define UINT_FAST64_MAX  UINT64_MAX

// Pointer-sized integers
#define INTPTR_MIN       INT32_MIN
#define INTPTR_MAX       INT32_MAX
#define UINTPTR_MAX      UINT32_MAX

// Maximum-width integers
#define INTMAX_MIN       INT64_MIN
#define INTMAX_MAX       INT64_MAX
#define UINTMAX_MAX      UINT64_MAX

// Other
#define PTRDIFF_MIN      INTPTR_MIN
#define PTRDIFF_MAX      INTPTR_MAX

#ifndef SIZE_MAX
#define SIZE_MAX         UINTPTR_MAX
#endif

#define SIG_ATOMIC_MIN   INT32_MIN
#define SIG_ATOMIC_MAX   INT32_MAX

#define WCHAR_MIN        0
#define WCHAR_MAX        0xFFFF

#define WINT_MIN         0
#define WINT_MAX         0xFFFF

// Macros for integer constants
#define INT8_C(x)    ((int8_t)(x))
#define INT16_C(x)   ((int16_t)(x))
#define INT32_C(x)   (x)
#define INT64_C(x)   (x ## LL)

#define UINT8_C(x)   ((uint8_t)(x))
#define UINT16_C(x)  ((uint16_t)(x))
#define UINT32_C(x)  (x ## U)
#define UINT64_C(x)  (x ## ULL)

#define INTMAX_C(x)  INT64_C(x)
#define UINTMAX_C(x) UINT64_C(x)

#endif