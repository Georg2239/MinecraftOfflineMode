#if defined(_MSC_VER) && defined(_WIN32_WCE) && (_WIN32_WCE < 0x800) && !defined(__INTRIN_H_) && !defined(_INTRIN)
#define _STDINT

#ifdef _M_IX86
#include <x86intr.h>
#if (_WIN32_WCE >= 0x700) && (defined(__SSE2__) || defined(__AVX__))
#include <emmintrin.h>
#endif
#endif // _M_IX86

#endif