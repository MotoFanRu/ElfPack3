#ifndef P2K_EP3_ELF_SO_LOADER_H
#define P2K_EP3_ELF_SO_LOADER_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_ELF_Loader.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define ELF_ESO_MAX_NAME_LEN           (32)

typedef struct tagELF_ESO_T {
	Elf32_Addr virt_base;
	Elf32_Addr phys_base;
	UINT32 load_size;
	Elf32_Sym *sym_table;
	char *str_table;
	Elf32_Word dyn_tags[ELF_LDR_DYN_TAGS_COUNT];
	struct tagELF_ESO_T *needed[ELF_LDR_MAX_DT_NEEDED];
	UINT32 needed_cnt;
	char name[ELF_ESO_MAX_NAME_LEN];
	WCHAR path[BSG_MAX_FILE_PATH_LENGTH];
	Elf32_Word *hash_table;
	UINT32 refs;
	BOOL active;
	ELF_ESO_KIND_T kind;
} ELF_ESO_T;

struct tagESO_TBL_T {
	UINT16 max;
	UINT16 cnt;
	ELF_ESO_T *libs;
};

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Init(ESO_TBL_T **eso_tbl, UINT16 max);

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Sym_Resolve(ADDR *sym, const char *name);

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Attach_Needed(ELF_ESO_T *lib, ELF_DYN_T *dyn);
EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Process_Needed(ELF_DYN_T *dyn, const WCHAR *dpath);

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Register(ELF_ESO_T **lib, ELF_DYN_T *dyn);
EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Unregister(Elf32_Addr phys_base);

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ESO_dlopen(ELF_ESO_T **lib, const WCHAR *fpath);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_ESO_dlsym(ADDR *addr, const ELF_ESO_T *lib, const char *name);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_ESO_dlclose(ELF_ESO_T *lib);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL ADDR ELF_ESO_Sym_Find(BOOL *found, const ELF_ESO_T *lib, const char *name);

EP3_INTERNAL EP3_STATUS_T ELF_ESO_Find(ELF_ESO_T **so_lib, const char *name);
EP3_INTERNAL EP3_STATUS_T ELF_ESO_Fill_Name(ELF_ESO_T *lib, const ELF_DYN_T *dyn, const char *name);

EP3_INTERNAL EP3_STATUS_T ELF_ESO_Load(ELF_ESO_T **so_lib, const WCHAR *fpath);
EP3_INTERNAL EP3_STATUS_T ELF_ESO_Free(ELF_ESO_T *so_lib);

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_ELF_SO_LOADER_H */
