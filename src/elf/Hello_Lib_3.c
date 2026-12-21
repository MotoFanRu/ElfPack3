#include <P2K_SDK_Base.h>
#include <P2K_Hash_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_ELF_SO_Loader.h>

EP3_STATUS_T EP3_Main(EXEC_ARGS_T *args) {
	P();

	WCHAR lib_path[BSG_MAX_FILE_PATH_LENGTH];

	/* lib1.so */
	lib_path[0] = UNICODE_NULL;
	PORTABLE_u_strncat(lib_path, args->largs.dpath, BSG_MAX_DIR_PATH_LENGTH);
	PORTABLE_u_strncat(lib_path, L"lib1.so", BSG_MAX_FILE_NAME_LENGTH);

	ELF_ESO_T *so_lib_1 = NULL;
	EP3_STATUS_T status = EP3_API_ESO_dlopen(&so_lib_1, lib_path);
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	ADDR func_addr = NULL_ADDR;
	status = EP3_API_ESO_dlsym(&func_addr, so_lib_1, "from_lib_1");
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	typedef UINT32 (* FUNC_FROM_LIB_1_T)(UINT32 a, UINT32 b);
	const FUNC_FROM_LIB_1_T from_lib_1 = (FUNC_FROM_LIB_1_T) func_addr;
	L("[P2K 3 I]: from_lib_1=%u\n", from_lib_1(142, 148));

	func_addr = NULL_ADDR;
	status = EP3_API_ESO_dlsym(&func_addr, so_lib_1, "from_lib_1_ver");
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	typedef EP3_STATUS_T (* FUNC_FROM_LIB_1_VER_T)(UINT32 *version);
	const FUNC_FROM_LIB_1_VER_T from_lib_1_ver = (FUNC_FROM_LIB_1_VER_T) func_addr;
	UINT32 lib_1_ver;
	status = from_lib_1_ver(&lib_1_ver);
	L("[P2K 3 I]: from_lib_1_ver=%u, status=0x%08X\n", lib_1_ver, (UINT32) status);

	/* lib3.so */
	lib_path[0] = UNICODE_NULL;
	PORTABLE_u_strncat(lib_path, args->largs.dpath, BSG_MAX_DIR_PATH_LENGTH);
	PORTABLE_u_strncat(lib_path, L"lib3.so", BSG_MAX_FILE_NAME_LENGTH);

	ELF_ESO_T *so_lib_3 = NULL;
	status = EP3_API_ESO_dlopen(&so_lib_3, lib_path);
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	func_addr = NULL_ADDR;
	status = EP3_API_ESO_dlsym(&func_addr, so_lib_3, "from_lib_3");
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	typedef UINT32 (* FUNC_FROM_LIB_3_T)(UINT32 a, UINT32 b, UINT32 c);
	const FUNC_FROM_LIB_3_T from_lib_3 = (FUNC_FROM_LIB_3_T) func_addr;
	L("[P2K 3 I]: from_lib_3=0x%08X\n", from_lib_3(34, 54, 512));

	func_addr = NULL_ADDR;
	status = EP3_API_ESO_dlsym(&func_addr, so_lib_3, "from_lib_3_ver");
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	typedef UINT32 (* FUNC_FROM_LIB_3_VER_T)(void);
	const FUNC_FROM_LIB_3_VER_T from_lib_3_ver = (FUNC_FROM_LIB_3_VER_T) func_addr;
	L("[P2K 3 I]: from_lib_3_ver=%u\n", from_lib_3_ver());

	/* free libs */

	status = EP3_API_ESO_dlclose(so_lib_3);
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	status = EP3_API_ESO_dlclose(so_lib_1);
	if (status != STATUS_ESO_OK) {
		P();
		return status;
	}

	return STATUS_EP3_OK_FREE_MEMORY;
}

EP3_EXTERNAL UINT32 from_elf(const char *name) {
	return FNV1A32(name);
}
