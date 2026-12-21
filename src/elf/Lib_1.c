#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>

EP3_EXTERNAL UINT32 from_elf(const char *name);

EP3_EXTERNAL UINT32 from_lib_1(const UINT32 a, const UINT32 b) {
	P();

	const UINT32 result = a + b;

	D("[LIB 1 D]: %u + %u = %u\n", a, b, result);

	const UINT32 ret = from_elf("Hello, Moto!");

	D("[LIB 1 D]: ret=0x%08X\n", ret);

	return ret;
}

EP3_EXTERNAL EP3_STATUS_T from_lib_1_ver(UINT32 *version) {
	*version = 1;
	return STATUS_EP3_OK;
}
