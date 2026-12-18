#include <P2K_SDK_Base.h>
#include <P2K_AFW_Event.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_PFW_Version.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_Env_Vars.h>
#include <P2K_EP3_Events.h>
#include <P2K_EP3_DEF_Library.h>
#include <P2K_EP3_Exec_Manager.h>
#include <P2K_EP3_ELF_Entry.h>

// TODO: Delete this thing.
static EP3_STATUS_T EP3_ELF_Load(const WCHAR *path, const AFW_EVENT_CODE_T ev_base, const WCHAR *args) {
	L("[EP3 ELF I]: %s\n", "=> ELF:");
	LU("[EP3 ELF I]:  path=%s\n", path);
	L("[EP3 ELF I]:  ev_base=0x%08X\n", ev_base);
	LU("[EP3 ELF I]:  args=%s\n", args);
	return STATUS_ELF_OK;
}

EP3_INTERNAL EP3_STATUS_T ENT_Process_Auto_Run(const CFG_GEN_T *cfg) {
	P();

	if (IS_NULL(cfg)) {
		P();
		return STATUS_ENT_FAIL_ARGS_NULL;
	}

	for (UINT32 i = 0; i < cfg->autorun_cnt; ++i) {
		const EP3_STATUS_T ret_status =
			EP3_ELF_Load(cfg->autorun[i].path, cfg->autorun[i].event, cfg->autorun[i].args);
		if (ret_status != STATUS_ELF_OK) {
			MEM_Free((void *) cfg->autorun);
			return ret_status;
		}
	}

	MEM_Free((void *) cfg->autorun);
	return STATUS_ENT_OK;
}

__attribute__((used, section(".text.ep3.elf_entry_point")))
EP3_ENTRY_POINT EP3_STATUS_T EP3_ELF_Entry_MainRegister(EXEC_ARGS_T *args) {
	P();
	L("[EP3 ENT I]: %s\n", "Hello Moto");
	L("[EP3 ENT I]: %s %s\n", "Phone:", EP3_API_Get_Phone());
	L("[EP3 ENT I]: %s %s\n", "Firmware:", EP3_API_Get_Firmware());
	L("[EP3 ENT I]: %s %s\n", "Version:", EP3_API_Get_Version());
	D("[EP3 ENT D]: %s\n", "Debug!");

	UNUSED(args);

	BASE_GLOBAL_T *bsg = NULL;
	EP3_STATUS_T ret_status = BSG_Base_Global_Init(&bsg);
	if (ret_status != STATUS_BSG_OK) {
		V("[EP3 ENT V]:", "Cannot init %s, error=0x%08X\n", "BSG", (UINT32) ret_status);
		return ret_status;
	}

	CFG_GEN_T *cfg = NULL;
	ret_status = CFG_General_Init(&cfg, EP3_ELF_LDR_CFG_NAME);
	if (ret_status != STATUS_CFG_OK) {
		V("[EP3 ENT V]:", "Cannot init %s, error=0x%08X\n", EP3_ELF_LDR_CFG_NAME, (UINT32) ret_status);
		return ret_status;
	}
	bsg->cfg = cfg;

	ENV_VAR_T *env = NULL;
	ret_status = ENV_Vars_Init(&env, cfg->max_env);
	if (ret_status != STATUS_ENV_OK) {
		V("[EP3 ENT V]:", "Cannot init %s, error=0x%08X\n", "ENV", (UINT32) ret_status);
		return ret_status;
	}
	bsg->env = env;

	EVT_BSG_T *evb = NULL;
	ret_status = EVT_Base_Init(&evb);
	if (ret_status != STATUS_EVT_OK) {
		V("[EP3 ENT V]:", "Cannot init %s, error=0x%08X\n", "EVT", (UINT32) ret_status);
		return ret_status;
	}
	bsg->evb = evb;

	DEF_LIB_T *def = NULL;
	ret_status = DEF_LIB_Init(&def, cfg->max_def, EP3_ELF_DEF_NAME);
	if (ret_status != STATUS_DEF_OK) {
		V("[EP3 ENT V]:", "Cannot init %s, error=0x%08X\n", "DEF", (UINT32) ret_status);
		return ret_status;
	}
	bsg->def = def;
	// TODO: Insert API functions to DEF library. Maybe using P2K_EP3_API_Func.c?

	ECM_LST_T *ecm = NULL;
	ret_status = ECM_Exec_Init(&ecm, cfg->max_exe);
	if (ret_status != STATUS_ECM_OK) {
		V("[EP3 ENT V]:", "Cannot init %s, error=0x%08X\n", "ECM", (UINT32) ret_status);
		return ret_status;
	}
	bsg->ecm = ecm;

	// TODO: Memory allocation status using structs.

	ret_status = ENT_Process_Auto_Run(cfg);
	if (ret_status != STATUS_ENT_OK) {
		V("[EP3 ENT V]:", "Cannot process autorun, error=0x%08X\n", (UINT32) ret_status);
		return ret_status;
	}

	// TODO: Some SO Loader Init is needed there?

	return STATUS_ENT_OK;
}
