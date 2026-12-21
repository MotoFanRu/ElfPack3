#include <P2K_SDK_Base.h>
#include <P2K_Hash_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>

EP3_EXTERNAL UINT32 from_lib_1(UINT32 a, UINT32 b);
EP3_EXTERNAL EP3_STATUS_T from_lib_1_ver(UINT32 *version);

EP3_STATUS_T EP3_Main(EXEC_ARGS_T *args) {
	P();

	UNUSED(args);

	UINT32 lib_1_ver;
	EP3_STATUS_T status = from_lib_1_ver(&lib_1_ver);

	L("[P2K 2 I]: from_lib_1=%u\n", from_lib_1(42, 48));
	L("[P2K 2 I]: from_lib_1_ver=%u, status=0x%08X\n", lib_1_ver, (UINT32) status);

	return STATUS_EP3_OK_FREE_MEMORY;
}

EP3_EXTERNAL UINT32 from_elf(const char *name) {
	return FNV1A32(name);
}
