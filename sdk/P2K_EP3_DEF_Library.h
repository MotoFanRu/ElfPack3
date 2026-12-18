#ifndef P2K_EP3_DEF_LIBRARY_H
#define P2K_EP3_DEF_LIBRARY_H

#include "P2K_SDK_Base.h"
#include "P2K_AFW_Event.h"

#include "P2K_EP3_Base.h"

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

#define DEF_LIB_HASH_PROBABLY_CONSTANT(x) \
	(((x) & ~((AFW_EVENT_CODE_T) DEF_LIB_CONTENT_CONST_MASK)) == ((AFW_EVENT_CODE_T) DEF_LIB_CONTENT_CONST_BASE))

typedef struct tagDEF_LIB_SYM_T {
	UINT32 hash;
	ADDR addr;
} DEF_LIB_SYM_T;

struct tagDEF_LIB_T {
	UINT16 max;
	UINT16 cnt;
	DEF_LIB_SYM_T *lib;
};

EP3_EXTERNAL ADDR DEF_LIB_Get_Value(BOOL *found, UINT32 hash);
EP3_EXTERNAL EP3_STATUS_T DEF_LIB_Init(DEF_LIB_T **def, UINT16 max, const char *file_name);

EP3_PUBLIC_API EP3_STATUS_T EP3_DEF_LIB_Reload(void);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL BOOL Check_PFW(const char *p);
EP3_INTERNAL BOOL Check_VER(const char *p);
EP3_INTERNAL BOOL Check_CPU(const char *p);
EP3_INTERNAL EP3_STATUS_T Parse_Symbol(DEF_LIB_SYM_T *sym, const char *p);

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Sort_Check(DEF_LIB_T *def);
EP3_INTERNAL INT32 DEF_LIB_Get_Idx(const DEF_LIB_T *def, UINT32 hash);
EP3_INTERNAL ADDR DEF_LIB_Get(BOOL *found, const DEF_LIB_T *def, UINT32 hash);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Insert(DEF_LIB_T *def, UINT32 hash, ADDR addr);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Delete(DEF_LIB_T *def, UINT32 hash);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Parse(DEF_LIB_T *def, const char *buf);
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Load(DEF_LIB_T *def, const char *file_name);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* P2K_EP3_DEF_LIBRARY_H */
