#include <P2K_SDK_Base.h>
#include <P2K_C_Lib.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_Application.h>
#include <P2K_UIS.h>

#include <P2K_Logger.h>

#include <P2K_EP3_APP_Viewer.h>

typedef enum {
	APP_STATE_ANY = 0x00,
	APP_STATE_VIEW,
	APP_STATE_MAX
} APP_STATES_T;

typedef struct {
	APP_INSTANCE_DATA_T apd;
	WCHAR viewer_title[VIEWER_TITLE_MAX_LENGTH];
	WCHAR viewer_msg[VIEWER_MESSAGE_MAX_LENGTH];
} APP_DATA_T;

#if !defined(FTR_HOST_BUILD)

EP3_INTERNAL SYN_RETURN_STATUS_T AppStart(
	AFW_EVENT_GROUP_T *p_evg,
	const AFW_APP_REGISTRY_ID_T reg_id,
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

#endif /* !FTR_HOST_BUILD */

static const APP_EV_HANDLER_ENTRY_T app_state_any_ev_table[] = {
	{ .ev_code = AFW_EV_SHUT_DOWN_ALL, .p_ev_func = AppExit                  },
	{ .ev_code = APP_END_EV_TABLE,     .p_ev_func = APP_INVALID_FUNCTION_PTR }
};

static const APP_EV_HANDLER_ENTRY_T app_state_view_ev_table[] = {
	{ .ev_code = AFW_EV_GRANT_TOKEN, .p_ev_func = APP_HandleUITokenGranted   },
	{ .ev_code = AFW_EV_GAIN_FOCUS,  .p_ev_func = AppView                    },
	{ .ev_code = UIS_EV_DIALOG_DONE, .p_ev_func = APP_HandleConsumeEvAndExit },
	{ .ev_code = UIS_EV_DONE,        .p_ev_func = APP_HandleConsumeEvAndExit },
	{ .ev_code = APP_END_EV_TABLE,   .p_ev_func = APP_INVALID_FUNCTION_PTR   }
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

static const AFW_EVENT_CODE_T app_event_reg_table[] = {
	APP_VIEWER_STARTUP_EVENT
};

static const char app_name_string[APP_NAME_SIZE + 1] = "EP3_Viewer";

EP3_EXTERNAL void APP_Viewer_MainRegister(void) {
	P();

	const SYN_RETURN_STATUS_T reg_status = APP_Register(
		&app_event_reg_table[0],
		ARRAY_SIZE(app_event_reg_table),
		app_state_trans_table,
		APP_STATE_MAX,
		AppStart
	);
	if (reg_status != SYN_SUCCESS) {
		D("[E3 AV E]: Cannot register: %s\n", app_name_string);
		D("[E3 AV E]: %s\n", "APP_Register()");
		D("[E3 AV E]:  AppStart=" PRI_ADDR "\n", (ADDR) AppStart);
		D("[E3 AV E]:  ret=%d\n", reg_status);
		return;
	}
	D("[E3 AV D]: Registered: %s\n", app_name_string);
	D("[E3 AV D]: %s\n", "APP_Register()");
	D("[E3 AV D]:  AppStart=" PRI_ADDR "\n", (ADDR) AppStart);
	D("[E3 AV D]:  ret=%d\n", reg_status);
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppStart(
	AFW_EVENT_GROUP_T *p_evg,
	const AFW_APP_REGISTRY_ID_T reg_id,
	const AFW_EV_DATA_APP_REG_T *reg_hdl
) {
	P();
	UNUSED(reg_hdl);
	D("[E3 AV D]: %s\n", "AppStart()");
	D("[E3 AV D]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	D("[E3 AV D]:  reg_id=0x%04X\n", reg_id);
	D("[E3 AV D]:  reg_hdl=0x%08X\n", reg_hdl);

	if (AFW_InquireRoutingStackByRegId(reg_id) == SYN_SUCCESS) {
		D("[E3 AV E]: App is already running: %s\n", app_name_string);
		D("[E3 AV E]: %s\n", "AFW_InquireRoutingStackByRegId()");
		D("[E3 AV E]:  reg_id=0x%04X\n", reg_id);
		D("[E3 AV E]:  ret=0x%08X\n", SYN_SUCCESS);
		return SYN_FAIL;
	}

	const AFW_EVENT_T *event = AFW_GetEv(p_evg);
	if (event->ev_code != APP_VIEWER_STARTUP_EVENT) {
		D("[E3 AV E]: %s\n", "Unknown event!");
		D("[E3 AV E]: %s\n", "AFW_GetEv()");
		D("[E3 AV E]:  ev_code=0x%08X\n", event->ev_code);
		return SYN_FAIL;
	}
	if (event->ev_bsize == 0) {
		D("[E3 AV E]: %s\n", "Event have no data!");
		D("[E3 AV E]: %s\n", "AFW_GetEv()");
		D("[E3 AV E]:  ev_bsize=0x%08X\n", event->ev_bsize);
		return SYN_FAIL;
	}
	D("[E3 AV D]: %s\n", "Received event with data!");
	D("[E3 AV D]: %s\n", "AFW_GetEv()");
	D("[E3 AV D]:  ev_bsize=0x%08X\n", event->ev_bsize);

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
		D("[E3 AV E]: %s\n", "Cannot init app struct and data!");
		D("[E3 AV E]: %s\n", "APP_InitAppData()");
		D("[E3 AV E]:  ret=%s\n", "SYN_NULL");
		return SYN_FAIL;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Инициализируем поля структуры приложения данными, которые по итогу
	 * прилетели в отправленном ивенте.
	 *
	 * Разделителем заголовка и текста является обычный символ 'ASCII_NULL'.
	 */
	PORTABLE_u_atou((const char *) (event->ev_auxd), appd->viewer_title);
	PORTABLE_u_atou((const char *) ((event->ev_auxd) + VIEWER_TITLE_MAX_LENGTH), appd->viewer_msg);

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
		D("[E3 AV E]: %s\n", "Cannot start app");
		D("[E3 AV E]: %s\n", "APP_Start()");
		D("[E3 AV E]:  ret=%d\n", app_start_status);

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Если приложение запустить не удалось, очищаем поля и т. д.
		 */
		app_start_status = APP_HandleFailedAppStart(p_evg, &(appd->apd), SYN_NULL);

		/* Clean or free additional fields of `APP_INSTANCE_T` struct here. */
		appd->viewer_title[0] = UNICODE_NULL;
		appd->viewer_msg[0] = UNICODE_NULL;
	}

	return app_start_status;
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppExit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	D("[E3 AV D]: %s\n", "AppExit()");
	D("[E3 AV D]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	D("[E3 AV D]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);

	APP_DATA_T *appd = (APP_DATA_T *) p_apd;

	SYN_RETURN_STATUS_T exit_status = SYN_SUCCESS;
	exit_status |= APP_UtilUISDialogDelete(&(appd->apd.dialog_hdl));
	exit_status |= APP_Exit(p_evg, p_apd, SYN_NULL);

	D("[E3 AV E]:  ret=%d\n", exit_status);

	return exit_status;
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppView(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	UNUSED(p_evg);
	D("[E3 AV D]: %s\n", "AppView()");
	D("[E3 AV D]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	D("[E3 AV D]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);

	APP_DATA_T *appd = (APP_DATA_T *) p_apd;
	SYN_RETURN_STATUS_T view_status = SYN_SUCCESS;

	if (appd->apd.dialog_hdl == UIS_NULL_HANDLE) {
		UIS_APP_ENV_T app_env;
		UIS_CONTENT_T content = { 0 };

		app_env.routeId = appd->apd.port_id;

		/*
		 * EXL, 15-Nov-2026:
		 *
		 * Создаём контент-форму UIS и отображаем её на экране мобильного телефона.
		 */
		view_status |= UIS_MakeContentFromString("q0Nq1", &content, appd->viewer_title, appd->viewer_msg);
		appd->apd.dialog_hdl = UIS_CreateViewer(&app_env, &content, SYN_NULL);

		view_status |= (appd->apd.dialog_hdl == UIS_NULL_HANDLE);
	}

	D("[E3 AV E]:  ret=%d\n", view_status);

	return view_status;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_View(const char *title, const char *format, ...) {
	P();

	if (EMPTY_STR(title) || EMPTY_STR(format)) {
		return STATUS_APV_FAIL_ARGS_EMPTY;
	}

	/*
	 * EXL, 15-Nov-2026
	 *
	 * Мы совместим заголовок окна и его содержимое (текст) в одном буфере,
	 * который отправим через систему ивентов. Разделителем заголовка и
	 * текста будет являться обычный символ 'ASCII_NULL'.
	 */
	char buf[VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH];
	PORTABLE_strncpy(buf, title, VIEWER_TITLE_MAX_LENGTH);
	buf[VIEWER_TITLE_MAX_LENGTH - 1] = ASCII_NULL;

	va_list args;
	va_start(args, format);

	PORTABLE_TINY_vsnprintf(buf + VIEWER_TITLE_MAX_LENGTH, VIEWER_MESSAGE_MAX_LENGTH, format, args);
	buf[VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH - 1] = ASCII_NULL;

	va_end(args);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Отправляем ивент запуска приложения с сопутствующей нагрузкой в виде
	 * буфера в котором имеется текст, разделённый на заголовок и тело
	 * сообщения. Испущенный ивент запустит функцию `AppStart()` в приложении.
	 */
	const INT32 msg_size = PORTABLE_strlen(buf + VIEWER_TITLE_MAX_LENGTH);
	const SYN_RETURN_STATUS_T ev_status = AFW_CreateInternalQueuedEvAux(
		APP_VIEWER_STARTUP_EVENT,
		AFW_BUF_FLAG_READ_ONLY,
		VIEWER_TITLE_MAX_LENGTH + msg_size + 1,
		(AFW_EV_BUF_T *) buf
	);
	if (ev_status != SYN_SUCCESS) {
		D("[E3 AV E]: %s\n", "Cannot send event with data!");
		D("[E3 AV E]: %s\n", "AFW_CreateInternalQueuedEvAux()");
		D("[E3 AV E]:  ret=%d\n", ev_status);
		return STATUS_APV_FAIL_SEND_EVENT;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Отправим сообщение в лог на всякий случай тоже.
	 */
	L("[E3 AV I]: %s - %s\n", buf, buf + VIEWER_TITLE_MAX_LENGTH);

	return STATUS_APV_OK;
}
