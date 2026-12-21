#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>

EP3_STATUS_T EP3_Main(EXEC_ARGS_T *args) {
	P();

	UNUSED(args);

	// TODO: Test some EP3 TASK functionality there.

	return STATUS_EP3_OK_FREE_MEMORY;
}
