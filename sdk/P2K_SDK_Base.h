#ifndef P2K_SDK_BASE_H
#define P2K_SDK_BASE_H

#include "P2K_SDK_Features.h"
#include "P2K_SDK_Base_Host.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* P2K Types: Motorola-style uppercase, fixed-width style. */
#if !defined(FTR_DONT_DEFINE_SDK_P2K_TYPES)
	typedef __INT8_TYPE__              INT8;
	typedef __UINT8_TYPE__             UINT8;
	typedef __INT16_TYPE__             INT16;
	typedef __UINT16_TYPE__            UINT16;
	typedef __INT32_TYPE__             INT32;
	typedef __UINT32_TYPE__            UINT32;
	typedef __INT64_TYPE__             INT64;
	typedef __UINT64_TYPE__            UINT64;

	typedef __SIZE_TYPE__              SIZE_T;
	typedef __PTRDIFF_TYPE__           SSIZE_T;
	typedef __UINTPTR_TYPE__           UINTPTR;
	typedef __INTPTR_TYPE__            INTPTR;
	typedef __PTRDIFF_TYPE__           PTRDIFF;

	typedef float                      FLOAT32;  /* IEEE 754 single. */
	typedef double                     FLOAT64;  /* IEEE 754 double. */

	typedef void                       VOID;
#endif /* !FTR_DONT_DEFINE_SDK_P2K_TYPES */

/* C STD Types: `stdint.h` and `stddef.h` style. */
#if !defined(FTR_DONT_DEFINE_SDK_C_STD_TYPES)
	typedef __INT8_TYPE__              int8_t;
	typedef __UINT8_TYPE__             uint8_t;
	typedef __INT16_TYPE__             int16_t;
	typedef __UINT16_TYPE__            uint16_t;
	typedef __INT32_TYPE__             int32_t;
	typedef __UINT32_TYPE__            uint32_t;
	typedef __INT64_TYPE__             int64_t;
	typedef __UINT64_TYPE__            uint64_t;

	typedef __SIZE_TYPE__              size_t;
	typedef __PTRDIFF_TYPE__           ssize_t;
	typedef __UINTPTR_TYPE__           uintptr_t;
	typedef __INTPTR_TYPE__            intptr_t;
	typedef __PTRDIFF_TYPE__           ptrdiff_t;

	typedef float                      float32_t;  /* IEEE 754 single. */
	typedef double                     float64_t;  /* IEEE 754 double. */
#endif /* !FTR_DONT_DEFINE_SDK_C_STD_TYPES */

/* Rust-like Types: modern embedded style. */
#if !defined(FTR_DONT_DEFINE_SDK_RUST_TYPES)
	typedef __INT8_TYPE__              i8;
	typedef __UINT8_TYPE__             u8;
	typedef __INT16_TYPE__             i16;
	typedef __UINT16_TYPE__            u16;
	typedef __INT32_TYPE__             i32;
	typedef __UINT32_TYPE__            u32;
	typedef __INT64_TYPE__             i64;
	typedef __UINT64_TYPE__            u64;

	typedef __SIZE_TYPE__              usize;
	typedef __PTRDIFF_TYPE__           isize;

	typedef float                      f32;  /* IEEE 754 single. */
	typedef double                     f64;  /* IEEE 754 double. */
#endif /* !FTR_DONT_DEFINE_SDK_RUST_TYPES */

#if !defined(FTR_DONT_DEFINE_ADDR)
	#if defined(__SIZEOF_POINTER__)
		#if (__SIZEOF_POINTER__ == 4)
			typedef __UINT32_TYPE__    ADDR;
			#define PRI_ADDR           "0x%08X"
		#else /* HOST BUILDS */
			typedef __UINT64_TYPE__    ADDR;
			#if defined(__SIZEOF_LONG__) && (__SIZEOF_LONG__ == 8)
				#define PRI_ADDR       "0x%016lX"
			#else
				#define PRI_ADDR       "0x%016llX"
			#endif /* __SIZEOF_LONG__ && (__SIZEOF_LONG__ == 8) */
		#endif /* (__SIZEOF_POINTER__ == 8) */
	#else
		#error "Unsupported pointer size, please define ADDR manually!"
	#endif /* __SIZEOF_POINTER__ */
#endif /* !FTR_DONT_DEFINE_ADDR */

/* NULL */
#if !defined(FTR_DONT_DEFINE_SDK_NULL)
	#if !defined(__cplusplus)
		#define NULL                   ((void *) 0)
	#else
		#define NULL                   (0)
	#endif /* !__cplusplus */
#endif /* !FTR_DONT_DEFINE_SDK_NULL */

/* NULL_ADDR */
#if !defined(FTR_DONT_DEFINE_SDK_NULL_ADDR)
	#define NULL_ADDR                  ((ADDR) 0)
#endif /* !FTR_DONT_DEFINE_SDK_NULL_ADDR */

/* ASCII_NULL */
#if !defined(FTR_DONT_DEFINE_SDK_NULL_ASCII)
	#define ASCII_NULL                 '\0'
#endif /* !FTR_DONT_DEFINE_SDK_NULL_ASCII */

/* UNICODE_NULL */
#if !defined(FTR_DONT_DEFINE_SDK_NULL_UNICODE)
	#define UNICODE_NULL               L'\0'
#endif /* !FTR_DONT_DEFINE_SDK_NULL_UNICODE */

/* BOOL */
#if !defined(FTR_DONT_DEFINE_SDK_BOOL)
	typedef __UINT8_TYPE__             BOOL;

	#define TRUE                       ((BOOL) 1)
	#define FALSE                      ((BOOL) 0)
#endif /* !FTR_DONT_DEFINE_SDK_BOOL */

// TODO: Revert this?
// TODO: Comment RESULT_OK, RESULT_FAIL and then try to compile.
// If error drop it to EP3_STATUS_T except for tests.
/* RESULT STATUS */
#if !defined(FTR_DONT_DEFINE_SDK_RESULT_STATUS)
	enum tagSTATUS {
		RESULT_OK                      = 0x00000000,
		RESULT_FAIL                    = 0x00000001,
		/*
		RESULT_FAIL_WRONG_ARG,
		RESULT_FAIL_NOT_FOUND,
		RESULT_FAIL_FILE_NOT_FOUND,
		RESULT_FAIL_FILE_CANT_OPEN,
		RESULT_FAIL_FILE_CANT_READ,
		RESULT_FAIL_FILE_CANT_WRITE,
		RESULT_FAIL_NULL,
		RESULT_FAIL_CANT_ALLOC,
		RESULT_FAIL_CANT_CLONE,
		RESULT_FAIL_CANT_SEND,
		RESULT_FAIL_CANT_CREATE,
		RESULT_FAIL_CANT_REGISTER,
		RESULT_FAIL_ALREADY_RUNNING,
		RESULT_OK_CLEAN_MEMORY = 0x1000,
		*/
	};
	typedef __INT32_TYPE__             STATUS;
#endif /* !FTR_DONT_DEFINE_SDK_RESULT_STATUS */

/* BYTE / WORD / DWORD / QWORD */
#if !defined(FTR_DONT_DEFINE_SDK_BYTEWORDS)
	typedef __UINT8_TYPE__             BYTE;   /* 8-bit.  */
	typedef __UINT16_TYPE__            WORD;   /* 16-bit. */
	typedef __UINT32_TYPE__            DWORD;  /* 32-bit. */
	typedef __UINT64_TYPE__            QWORD;  /* 64-bit. */
#endif /* !FTR_DONT_DEFINE_SDK_BYTEWORDS */

/* WCHAR */
#if !defined(FTR_DONT_DEFINE_SDK_WIDECHAR)
	typedef __UINT16_TYPE__            WCHAR;
#endif /* !FTR_DONT_DEFINE_SDK_WIDECHAR */

/* ARRAY_SIZE */
#if !defined(FTR_DONT_DEFINE_ARRAY_SIZE)
	#define ARRAY_SIZE(array)          (sizeof(array) / sizeof((array)[0]))
#endif /* !FTR_DONT_DEFINE_ARRAY_SIZE */

/* Various Limits. */
#if !defined(FTR_DONT_DEFINE_LIMITS)
	#define CHAR_BIT                   (8)
	#define BYTE_BIT                   (8)
	#define BOOL_WIDTH                 (8)
	#define SCHAR_WIDTH                (8)
	#define UCHAR_WIDTH                (8)
	#define SHRT_WIDTH                 (__SIZEOF_SHORT__          * 8)
	#define USHRT_WIDTH                (__SIZEOF_SHORT__          * 8)
	#define INT_WIDTH                  (__SIZEOF_INT__            * 8)
	#define UINT_WIDTH                 (__SIZEOF_INT__            * 8)
	#define LONG_WIDTH                 (__SIZEOF_LONG__           * 8)
	#define ULONG_WIDTH                (__SIZEOF_LONG__           * 8)
	#define LLONG_WIDTH                (__SIZEOF_LONG_LONG__      * 8)
	#define ULLONG_WIDTH               (__SIZEOF_LONG_LONG__      * 8)
	#define FLOAT_WIDTH                (__SIZEOF_FLOAT__          * 8)
	#define DOUBLE_WIDTH               (__SIZEOF_DOUBLE__         * 8)

	/* Since we use -funsigned-char on both ARM and M-CORE. */
	#define CHAR_MIN                   (0)
	#define CHAR_MAX                   (255)
	#define SCHAR_MIN                  (-128)
	#define SCHAR_MAX                  (127)
	#define UCHAR_MIN                  (0)
	#define UCHAR_MAX                  (255)
	#define SHRT_MIN                   (-32768)
	#define SHRT_MAX                   (32767)
	#define USHRT_MIN                  (0)
	#define USHRT_MAX                  (65535)
	#define INT_MIN                    (-2147483647 - 1)
	#define INT_MAX                    (2147483647)
	#define UINT_MIN                   (0U)
	#define UINT_MAX                   (4294967295U)
	#define LLONG_MIN                  (-9223372036854775807LL - 1LL)
	#define LLONG_MAX                  (9223372036854775807LL)
	#define ULLONG_MIN                 (0LLU)
	#define ULLONG_MAX                 (18446744073709551615LLU)

	#define LONG_MIN                   ((__SIZEOF_LONG__ == 4) ? INT_MIN : LLONG_MIN)
	#define LONG_MAX                   ((__SIZEOF_LONG__ == 4) ? INT_MAX : LLONG_MAX)
	#define ULONG_MIN                  ((__SIZEOF_LONG__ == 4) ? UINT_MIN : ULLONG_MIN)
	#define ULONG_MAX                  ((__SIZEOF_LONG__ == 4) ? UINT_MAX : ULLONG_MAX)

	#define FLT_MIN                    (1.17549435E-38F)
	#define FLT_MAX                    (3.40282347E+38F)
	#define FLT_EPSILON                (1.19209290E-7F)
	#define DBL_MIN                    (2.2250738585072014E-308)
	#define DBL_MAX                    (1.7976931348623157E+308)
	#define DBL_EPSILON                (2.2204460492503131E-16)

	#define INT8_MIN                   (SCHAR_MIN)
	#define INT8_MAX                   (SCHAR_MAX)
	#define UINT8_MIN                  (UCHAR_MIN)
	#define UINT8_MAX                  (UCHAR_MAX)
	#define INT16_MIN                  (SHRT_MIN)
	#define INT16_MAX                  (SHRT_MAX)
	#define UINT16_MIN                 (USHRT_MIN)
	#define UINT16_MAX                 (USHRT_MAX)
	#define INT32_MIN                  (INT_MIN)
	#define INT32_MAX                  (INT_MAX)
	#define UINT32_MIN                 (UINT_MIN)
	#define UINT32_MAX                 (UINT_MAX)
	#define INT64_MIN                  (LLONG_MIN)
	#define INT64_MAX                  (LLONG_MAX)
	#define UINT64_MIN                 (ULLONG_MIN)
	#define UINT64_MAX                 (ULLONG_MAX)

	#define FLOAT32_MIN                (FLT_MIN)
	#define FLOAT32_MAX                (FLT_MAX)
	#define FLOAT64_MIN                (DBL_MIN)
	#define FLOAT64_MAX                (DBL_MAX)

	#define SIZE_WIDTH                 (__SIZEOF_POINTER__ * 8)
	#define SIZE_MIN                   ((__SIZEOF_POINTER__ == 4) ? UINT_MIN : ULLONG_MIN)
	#define SIZE_MAX                   ((__SIZEOF_POINTER__ == 4) ? UINT_MAX : ULLONG_MAX)
	#define SSIZE_WIDTH                (__SIZEOF_POINTER__ * 8)
	#define SSIZE_MIN                  ((__SIZEOF_POINTER__ == 4) ? INT_MIN : LLONG_MIN)
	#define SSIZE_MAX                  ((__SIZEOF_POINTER__ == 4) ? INT_MAX : LLONG_MAX)

	#define UINTPTR_WIDTH              (__SIZEOF_POINTER__ * 8)
	#define UINTPTR_MIN                ((__SIZEOF_POINTER__ == 4) ? UINT_MIN : ULLONG_MIN)
	#define UINTPTR_MAX                ((__SIZEOF_POINTER__ == 4) ? UINT_MAX : ULLONG_MAX)
	#define INTPTR_WIDTH               ((__SIZEOF_POINTER__ == 4) ? INT_WIDTH : LLONG_WIDTH)
	#define INTPTR_MIN                 ((__SIZEOF_POINTER__ == 4) ? INT_MIN : LLONG_MIN)
	#define INTPTR_MAX                 ((__SIZEOF_POINTER__ == 4) ? INT_MAX : LLONG_MAX)
	#define PTRDIFF_WIDTH              ((__SIZEOF_POINTER__ == 4) ? INT_WIDTH : LLONG_WIDTH)
	#define PTRDIFF_MIN                ((__SIZEOF_POINTER__ == 4) ? INT_MIN : LLONG_MIN)
	#define PTRDIFF_MAX                ((__SIZEOF_POINTER__ == 4) ? INT_MAX : LLONG_MAX)

	#define BYTE_WIDTH                 (BYTE_BIT)
	#define BYTE_MIN                   (UCHAR_MIN)
	#define BYTE_MAX                   (UCHAR_MAX)
	#define WORD_WIDTH                 (USHRT_WIDTH)
	#define WORD_MIN                   (USHRT_MIN)
	#define WORD_MAX                   (USHRT_MAX)
	#define DWORD_WIDTH                (UINT_WIDTH)
	#define DWORD_MIN                  (UINT_MIN)
	#define DWORD_MAX                  (UINT_MAX)
	#define QWORD_WIDTH                (ULLONG_WIDTH)
	#define QWORD_MIN                  (ULLONG_MIN)
	#define QWORD_MAX                  (ULLONG_MAX)

	/* Since we use -fshort-wchar on both ARM and M-CORE. */
	#define WCHAR_WIDTH                (USHRT_WIDTH)
	#define WCHAR_MIN                  (USHRT_MIN)
	#define WCHAR_MAX                  (USHRT_MAX)
#endif /* !FTR_DONT_DEFINE_LIMITS */

/* UNUSED */
#if !defined(FTR_DONT_DEFINE_UNUSED)
	#define UNUSED(x)                  ((void) (x))
#endif /* !FTR_DONT_DEFINE_UNUSED */

/* DEPRECATED */
#if !defined(FTR_DONT_DEFINE_DEPRECATED_MACROS)
	#define DEPRECATED(x)              __attribute__((deprecated(x)))
#endif /* !FTR_DONT_DEFINE_DEPRECATED_MACROS */

/* RAW_DATA */
#if defined(FTR_WARN_ON_RAW_DATA_ACCESS)
	#define RAW_DATA                   __attribute__((deprecated("Use GET_DATA(x), GET_DATA_ADDR(x) instead!")))
#else
	#define RAW_DATA
#endif /* FTR_WARN_ON_RAW_DATA_ACCESS */

/* DATA Macros. */
#if !defined(FTR_DONT_DEFINE_ACCESS_MACROS)
	#define GET_DATA(x)                ((ADDR) (x))
	#define GET_DATA_ADDR(x)           ((ADDR) (&x))
	#define GET_FUNC_ADDR(x)           ((ADDR) (&x))
#endif /* !FTR_DONT_DEFINE_ACCESS_MACROS */

/* IS Macros. */
#if !defined(FTR_DONT_DEFINE_IS_MACROS)
	#define IS_NULL(x)                 ((x) == NULL)
	#define IS_NOT_NULL(x)             ((x) != NULL)
	#define IS_NULL_ADDR(x)            ((x) == NULL_ADDR)
	#define IS_NOT_NULL_ADDR(x)        ((x) != NULL_ADDR)
	#define IS_ZERO(x)                 ((x) == 0)
	#define IS_NOT_ZERO(x)             ((x) != 0)
	#define IS_EMPTY_STR(str)          (((str) == NULL) || ((str)[0] == '\0'))
	#define IS_NON_EMPTY_STR(str)      (((str) != NULL) && ((str)[0] != '\0'))
#endif /* !FTR_DONT_DEFINE_IS_MACROS */

/* Visibility linkage. */
#if !defined(FTR_DONT_DEFINE_VISIBILITY_MACROS)
	#define EP3_INLINE                 static inline
	#define EP3_INTERNAL               static
	#define EP3_EXTERNAL               extern
	#define EP3_FIRMWARE               extern
	#define EP3_PUBLIC_API             extern
	#define EP3_ENTRY_POINT            extern
#endif /* !FTR_DONT_DEFINE_VISIBILITY_MACROS */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_SDK_BASE_H */
