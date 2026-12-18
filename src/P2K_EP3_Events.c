#include <P2K_SDK_Base.h>
#include <P2K_Application.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_DEF_Library.h>
#include <P2K_EP3_Events.h>

EP3_INTERNAL AFW_EVENT_CODE_T EVT_Request_Base_Update(AFW_EVENT_CODE_T *ev_base) {
	const AFW_EVENT_CODE_T base = *ev_base;
	*ev_base += EP3_EV_BASE_STEP;
	return base;
}

EP3_EXTERNAL EP3_STATUS_T EVT_Base_Init(EVT_BSG_T **evb) {
	P();

	if (IS_NULL(evb)) {
		P();
		return STATUS_EVT_FAIL_ARGS_NULL;
	}

	*evb = NULL;

	EVT_BSG_T *evt_bsg = (EVT_BSG_T *) MEM_Alloc(sizeof(EVT_BSG_T));
	if (IS_NULL(evt_bsg)) {
		P();
		return STATUS_EVT_FAIL_CANT_ALLOCATE;
	}

	memset(evt_bsg, 0, sizeof(EVT_BSG_T));

	evt_bsg->ebs = EP3_EV_BASE;

	*evb = evt_bsg;

	return STATUS_EVT_OK;
}

EP3_EXTERNAL AFW_EVENT_CODE_T EVT_Request_Base(void) {
	P();

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg) || IS_NULL(bsg->evb)) {
		P();
		return AFW_EV_NULL;
	}

	return EVT_Request_Base_Update(&bsg->evb->ebs);
}

EP3_PUBLIC_API AFW_EVENT_CODE_T EP3_API_EVT_HDL_TBL_Init(
	APP_EV_HANDLER_ENTRY_T *ev_handler_table,
	const AFW_EVENT_CODE_T ev_base
) {
	P();

	if (IS_NULL(ev_handler_table)) {
		P();
		return AFW_EV_NULL;
	}
	if (ev_base <= EP3_EV_BASE || ((ev_base % EP3_EV_BASE_STEP) == 0)) {
		P();
		return AFW_EV_NULL;
	}

	AFW_EVENT_CODE_T base = ev_base;

	for (SIZE_T i = 0; ev_handler_table[i].ev_code != (AFW_EVENT_CODE_T) APP_END_EV_TABLE; ++i) {
		if (ev_handler_table[i].ev_code == EP3_EV_RESERVED) {
			ev_handler_table[i].ev_code = base++;
			D("[EP3 EVT D]: Reserve, ev_code=0x%08X\n", ev_handler_table[i].ev_code);
		} else if (DEF_LIB_HASH_PROBABLY_CONSTANT(ev_handler_table[i].ev_code)) {
			BOOL found = FALSE;
			const ADDR value = DEF_LIB_Get_Value(&found, ev_handler_table[i].ev_code);
			if (found) {
				D("[EP3 EVT D]: Constant, ev_code=0x%08X\n", ev_handler_table[i].ev_code);
				ev_handler_table[i].ev_code = (AFW_EVENT_CODE_T) ((ADDR) value);
			} else {
				D("[EP3 EVT D]: Not constant, ev_code=0x%08X\n", ev_handler_table[i].ev_code);
			}
		} else {
			D("[EP3 EVT D]: Skipped, ev_code=0x%08X\n", ev_handler_table[i].ev_code);
		}
	}

	return base;
}

EP3_PUBLIC_API AFW_EVENT_CODE_T EP3_API_EVT_HDL_TBL_Find(
	const APP_EV_HANDLER_ENTRY_T *ev_handler_table,
	APP_HANDLER_FUNC_T *p_ev_func
) {
	P();

	if (IS_NULL(ev_handler_table)) {
		P();
		return AFW_EV_NULL;
	}
	if (IS_NULL(p_ev_func)) {
		P();
		return AFW_EV_NULL;
	}

	for (SIZE_T i = 0; ev_handler_table[i].ev_code != (AFW_EVENT_CODE_T) APP_END_EV_TABLE; ++i) {
		if (ev_handler_table[i].p_ev_func == p_ev_func) {
			D(
				"[EP3 EVT D]: Found, ev_code=0x%08X, p_ev_func=" PRI_ADDR "\n",
				ev_handler_table[i].ev_code, (ADDR) p_ev_func
			);
			return ev_handler_table[i].ev_code;
		}
	}

	D("[EP3 EVT D]: Not found, p_ev_func=" PRI_ADDR "\n", (ADDR) p_ev_func);

	return AFW_EV_NULL;
}

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_GLB_Send(
	const AFW_EVENT_CODE_T ev_code
) {
	P();

	const SYN_RETURN_STATUS_T ret_status = AFW_CreateInternalQueuedEvAux(
		ev_code,
		AFW_BUF_FLAG_READ_ONLY,
		0,
		NULL
	);

	L("[EP3 EVT I]: %s\n", "Global event with no data!");
	D("[EP3 EVT D]:  ev_code=0x%08X\n", ev_code);
	D("[EP3 EVT D]:  ret=0x%08X\n", (UINT32) ret_status);

	return ret_status;
}

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_GLB_Send_Data(
	const AFW_EVENT_CODE_T ev_code,
	const AFW_EV_BUF_FLAG_T ev_bflag,
	const AFW_EV_BUF_SIZE_T ev_bsize,
	AFW_EV_BUF_T *ev_auxd
) {
	P();

	const SYN_RETURN_STATUS_T ret_status = AFW_CreateInternalQueuedEvAux(
		ev_code,
		ev_bflag,
		ev_bsize,
		ev_auxd
	);

	L("[EP3 EVT I]: %s\n", "Global event with data!");
	D("[EP3 EVT D]:   ev_code=0x%08X\n", ev_code);
	D("[EP3 EVT D]:   ev_bflag=%u\n", ev_bflag);
	D("[EP3 EVT D]:   ev_bsize=%u\n", ev_bsize);
	D("[EP3 EVT D]:   ev_data=" PRI_ADDR "\n", (ADDR) ev_auxd);
	D("[EP3 EVT D]:  ret=0x%08X\n", (UINT32) ret_status);

	return ret_status;
}

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_APP_Send(
	const AFW_EVENT_CODE_T ev_code,
	const AFW_EV_ROUTE_ID_T ev_rtid
) {
	P();

	// TODO: Check `(AFW_AUF_SEQ_NUM_T) AFW_SEQN_GENERIC` instead of 0!

	const SYN_RETURN_STATUS_T ret_status = AFW_CreateInternalQueuedEvPriv(
		ev_code,
		(AFW_AUF_SEQ_NUM_T) AFW_SEQN_GENERIC,
		ev_rtid,
		(AFW_EVENT_CATG_T) AFW_FRAMEWORK_EV_CATG,
		(AFW_DATA_LOG_APP_ID_T) AFW_LOG_ID_GENERIC,
		(AFW_EVENT_DATA_T *) NULL,
		(AFW_EV_BUF_FLAG_T) AFW_BUF_FLAG_READ_ONLY,
		(AFW_EV_BUF_SIZE_T) 0,
		(AFW_EV_BUF_T *) NULL,
		(AFW_SVC_EV_TYPE_T) AFW_NON_SVC_REQ
	);

	L("[EP3 EVT I]: %s\n", "Application event with no data!");
	D("[EP3 EVT D]:  ev_code=0x%08X\n", ev_code);
	D("[EP3 EVT D]:  ev_rtid=0x%08X\n", ev_rtid);
	D("[EP3 EVT D]:  ret=0x%08X\n", (UINT32) ret_status);

	return ret_status;
}

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_APP_Send_Data(
	const AFW_EVENT_CODE_T ev_code,
	const AFW_EV_ROUTE_ID_T ev_rtid,
	const AFW_EV_BUF_FLAG_T ev_bflag,
	const AFW_EV_BUF_SIZE_T ev_bsize,
	AFW_EV_BUF_T *ev_auxd
) {
	P();

	// TODO: Check `(AFW_AUF_SEQ_NUM_T) AFW_SEQN_GENERIC` instead of 0!

	const SYN_RETURN_STATUS_T ret_status = AFW_CreateInternalQueuedEvPriv(
		ev_code,
		(AFW_AUF_SEQ_NUM_T) AFW_SEQN_GENERIC,
		ev_rtid,
		(AFW_EVENT_CATG_T) AFW_FRAMEWORK_EV_CATG,
		(AFW_DATA_LOG_APP_ID_T) AFW_LOG_ID_GENERIC,
		(AFW_EVENT_DATA_T *) NULL,
		ev_bflag,
		ev_bsize,
		ev_auxd,
		(AFW_SVC_EV_TYPE_T) AFW_NON_SVC_REQ
	);

	L("[EP3 EVT I]: %s\n", "Application event with data!");
	D("[EP3 EVT D]:  ev_code=0x%08X\n", ev_code);
	D("[EP3 EVT D]:  ev_rtid=0x%08X\n", ev_rtid);
	D("[EP3 EVT D]:  ev_bflag=%u\n", ev_bflag);
	D("[EP3 EVT D]:  ev_bsize=%u\n", ev_bsize);
	D("[EP3 EVT D]:  ev_auxd=" PRI_ADDR "\n", (ADDR) ev_auxd);
	D("[EP3 EVT D]:  ret=0x%08X\n", (UINT32) ret_status);

	return ret_status;
}
