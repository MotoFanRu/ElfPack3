#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>

EP3_EXTERNAL UINT32 from_lib_1(UINT32 a, UINT32 b);

EP3_EXTERNAL UINT32 from_lib_3(const UINT32 a, const UINT32 b, const UINT32 c) {
	P();

	const UINT32 result = c - from_lib_1(a, b);

	L("[LIB 3 I]: %u - from_lib_1(%u, %u) = %u\n", c, a, b, result);

	return result;
}

EP3_EXTERNAL UINT32 from_lib_3_ver() {
	return 3;
}
