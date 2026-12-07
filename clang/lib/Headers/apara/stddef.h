/* APARA stddef.h: GENERATED from compiler/apara_types.py (complier_v2 H9). Do not edit. */
#if !defined(__need_size_t) && !defined(__need_ptrdiff_t) && !defined(__need_wchar_t) && !defined(__need_wint_t) && !defined(__need_NULL) && !defined(__need_max_align_t)
#define __APARA_STDDEF_ALL
#endif
#if (defined(__APARA_STDDEF_ALL) || defined(__need_size_t)) && !defined(__APARA_SIZE_T)
#define __APARA_SIZE_T
typedef unsigned long size_t;
#endif
#if (defined(__APARA_STDDEF_ALL) || defined(__need_ptrdiff_t)) && !defined(__APARA_PTRDIFF_T)
#define __APARA_PTRDIFF_T
typedef int ptrdiff_t;
#endif
/* wchar_t is declared so that a program using it parses and gets the D5 datatype error (c_policy) */
#if (defined(__APARA_STDDEF_ALL) || defined(__need_wchar_t)) && !defined(__APARA_WCHAR_T)
#define __APARA_WCHAR_T
typedef int wchar_t;
#endif
#if defined(__need_wint_t) && !defined(__APARA_WINT_T)
#define __APARA_WINT_T
typedef unsigned int wint_t;
#endif
#if defined(__APARA_STDDEF_ALL) || defined(__need_NULL)
#undef NULL
#define NULL ((void *)0)
#endif
/* offsetof (LLVM path, FE5 2026-11-18): natural C layout, so a byte offset is meaningful */
#if defined(__APARA_STDDEF_ALL)
#undef offsetof
#define offsetof(type, member) __builtin_offsetof(type, member)
#endif
#undef __need_size_t
#undef __need_ptrdiff_t
#undef __need_wchar_t
#undef __need_wint_t
#undef __need_NULL
#undef __need_max_align_t
#undef __APARA_STDDEF_ALL
