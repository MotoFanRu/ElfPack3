#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>

EP3_EXTERNAL UINT32 GLOBAL_VARIABLE;

EP3_INTERNAL UINT32 lib_global_variable = 0;

EP3_INTERNAL void __attribute__((constructor)) lib_2_init(void) {
	P();

	lib_global_variable = GET_DATA_ADDR(GLOBAL_VARIABLE);

	L("[LIB 2 I]: Constructor: 0x%08X\n", lib_global_variable);
	D("[LIB 2 D]: GET_DATA=0x%08X, GET_DATA_ADDR=0x%08X\n", GET_DATA(GLOBAL_VARIABLE), GET_DATA_ADDR(GLOBAL_VARIABLE));
}

EP3_INTERNAL void __attribute__((destructor)) lib_2_fini(void) {
	P();

	lib_global_variable = GET_DATA(GLOBAL_VARIABLE);

	L("[LIB 2 I]: Destructor: 0x%08X\n", lib_global_variable);
}

EP3_EXTERNAL UINT32 from_lib_2(void) {
	P();

	L("[LIB 2 I]: GLOBAL_VARIABLE: 0x%08X\n",  GET_DATA_ADDR(GLOBAL_VARIABLE));

	return GET_DATA_ADDR(GLOBAL_VARIABLE);
}

EP3_EXTERNAL UINT32 from_lib_2_ver(void) {
	return lib_global_variable;
}
