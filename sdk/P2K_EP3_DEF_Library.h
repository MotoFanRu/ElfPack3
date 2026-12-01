#ifndef P2K_EP3_DEF_LIBRARY_H
#define P2K_EP3_DEF_LIBRARY_H

#include "P2K_SDK_Base.h"

#include <P2K_EP3_Base.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define DEF_LIB_HEADER_VALUE_OFFSET                        (6)
#define DEF_LIB_CONTENT_ADDR_OFFSET                        (2)
#define DEF_LIB_CONTENT_TYPE_OFFSET                        (11)
#define DEF_LIB_CONTENT_NAME_OFFSET                        (13)

#define DEF_LIB_HEADER_VALUE_PFW_MAX_LEN                   (80)
#define DEF_LIB_HEADER_VALUE_VER_MAX_LEN                   (16)
#define DEF_LIB_HEADER_VALUE_CPU_MAX_LEN                   (16)
#define DEF_LIB_CONTENT_SYM_NAME_MAX_LEN                   (80)
#define DEF_LIB_CONTENT_SYM_LINE_MAX_LEN                   (80 + 13)

#define DEF_LIB_HEADER_VALUE_VER_SLUG                      "EP3"
#define DEF_LIB_HEADER_VALUE_CPU_NONE                      "NONE"

#define DEF_LIB_CONTENT_CONST_MASK                         (0x0FFFFFFF)
#define DEF_LIB_CONTENT_CONST_BASE                         (0xC0000000)

#define DEF_LIB_SYMBOL_COUNT_MIN_LIMIT                     (2)
#define DEF_LIB_SYMBOL_COUNT_MAX_LIMIT                     (2048)
#define DEF_LIB_SYMBOL_COUNT_MAX_INDEX                     (0)
#define DEF_LIB_SYMBOL_COUNT_MAX_HASH                      (0x00000001)
#define DEF_LIB_SYMBOL_COUNT_INDEX                         (1)
#define DEF_LIB_SYMBOL_COUNT_HASH                          (0x00000002)
#define DEF_LIB_SYMBOL_COUNT_TOO_SMALL                     (3)

typedef struct tagDEF_LIB_SYM_T {
	UINT32 hash;
	UINT32 addr;
} DEF_LIB_SYM_T;

EP3_PUBLIC_API EP3_STATUS_T EP3_DEF_LIB_Reload(void);

// TODO:
STATUS EP3_DEF_Library_Get(UINT32 hash, UINT32 *value);
// TODO:
STATUS EP3_DEF_Library_Insert(DEF_LIB_SYM_T *lib, const UINT32 hash, const UINT32 addr);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL EP3_STATUS_T Check_PFW(const char *p);
EP3_INTERNAL EP3_STATUS_T Check_VER(const char *p);
EP3_INTERNAL EP3_STATUS_T Check_CPU(const char *p);
EP3_INTERNAL EP3_STATUS_T Parse_Symbol(DEF_LIB_SYM_T *sym, const char *p);

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Init(DEF_LIB_SYM_T *lib, const UINT32 max);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Count(DEF_LIB_SYM_T *lib);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Sort_Check(DEF_LIB_SYM_T *lib);
EP3_INTERNAL INT32 DEF_LIB_Get_Idx(const DEF_LIB_SYM_T *lib, const UINT32 hash);
EP3_INTERNAL UINT32 DEF_LIB_Get(const DEF_LIB_SYM_T *lib, const UINT32 hash, BOOL *found);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Add(DEF_LIB_SYM_T *lib, const UINT32 hash, const UINT32 addr);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Delete(DEF_LIB_SYM_T *lib, const UINT32 hash);
EP3_INTERNAL void DEF_LIB_Parse_Symbol_Error(const char *line);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Parse(DEF_LIB_SYM_T *lib, const char *buf, const UINT32 max);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Load(DEF_LIB_SYM_T *lib, const UINT16 max_def, const char *file_name);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* P2K_EP3_DEF_LIBRARY_H */
