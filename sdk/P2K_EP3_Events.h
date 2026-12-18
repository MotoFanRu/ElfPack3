#ifndef P2K_EP3_EVENTS_H
#define P2K_EP3_EVENTS_H

#include "P2K_SDK_Base.h"
#include "P2K_AFW_Event.h"
#include "P2K_Synergy.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*
 * EXL, 15-Nov-2026:
 *
 * 64 кода ивента на каждое приложение наверняка будет достаточно.
 */
#define EP3_EV_BASE                                        ((AFW_EVENT_CODE_T) (0xA0000000UL))
#define EP3_EV_BASE_STEP                                   ((AFW_EVENT_CODE_T) (0x00000040UL))
#define EP3_EV_RESERVED                                    ((AFW_EVENT_CODE_T) (-2))

struct tagEVT_BSG_T {
	AFW_EVENT_CODE_T ebs;
};

EP3_EXTERNAL AFW_EVENT_CODE_T EVT_Request_Base(void);

EP3_EXTERNAL EP3_STATUS_T EVT_Base_Init(EVT_BSG_T **evb);

EP3_PUBLIC_API AFW_EVENT_CODE_T EP3_API_EVT_HDL_TBL_Init(
	APP_EV_HANDLER_ENTRY_T *ev_handler_table,
	AFW_EVENT_CODE_T ev_base
);

EP3_PUBLIC_API AFW_EVENT_CODE_T EP3_API_EVT_HDL_TBL_Find(
	const APP_EV_HANDLER_ENTRY_T *ev_handler_table,
	APP_HANDLER_FUNC_T *p_ev_func
);

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_GLB_Send(
	AFW_EVENT_CODE_T ev_code
);

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_GLB_Send_Data(
	AFW_EVENT_CODE_T ev_code,
	AFW_EV_BUF_FLAG_T ev_bflag,
	AFW_EV_BUF_SIZE_T ev_bsize,
	AFW_EV_BUF_T *ev_auxd
);

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_APP_Send(
	AFW_EVENT_CODE_T ev_code,
	AFW_EV_ROUTE_ID_T ev_rtid
);

EP3_PUBLIC_API SYN_RETURN_STATUS_T EP3_API_EVT_APP_Send_Data(
	AFW_EVENT_CODE_T ev_code,
	AFW_EV_ROUTE_ID_T ev_rtid,
	AFW_EV_BUF_FLAG_T ev_bflag,
	AFW_EV_BUF_SIZE_T ev_bsize,
	AFW_EV_BUF_T *ev_auxd
);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL AFW_EVENT_CODE_T EVT_Request_Base_Update(AFW_EVENT_CODE_T *ev_base);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_EVENTS_H */
