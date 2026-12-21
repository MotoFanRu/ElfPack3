#include <P2K_SDK_Base.h>
#include <P2K_DL_File_System.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_Hash_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_DEF_Library.h>
#include <P2K_EP3_Exec_Manager.h>
#include <P2K_EP3_ELF.h>
#include <P2K_EP3_ELF_Loader.h>
#include <P2K_EP3_ELF_SO_Loader.h>

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Init(ESO_TBL_T **eso_tbl, const UINT16 max) {
	P();

	if (IS_NULL(eso_tbl)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	*eso_tbl = NULL;

	if (IS_ZERO(max)) {
		P();
		return STATUS_ESO_FAIL_ARGS_WRONG;
	}

	ESO_TBL_T *eso = (ESO_TBL_T *) MEM_Alloc(sizeof(ESO_TBL_T));
	if (IS_NULL(eso)) {
		L("[EP3 ESO E]: Cant alloc: %d\n", (INT32) sizeof(ESO_TBL_T));
		P();
		return STATUS_ESO_FAIL_CANT_ALLOCATE;
	}
	memset(eso, 0, sizeof(ESO_TBL_T));

	eso->cnt = 0;
	eso->max = max;
	eso->libs = (ELF_ESO_T *) MEM_Alloc(sizeof(ELF_ESO_T) * eso->max);
	if (IS_NULL(eso->libs)) {
		L("[EP3 ESO E]: Cant alloc: %d\n", (INT32) sizeof(ESO_TBL_T));
		MEM_Free((void *) eso);
		return STATUS_ESO_FAIL_CANT_ALLOCATE;
	}
	memset(eso->libs, 0, sizeof(ELF_ESO_T) * eso->max);

	*eso_tbl = eso;
	return STATUS_ESO_OK;
}

EP3_INTERNAL ADDR ELF_ESO_Sym_Find(BOOL *found, const ELF_ESO_T *lib, const char *name) {
	P();

	if (IS_NULL(found)) {
		P();
		return NULL_ADDR;
	}
	*found = FALSE;

	if (IS_NULL(lib)) {
		P();
		return NULL_ADDR;
	}

	if (IS_EMPTY_STR(name)) {
		P();
		return NULL_ADDR;
	}

	if (
		IS_NULL(lib->str_table)  ||
		IS_NULL(lib->sym_table)  ||
		IS_NULL(lib->hash_table)
	) {
		return NULL_ADDR;
	}

	const UINT32 hash = ELFHASH32(name);

	const UINT32 n_bucket = lib->hash_table[0];
	if (IS_ZERO(n_bucket)) {
		return NULL_ADDR;
	}

	const UINT32 *bucket = &lib->hash_table[2];
	const UINT32 *chain = &lib->hash_table[2 + n_bucket];

	for (UINT32 sym_idx = bucket[hash % n_bucket]; sym_idx != SHN_UNDEF; sym_idx = chain[sym_idx]) {
		const Elf32_Sym *sym = &lib->sym_table[sym_idx];
		if (IS_ZERO(sym->st_value) || (sym->st_shndx == SHN_UNDEF)) {
			continue;
		}
		if (IS_NOT_ZERO(PORTABLE_strncmp(&lib->str_table[sym->st_name], name, ELF_ESO_MAX_NAME_LEN))) {
			continue;
		}

		UINT8 sym_type = sym->st_info & 0x0F;
		if (
			(sym_type != STT_NOTYPE) &&
			(sym_type != STT_OBJECT) &&
			(sym_type != STT_FUNC)
		) {
			continue;
		}

		const ADDR addr = (ADDR) lib->phys_base + sym->st_value - lib->virt_base;

		*found = TRUE;
		return addr;
	}

	return NULL_ADDR;
}

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Sym_Resolve(ADDR *sym, const char *name) {
	P();

	if (IS_NULL(sym)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	*sym = NULL_ADDR;

	if (IS_EMPTY_STR(name)) {
		P();
		return STATUS_ESO_FAIL_ARGS_EMPTY;
	}

	BOOL found;
	ADDR addr = DEF_LIB_Get_Value(&found, FNV1A32(name));
	if (found) {
		D("[EP3 ESO D]: Found '%s' in DEF: 0x%08X\n", name, (UINT32) addr);
		*sym = addr;
		return STATUS_ESO_OK;
	}

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}

	for (UINT32 i = 0; i < bsg->eso->cnt; ++i) {
		ELF_ESO_T *so = &bsg->eso->libs[i];
		if (!so->active) {
			continue;
		}
		addr = ELF_ESO_Sym_Find(&found, so, name);
		if (found) {
			D("[EP3 ESO D]: Found: '%s' in '%s' at 0x%08X\n", name, so->name, addr);
			*sym = addr;
			return STATUS_ESO_OK;
		}
	}

	L("[EP3 ESO E]: Not found: %s\n", name);

	return STATUS_ESO_FAIL_NOT_FOUND;
}

EP3_INTERNAL EP3_STATUS_T ELF_ESO_Find(ELF_ESO_T **so_lib, const char *name) {
	P();

	if (IS_NULL(so_lib)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	*so_lib = NULL;

	if (IS_EMPTY_STR(name)) {
		P();
		return STATUS_ESO_FAIL_ARGS_WRONG;
	}

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}

	for (UINT32 i = 0; i < bsg->eso->cnt; ++i) {
		ELF_ESO_T *so = &bsg->eso->libs[i];
		if (
			(so->active)                                                    &&
			(so->kind == ELF_ESO_KIND_LIB)                                  &&
			IS_ZERO(PORTABLE_strncmp(so->name, name, ELF_ESO_MAX_NAME_LEN))
		) {
			P();
			*so_lib = so;
			return STATUS_ESO_OK;
		}
	}

	return STATUS_ESO_FAIL_NOT_FOUND;
}

EP3_INTERNAL EP3_STATUS_T ELF_ESO_Fill_Name(ELF_ESO_T *lib, const ELF_DYN_T *dyn, const char *name) {
	if (IS_NOT_ZERO(dyn->dyn_tags[DT_SONAME]) && IS_NOT_NULL(dyn->str_table)) {
		const char *soname = &dyn->str_table[dyn->dyn_tags[DT_SONAME]];
		if (IS_NON_EMPTY_STR(soname)) {
			PORTABLE_strncpy(lib->name, soname, ELF_ESO_MAX_NAME_LEN - 1);
			lib->name[ELF_ESO_MAX_NAME_LEN - 1] = ASCII_NULL;
			return STATUS_ESO_OK;
		}
	}

	/*
	 * EXL, 15-Nov-2024:
	 *
	 * Fallback it to...?
	 */

	L("[EP3 ESO I]: Fallback to: %s\n", name);

	PORTABLE_strncpy(lib->name, name, ELF_ESO_MAX_NAME_LEN - 1);
	lib->name[ELF_ESO_MAX_NAME_LEN - 1] = ASCII_NULL;

	return STATUS_ESO_FAIL;
}

EP3_INTERNAL EP3_STATUS_T ELF_ESO_Load(ELF_ESO_T **so_lib, const WCHAR *fpath) {
	P();

	if (IS_NULL(so_lib)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	*so_lib = NULL;

	if (IS_EMPTY_STR(fpath)) {
		P();
		return STATUS_ESO_FAIL_ARGS_EMPTY;
	}

	char name[BSG_MAX_FILE_NAME_LENGTH];

	WCHAR dpath[BSG_MAX_DIR_PATH_LENGTH];
	WCHAR fname[BSG_MAX_FILE_NAME_LENGTH];

	EP3_STATUS_T ret_status = FS_Split_File_Path(fname, dpath, fpath);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	PORTABLE_u_utoa(fname, name);

	ELF_ESO_T *existing = NULL;
	ret_status = ELF_ESO_Find(&existing, name);
	if (ret_status == STATUS_ESO_OK) {
		existing->refs++;
		D("[EP3 ESO D]: Reusing: %s, refs=%d\n", existing->name, (INT32) existing->refs);
		*so_lib = existing;
		return STATUS_ESO_OK;
	}

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}
	if (IS_NULL(bsg->eso) || IS_NULL(bsg->eso->libs)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}

	if (bsg->eso->cnt >= bsg->eso->max) {
		L("[ELF ESO E]: Too many libs: %d\n", bsg->eso->cnt);
		return STATUS_ESO_FAIL_TOO_MANY_LIBS;
	}

	ELF_ESO_T *so = &bsg->eso->libs[bsg->eso->cnt];
	memset(so, 0, sizeof(ELF_ESO_T));

	LOAD_ARGS_T args = { 0 };

	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = FS_FILE_SIZE_TOO_LARGE;

	const WCHAR *paths[4] = { NULL };
	UINT8 paths_cnt = 0;
	paths[paths_cnt++] = dpath;
	for (UINT8 i = 0; i < bsg->cfg->libpath_cnt; ++i) {
		paths[paths_cnt++] = bsg->cfg->libpath[i].path;
	}
	ret_status = FS_Find_Resolver(args.fpath, fname, paths, paths_cnt);
	if (ret_status != STATUS_ESO_OK) {
		L("[ELF ESO E]: Not found: %s", name);
		return ret_status;
	}
	so->path[0] = UNICODE_NULL;
	PORTABLE_u_strncat(so->path, args.fpath, PORTABLE_u_strlen(args.fpath));

	DL_FS_HANDLE_T file_handle;
	ret_status = FS_Check_Open_File(
		&file_handle, &args.load_size, args.min_size, args.max_size, DL_FS_READ_MODE, args.fpath
	);
	if (ret_status != STATUS_FST_OK) {
		L("[EP3 ESO E]: (FS_Check_Open_File) ret=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}
	ret_status = FS_Split_File_Path(args.fname, args.dpath, args.fpath);
	if (ret_status != STATUS_FST_OK) {
		P();
		return ret_status;
	}

	Elf32_Ehdr elf_header;
	DL_FS_COUNT_T read_elements_count;
	const DL_FS_RESULT_T ret_fs_status = DL_FsReadFile(
		&elf_header, sizeof(Elf32_Ehdr), 1, file_handle, &read_elements_count
	);
	if ((ret_fs_status != DL_FS_RESULT_SUCCESS) || (read_elements_count != 1)) {
		P();
		return STATUS_ESO_FAIL_EHDR_READ;
	}

	ret_status = ELF_LDR_Check_Header(&elf_header);
	if (ret_status != STATUS_ELF_OK) {
		L("[EP3 ESO E]: (ELF_LDR_Check_Header) ret=0x%08X\n", (UINT32) ret_status);
		DL_FsCloseFile(file_handle);
		return ret_status;
	}
	if (elf_header.e_type != ET_DYN) {
		L("[EP3 ESO E]: Library is not ET_DYN (3): %s, e_type=%d\n", name, (INT32) elf_header.e_type);
		DL_FsCloseFile(file_handle);
		return STATUS_ESO_FAIL_NOT_LIB;
	}

	const ELF_FLAVOR_T elf_flavor = ELF_LDR_Check_Flavor(&elf_header);
	if (elf_flavor != ELF_EP3) {
		L("[EP3 ESO E]: Wrong ELF Flavor: 0x%02X\n", (UINT8) elf_flavor);
		DL_FsCloseFile(file_handle);
		return STATUS_ESO_FAIL_FLAVOR;
	}

	ELF_DYN_T dyn;
	ret_status = ELF_LDR_DYN_Load(&dyn, &args, &elf_header, file_handle);
	if (ret_status != STATUS_ELF_OK) {
		L("[EP3 ESO E]: Cannot dyn load library: %s, error=0x%08X\n", name, (UINT32) ret_status);
		return ret_status;
	}

	DL_FsCloseFile(file_handle);

	// EXL, 31-Oct-2026: Fill the record and activate it BEFORE the link pass: the
	//   DT_NEEDED libraries may import this library exports (circular ELF <-> .so),
	//   export addresses are valid right after deployment.
	so->kind = ELF_ESO_KIND_LIB;
	so->phys_base = dyn.phys_base;
	so->virt_base = dyn.virt_base;
	so->load_size = dyn.load_size;
	memcpy(so->dyn_tags, dyn.dyn_tags, sizeof(Elf32_Word) * ELF_LDR_DYN_TAGS_COUNT);
	so->sym_table = dyn.sym_table;
	so->str_table = dyn.str_table;
	so->hash_table =
		IS_NOT_ZERO(dyn.dyn_tags[DT_HASH]) ?
			(Elf32_Word *) (dyn.phys_base + dyn.dyn_tags[DT_HASH] - dyn.virt_base) :
			NULL;
	so->needed_cnt = 0;
	so->refs = 1;
	ret_status = ELF_ESO_Fill_Name(so, &dyn, name);
	if (ret_status != STATUS_ELF_OK) {
		P();
		UNUSED(ret_status);
	}
	so->active = TRUE;
	bsg->eso->cnt += 1;

	if (IS_NULL(so->hash_table)) {
		L("[EP3 ESO W]: Library has no DT_HASH, cannot export syms: %s\n", so->name);
	}

	// EXL, 31-Oct-2026: Pass 2: load DT_NEEDED dependencies, then relocate.
	ret_status = ELF_LDR_DYN_Link(&dyn, args.dpath);
	if (ret_status != STATUS_ELF_OK) {
		L("[EP3 ESO E]: Cannot link library: %s, error=0x%08X\n", name, (UINT32) ret_status);
		bsg->eso->cnt -= 1;
		memset(so, 0, sizeof(ELF_ESO_T));
		return ret_status;
	}

	// EXL, 31-Oct-2026: Keep the loaded DT_NEEDED references for the release path.
	for (UINT32 i = 0; i < dyn.needed_so_cnt; ++i) {
		if (so->needed_cnt < ELF_LDR_MAX_DT_NEEDED) {
			so->needed[so->needed_cnt++] = dyn.needed_so[i];
		} else {
			L("[EP3 ESO W]: Too many DT_NEEDED dependencies: %s\n", so->name);
			ELF_ESO_Free(dyn.needed_so[i]);
		}
	}

	ret_status = ELF_LDR_Run_Init(&dyn);
	if (ret_status != STATUS_ELF_OK) {
		P();
		bsg->eso->cnt -= 1;
		memset(so, 0, sizeof(ELF_ESO_T));
		return ret_status;
	}

	L(
		"[EP3 ESO I]: Loaded '%s' at 0x%08X (%d bytes), refs=%d\n",
		so->name, so->phys_base, so->load_size, so->refs
	);

	*so_lib = so;

	return STATUS_ESO_OK;
}

EP3_INTERNAL EP3_STATUS_T ELF_ESO_Free(ELF_ESO_T *lib) {
	P();

	if (IS_NULL(lib)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}

	if (!lib->active) {
		P();
		return STATUS_ESO_FAIL_NOT_ACTIVE;
	}

	if (lib->kind != ELF_ESO_KIND_LIB) {
		P();
		return STATUS_ESO_FAIL_NOT_LIB;
	}

	if (lib->refs > 1) {
		lib->refs -= 1;
		L("[EP3 ESO I]: Released: %s, refs=%d\n", lib->name, lib->refs);
		return STATUS_ESO_OK;
	}

	// EXL, 31-Oct-2026: Last user is gone — full teardown.
	L(
		"[EP3 ESO I]: Unloading: %s at 0x%08X (%d bytes).\n",
		lib->name, lib->phys_base, lib->load_size
	);

	ELF_DYN_T dyn = { 0 };
	dyn.phys_base = lib->phys_base;
	dyn.virt_base = lib->virt_base;
	memcpy(dyn.dyn_tags, lib->dyn_tags, sizeof(Elf32_Word) * ELF_LDR_DYN_TAGS_COUNT);
	EP3_STATUS_T ret_status = ELF_LDR_Run_Fini(&dyn);
	if (ret_status != STATUS_ELF_OK) {
		P();
		return ret_status;
	}

	for (UINT32 i = 0; i < lib->needed_cnt; ++i) {
		ret_status = ELF_ESO_Free(lib->needed[i]);
		if (ret_status != STATUS_ESO_OK) {
			P();
			return ret_status;
		}
	}

	ret_status = ECM_Exec_Unregister(lib->path);
	if (ret_status != STATUS_ECM_OK) {
		P();
		return ret_status;
	}

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg) || IS_NULL(bsg->eso) || IS_NULL(bsg->eso->libs)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}

	INT32 found_idx = -1;
	for (UINT32 i = 0; i < bsg->eso->cnt; ++i) {
		if (&bsg->eso->libs[i] == lib) {
			found_idx = (INT32) i;
			break;
		}
	}

	if (found_idx < 0) {
		P();
		return STATUS_ESO_FAIL_NOT_FOUND;
	}

	for (UINT32 i = (UINT32) found_idx; i < (UINT32) bsg->eso->cnt - 1; ++i) {
		bsg->eso->libs[i] = bsg->eso->libs[i + 1];
	}

	bsg->eso->cnt -= 1;
	memset(&bsg->eso->libs[bsg->eso->cnt], 0, sizeof(ELF_ESO_T));

	return STATUS_ESO_OK;
}

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Attach_Needed(ELF_ESO_T *lib, ELF_DYN_T *dyn) {
	P();

	if (IS_NULL(lib)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	if (IS_NULL(dyn)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}

	if (lib->kind != ELF_ESO_KIND_ELF) {
		P();
		return STATUS_ESO_FAIL_ARGS_WRONG;
	}

	for (UINT32 i = 0; i < dyn->needed_so_cnt; ++i) {
		if (lib->needed_cnt < ELF_LDR_MAX_DT_NEEDED) {
			lib->needed[lib->needed_cnt++] = dyn->needed_so[i];
		} else {
			L("[EP3 ESO W]: Too many ELF DT_NEEDED dependencies to attach: %d\n", (INT32) lib->needed_cnt);
			ELF_ESO_Free(dyn->needed_so[i]);
			return STATUS_ESO_FAIL_TOO_MANY_ELFS;
		}
	}

	return STATUS_ESO_OK;
}

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Process_Needed(ELF_DYN_T *dyn, const WCHAR *dpath) {
	P();

	if (IS_NULL(dyn)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	if (IS_NULL(dpath)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}

	if (dyn->needed_cnt > ELF_LDR_MAX_DT_NEEDED) {
		P();
		L(
			"[EP3 ESO E]: Too many DT_NEEDED libs: %d, max: %d\n",
			(INT32) dyn->needed_cnt, (INT32) ELF_LDR_MAX_DT_NEEDED
		);
		return STATUS_ESO_FAIL_NEEDED_LOAD;
	}

	const INT32 dir_len = PORTABLE_u_strlen(dpath);
	if (dir_len >= BSG_MAX_DIR_PATH_LENGTH) {
		P();
		return STATUS_ESO_FAIL_ARGS_WRONG;
	}

	for (UINT32 i = 0; i < dyn->needed_cnt; ++i) {
		WCHAR fpath[BSG_MAX_FILE_PATH_LENGTH];
		fpath[0] = UNICODE_NULL;

		INT32 prefix_len = dir_len;
		if (prefix_len > 0) {
			PORTABLE_u_strncat(fpath, dpath, prefix_len);
			if (fpath[prefix_len - 1] != L'/') {
				fpath[prefix_len] = L'/';
				fpath[prefix_len + 1] = UNICODE_NULL;
				prefix_len += 1;
			}
		}

		const char *lib_name = &dyn->str_table[dyn->needed_off[i]];
		const INT32 name_len = PORTABLE_strlen(lib_name);
		if ((prefix_len + name_len) >= BSG_MAX_FILE_PATH_LENGTH) {
			P();
			L("[EP3 ESO W]: Library path too long: %s\n", lib_name);
			continue;
		}

		PORTABLE_u_atou(lib_name, fpath + prefix_len);

		ELF_ESO_T *so = NULL;
		const EP3_STATUS_T ret_status = ELF_ESO_Load(&so, fpath);
		if ((ret_status != STATUS_ESO_OK) || IS_NULL(so)) {
			L("[EP3 ESO E]: Cannot load: %s, ret=0x%08X\n", lib_name, (UINT32) ret_status);
			continue;
		}

		dyn->needed_so[dyn->needed_so_cnt++] = so;
	}

	if (dyn->needed_so_cnt != dyn->needed_cnt) {
		P();
		return STATUS_ESO_FAIL_NEEDED_LOAD;
	}

	return STATUS_ESO_OK;
}

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Register(ELF_ESO_T **lib, ELF_DYN_T *dyn) {
	P();

	if (IS_NULL(lib)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	*lib = NULL;

	if (IS_NULL(dyn)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}
	if (IS_NULL(bsg->eso) || IS_NULL(bsg->eso->libs)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}

	for (UINT32 i = 0; i < bsg->eso->cnt; ++i) {
		ELF_ESO_T *existing = &bsg->eso->libs[i];
		if (
			existing->active &&
			existing->kind == ELF_ESO_KIND_ELF &&
			existing->phys_base == dyn->phys_base
		) {
			*lib = existing;
			return STATUS_ESO_OK;
		}
	}

	if (bsg->eso->cnt >= bsg->eso->max) {
		L("[EP3 ESO E]: %s\n", "No free slot!");
		return STATUS_ESO_FAIL_TOO_MANY_LIBS;
	}

	ELF_ESO_T *so = &bsg->eso->libs[bsg->eso->cnt];

	memset(so, 0, sizeof(ELF_ESO_T));
	so->kind = ELF_ESO_KIND_ELF;
	so->phys_base = dyn->phys_base;
	so->virt_base = dyn->virt_base;
	so->load_size = dyn->load_size;
	memcpy(so->dyn_tags, dyn->dyn_tags, sizeof(Elf32_Word) * ELF_LDR_DYN_TAGS_COUNT);
	so->sym_table = dyn->sym_table;
	so->str_table = dyn->str_table;
	so->hash_table =
		IS_NOT_ZERO(dyn->dyn_tags[DT_HASH]) ?
			(Elf32_Word *) (dyn->phys_base + dyn->dyn_tags[DT_HASH] - dyn->virt_base) :
			NULL;
	so->needed_cnt = 0;
	so->refs = 0;
	PORTABLE_strncpy(so->name, "elf:provider", ELF_ESO_MAX_NAME_LEN - 1);
	so->active = TRUE;
	bsg->eso->cnt += 1;

	L("[EP3 ESO I]: %s ELF sym provider: 0x%08X\n", "Registered", (UINT32) so->phys_base);

	*lib = so;

	return STATUS_ESO_OK;
}

EP3_EXTERNAL EP3_STATUS_T ELF_ESO_Unregister(const Elf32_Addr phys_base) {
	P();

	if (IS_NULL_ADDR(phys_base)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}
	if (IS_NULL(bsg->eso) || IS_NULL(bsg->eso->libs)) {
		P();
		return STATUS_ESO_FAIL_BASE_GLOBAL;
	}

	for (UINT32 i = 0; i < bsg->eso->cnt; ++i) {
		ELF_ESO_T *so = &bsg->eso->libs[i];
		if (
			(so->active)                   &&
			(so->kind == ELF_ESO_KIND_ELF) &&
			(so->phys_base == phys_base)
		) {
			for (UINT32 j = 0; j < so->needed_cnt; ++j) {
				ELF_ESO_Free(so->needed[j]);
			}

			for (UINT32 j = i; j < (UINT32) bsg->eso->cnt - 1; ++j) {
				bsg->eso->libs[j] = bsg->eso->libs[j + 1];
			}

			bsg->eso->cnt -= 1;
			memset(&bsg->eso->libs[bsg->eso->cnt], 0, sizeof(ELF_ESO_T));

			L("[EP3 ESO I]: %s ELF sym provider: 0x%08X\n", "Unregistered", (UINT32) phys_base);
			return STATUS_ESO_OK;
		}
	}

	return STATUS_ESO_FAIL_NOT_FOUND;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ESO_dlopen(ELF_ESO_T **lib, const WCHAR *fpath) {
	P();
	return ELF_ESO_Load(lib, fpath);
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ESO_dlsym(ADDR *addr, const ELF_ESO_T *lib, const char *name) {
	P();

	if (IS_NULL(addr)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}
	*addr = NULL_ADDR;

	if (IS_NULL(lib)) {
		P();
		return STATUS_ESO_FAIL_ARGS_NULL;
	}

	BOOL found;
	const ADDR sym_addr = ELF_ESO_Sym_Find(&found, lib, name);
	if (!found) {
		P();
		return STATUS_ESO_FAIL_NOT_FOUND;
	}

	*addr = sym_addr;
	return STATUS_ESO_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_ESO_dlclose(ELF_ESO_T *lib) {
	P();
	return ELF_ESO_Free(lib);
}
