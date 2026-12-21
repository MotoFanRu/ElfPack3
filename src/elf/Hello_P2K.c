#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_Application.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>

typedef enum {
	APP_STATE_ANY,
	APP_STATE_VIEW,
	APP_STATE_MAX
} APP_STATES_T;

typedef struct {
	APP_INSTANCE_DATA_T apd;
} APP_DATA_T;

EP3_INTERNAL SYN_RETURN_STATUS_T AppStart(
	AFW_EVENT_GROUP_T *p_evg,
	AFW_APP_REGISTRY_ID_T reg_id,
	const AFW_EV_DATA_APP_REG_T *reg_hdl
);
EP3_INTERNAL SYN_RETURN_STATUS_T AppExit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
);
EP3_INTERNAL SYN_RETURN_STATUS_T AppView(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
);

static const APP_EV_HANDLER_ENTRY_T app_state_any_ev_table[] = {
	{ .ev_code = AFW_EV_SHUT_DOWN_ALL, .p_ev_func = &AppExit                 },
	{ .ev_code = APP_END_EV_TABLE,     .p_ev_func = APP_INVALID_FUNCTION_PTR }
};

static const APP_EV_HANDLER_ENTRY_T app_state_view_ev_table[] = {
	{ .ev_code = AFW_EV_GRANT_TOKEN, .p_ev_func = &APP_HandleUITokenGranted   },
	{ .ev_code = AFW_EV_GAIN_FOCUS,  .p_ev_func = &AppView                    },
	{ .ev_code = UIS_EV_DIALOG_DONE, .p_ev_func = &APP_HandleConsumeEvAndExit },
	{ .ev_code = UIS_EV_DONE,        .p_ev_func = &APP_HandleConsumeEvAndExit },
	{ .ev_code = APP_END_EV_TABLE,   .p_ev_func = APP_INVALID_FUNCTION_PTR    }
};

static const APP_STATE_TRANSIT_T app_state_trans_table[] = {
	{
		.state          = APP_STATE_ANY,
		.entry_function = APP_INVALID_FUNCTION_PTR,
		.exit_function  = APP_INVALID_FUNCTION_PTR,
		.ev_handler     = app_state_any_ev_table
	}, {
		.state          = APP_STATE_VIEW,
		.entry_function = APP_INVALID_FUNCTION_PTR,
		.exit_function  = APP_INVALID_FUNCTION_PTR,
		.ev_handler     = app_state_view_ev_table
	}
};

static const char app_name_string[APP_NAME_SIZE + 1] = "Hello_P2K";

static EXEC_ARGS_T *g_args = NULL;

EP3_STATUS_T EP3_Main(EXEC_ARGS_T *args) {
	P();

	if (
		APP_Register(
			&args->largs.ev_base,
			1,
			app_state_trans_table,
			APP_STATE_MAX,
			&AppStart
		) != SYN_SUCCESS
	) {
		P();
		return STATUS_EP3_FAIL;
	}

	L("[P2K I]: Register: %s\n", app_name_string);
	D("[P2K D]:  ev=0x%08X\n", args->largs.ev_base);
	D("[P2K D]:  start_fn=" PRI_ADDR "\n", (ADDR) &AppStart);

	g_args = args;

	return STATUS_EP3_OK;
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppStart(
	AFW_EVENT_GROUP_T *p_evg,
	const AFW_APP_REGISTRY_ID_T reg_id,
	const AFW_EV_DATA_APP_REG_T *reg_hdl
) {
	P();

	UNUSED(reg_hdl);

	if (AFW_InquireRoutingStackByRegId(reg_id) == SYN_SUCCESS) {
		L("[P2K E]: Already running: %s\n", app_name_string);
		D("[P2K D]:  reg_id=0x%08X\n", (UINT32) reg_id);
		return SYN_FAIL;
	}

	const AFW_EVENT_T *event = AFW_GetEv(p_evg);
	if (event->ev_code != g_args->largs.ev_base) {
		P();
		return SYN_FAIL;
	}
	if (IS_ZERO(event->ev_bsize)) {
		P();
		return SYN_FAIL;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Инициализируем и создаём структуру приложения с данными.
	 */
	APP_DATA_T *appd = (APP_DATA_T *) APP_InitAppData(
		APP_HandleEvent,
		sizeof(APP_DATA_T),
		reg_id,
		APP_NO_HISTORY, APP_ONE_LEVEL_HISTORY, USERINTER_TOKEN_PRIORITY,
		AFW_APP_CENTRICITY_SECONDARY, AFW_FOCUS, AFW_POSITION_TOP
	);
	if (appd == SYN_NULL) {
		P();
		return SYN_FAIL;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Запускаем наше приложение для вывода строки, которую мы сохранили.
	 */
	SYN_RETURN_STATUS_T app_start_status = SYN_SUCCESS;
	app_start_status |= APP_Start(
		p_evg,
		&(appd->apd),
		APP_STATE_VIEW,
		app_state_trans_table,
		AppExit,
		app_name_string,
		SYN_NULL
	);
	if (app_start_status != SYN_SUCCESS) {
		P();

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Если приложение запустить не удалось, очищаем поля и т. д.
		 */
		app_start_status = APP_HandleFailedAppStart(p_evg, &(appd->apd), SYN_NULL);

		/* Clean or free additional fields of `APP_INSTANCE_T` struct here. */
	}

	L("[P2K I]: Start: %s\n", app_name_string);
	D("[P2K D]:  reg_id=0x%08X\n", reg_id);

	return app_start_status;
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppExit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	APP_DATA_T *appd = (APP_DATA_T *) p_apd;

	SYN_RETURN_STATUS_T exit_status = SYN_SUCCESS;
	exit_status |= APP_UtilUISDialogDelete(&(appd->apd.dialog_hdl));
	exit_status |= APP_Exit(p_evg, p_apd, SYN_NULL);

	// TODO: Unload ELF there.

	L("[P2K I]: Exit: %s\n", app_name_string);

	return exit_status;
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppView(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	UNUSED(p_evg);

	APP_DATA_T *appd = (APP_DATA_T *) p_apd;
	SYN_RETURN_STATUS_T view_status = SYN_SUCCESS;

	if (appd->apd.dialog_hdl == UIS_NULL_HANDLE) {
		P();
		UIS_APP_ENV_T app_env;
		UIS_CONTENT_T content = { 0 };

		app_env.routeId = appd->apd.port_id;

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Создаём контент-форму UIS и отображаем её на экране мобильного телефона.
		 */
		view_status |= UIS_MakeContentFromString("q0Nq1", &content, L"Hello", L"Hello, P2K!");
		appd->apd.dialog_hdl = UIS_CreateViewer(&app_env, &content, SYN_NULL);

		view_status |= (appd->apd.dialog_hdl == UIS_NULL_HANDLE);

		L("[P2K I]: View: %s\n", app_name_string);
	}

	return view_status;
}
