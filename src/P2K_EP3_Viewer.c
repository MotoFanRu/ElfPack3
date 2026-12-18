#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_Application.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Viewer.h>

typedef enum {
	APP_STATE_ANY,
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

#endif /* !FTR_HOST_BUILD */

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

static const AFW_EVENT_CODE_T app_event_reg_table[] = {
	VIEWER_STARTUP_EVENT
};

static const char app_name_string[APP_NAME_SIZE + 1] = "EP3_Viewer";

EP3_EXTERNAL void Viewer_MainRegister(void) {
	P();

	if (
		APP_Register(
			&app_event_reg_table[0],
			ARRAY_SIZE(app_event_reg_table),
			app_state_trans_table,
			APP_STATE_MAX,
			&AppStart
		) != SYN_SUCCESS
	) {
		P();
		return;
	}

	L("[EP3 VWR I]: Register: %s\n", app_name_string);
	D("[EP3 VWR D]:  ev=0x%08X\n", app_event_reg_table[0]);
	D("[EP3 VWR D]:  start_fn=" PRI_ADDR "\n", (ADDR) &AppStart);
}

EP3_INTERNAL SYN_RETURN_STATUS_T AppStart(
	AFW_EVENT_GROUP_T *p_evg,
	const AFW_APP_REGISTRY_ID_T reg_id,
	const AFW_EV_DATA_APP_REG_T *reg_hdl
) {
	P();

	UNUSED(reg_hdl);

	if (AFW_InquireRoutingStackByRegId(reg_id) == SYN_SUCCESS) {
		P();
		L("[EP3 VWR E]: Already running: %s\n", app_name_string);
		D("[EP3 VWR D]:  reg_id=0x%08X\n", (UINT32) reg_id);
		return SYN_FAIL;
	}

	const AFW_EVENT_T *event = AFW_GetEv(p_evg);
	if (event->ev_code != VIEWER_STARTUP_EVENT) {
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
	 * Инициализируем поля структуры приложения данными, которые по итогу
	 * прилетели в отправленном ивенте.
	 *
	 * Разделителем заголовка и текста является обычный символ 'ASCII_NULL'.
	 */
	appd->viewer_title[0] = UNICODE_NULL;
	appd->viewer_msg[0] = UNICODE_NULL;
	PORTABLE_u_strncat(
		appd->viewer_title, (const WCHAR *) (event->ev_auxd), VIEWER_TITLE_MAX_LENGTH
	);
	PORTABLE_u_strncat(
		appd->viewer_msg, ((const WCHAR *) (event->ev_auxd)) + VIEWER_TITLE_MAX_LENGTH, VIEWER_MESSAGE_MAX_LENGTH
	);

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
		appd->viewer_title[0] = UNICODE_NULL;
		appd->viewer_msg[0] = UNICODE_NULL;
	}

	L("[EP3 VWR I]: Start: %s\n", app_name_string);
	D("[EP3 VWR D]:  reg_id=0x%08X\n", reg_id);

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

	L("[EP3 VWR I]: Exit: %s\n", app_name_string);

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
		view_status |= UIS_MakeContentFromString("q0Nq1", &content, appd->viewer_title, appd->viewer_msg);
		appd->apd.dialog_hdl = UIS_CreateViewer(&app_env, &content, SYN_NULL);

		view_status |= (appd->apd.dialog_hdl == UIS_NULL_HANDLE);

		L("[EP3 VWR I]: View: %s\n", app_name_string);
	}

	return view_status;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_VWR_View(const char *title, const char *format, ...) {
	P();

	if (IS_EMPTY_STR(title) || IS_EMPTY_STR(format)) {
		P();
		return STATUS_VWR_FAIL_ARGS_EMPTY;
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

	WCHAR w_buf[VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH];
	PORTABLE_u_atou(buf, w_buf);
	PORTABLE_u_atou(buf + VIEWER_TITLE_MAX_LENGTH, w_buf + VIEWER_TITLE_MAX_LENGTH);
	const SYN_RETURN_STATUS_T ev_status = AFW_CreateInternalQueuedEvAux(
		VIEWER_STARTUP_EVENT,
		AFW_BUF_FLAG_READ_ONLY,
		sizeof(WCHAR) * (VIEWER_TITLE_MAX_LENGTH + msg_size + 1),
		(AFW_EV_BUF_T *) w_buf
	);
	if (ev_status != SYN_SUCCESS) {
		P();
		return STATUS_VWR_FAIL_SEND_EVENT;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Отправим сообщение в лог на всякий случай тоже.
	 */
	L("[EP3 VWR I]: %s\n", buf);
	L("[EP3 VWR I]: %s\n", buf + VIEWER_TITLE_MAX_LENGTH);

	return STATUS_VWR_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_VWR_Unicode(const WCHAR *title, const WCHAR *message) {
	P();

	if (IS_EMPTY_STR(title) || IS_EMPTY_STR(message)) {
		P();
		return STATUS_VWR_FAIL_ARGS_EMPTY;
	}

	WCHAR w_buf[VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH];
	w_buf[0] = UNICODE_NULL;
	PORTABLE_u_strncat(w_buf, title, VIEWER_TITLE_MAX_LENGTH);
	w_buf[VIEWER_TITLE_MAX_LENGTH] = UNICODE_NULL;
	PORTABLE_u_strncat(w_buf + VIEWER_TITLE_MAX_LENGTH, message, VIEWER_MESSAGE_MAX_LENGTH);
	w_buf[VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH] = UNICODE_NULL;

	const INT32 msg_size = PORTABLE_u_strlen(w_buf + VIEWER_TITLE_MAX_LENGTH);

	const SYN_RETURN_STATUS_T ev_status = AFW_CreateInternalQueuedEvAux(
		VIEWER_STARTUP_EVENT,
		AFW_BUF_FLAG_READ_ONLY,
		sizeof(WCHAR) * (VIEWER_TITLE_MAX_LENGTH + msg_size + 1),
		(AFW_EV_BUF_T *) w_buf
	);
	if (ev_status != SYN_SUCCESS) {
		P();
		return STATUS_VWR_FAIL_SEND_EVENT;
	}

	LU("[EP3 VWR I]: %s\n", w_buf);
	LU("[EP3 VWR I]: %s\n", w_buf + VIEWER_TITLE_MAX_LENGTH);

	return STATUS_VWR_OK;
}
