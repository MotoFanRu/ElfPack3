#ifndef P2K_EP3_ELF_LOADER_H
#define P2K_EP3_ELF_LOADER_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_Args.h"
#include "P2K_EP3_ELF.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

enum tagELF_FLAVOR_T {
	ELF_EP1                            = 0x00,
	ELF_EP2                            = 0x01,
	ELF_EP3                            = 0x02,
	ELF_EM1                            = 0x03,
	ELF_EM2                            = 0x04,
	ELF_UNK                            = 0x05
};
typedef UINT8                          ELF_FLAVOR_T;

// EXL, 31-Oct-2026: Dynamic tags cache size, covers DT_INIT/FINI arrays (up to 28).
#define ELF_LDR_DYN_TAGS_COUNT         (DT_FINI_ARRAYSZ + 1)

#define ELF_LDR_MAX_DT_NEEDED              (8)

enum tagELF_ESO_KIND_T {
	ELF_ESO_KIND_LIB                   = 0x00,
	ELF_ESO_KIND_ELF                   = 0x01,
};
typedef UINT8                          ELF_ESO_KIND_T;

typedef struct tagELF_DYN_T {
	Elf32_Addr virt_base;
	Elf32_Addr phys_base;
	UINT32 load_size;
	Elf32_Sym *sym_table;
	char *str_table;
	Elf32_Word dyn_tags[ELF_LDR_DYN_TAGS_COUNT];
	struct tagELF_ESO_T *needed_so[ELF_LDR_MAX_DT_NEEDED];
	UINT32 needed_cnt;
	Elf32_Word needed_off[ELF_LDR_MAX_DT_NEEDED];
	UINT32 needed_so_cnt;
} ELF_DYN_T;

/*
 * EXL, 15-Nov-2026:
 *
 * Функция точки входа бинарного образа, при возвращении результата
 * исполнения `STATUS_EP3_OK_FREE_MEMORY` автоматически освобождает память и
 * восстанавливает клонированные блоки.
 */
typedef EP3_STATUS_T (* EP3_ELF_LOADER_FUNC_T)(EXEC_ARGS_T *args);

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_Check_Header(const Elf32_Ehdr *ehdr);
EP3_EXTERNAL ELF_FLAVOR_T ELF_LDR_Check_Flavor(const Elf32_Ehdr *ehdr);

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_DYN_Load(
	ELF_DYN_T *dyn,
	LOAD_ARGS_T *args,
	const Elf32_Ehdr *ehdr,
	DL_FS_HANDLE_T file_handle
);
EP3_EXTERNAL EP3_STATUS_T ELF_LDR_DYN_Link(ELF_DYN_T *dyn, const WCHAR *dpath);

EP3_EXTERNAL EP3_STATUS_T ELF_LDR_Run_Init(const ELF_DYN_T *dyn);
EP3_EXTERNAL EP3_STATUS_T ELF_LDR_Run_Fini(const ELF_DYN_T *dyn);

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ELF_Load(LOAD_ARGS_T *args);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_ELF_Free(LOAD_ARGS_T *args);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL UINT32 ELF_LDR_Calc_Size(ADDR *addr, const Elf32_Phdr *phdrs, const Elf32_Ehdr *ehdr);

EP3_INTERNAL EP3_STATUS_T ELF_LDR_EP3_Load(
	LOAD_ARGS_T *args,
	const Elf32_Ehdr *ehdr,
	DL_FS_HANDLE_T file_handle
);

EP3_INTERNAL EP3_STATUS_T ELF_LDR_Jump_To(EXEC_ARGS_T *args);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_ELF_LOADER_H */
