#ifndef P2K_EP3_VIEWER_H
#define P2K_EP3_VIEWER_H

#include "P2K_SDK_Base.h"
#include "P2K_Application.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define VIEWER_STARTUP_EVENT           ((AFW_EVENT_CODE_T) 0xAA000000UL)
#define VIEWER_TITLE_MAX_LENGTH        (32)
#define VIEWER_MESSAGE_MAX_LENGTH      (128)

#define VIEWER_UNICODE_FLAG            (0)

/*
 * EXL, 15-Nov-2026:
 *
 * Функция регистрации приложения в P2K/Synergy фреймворке AFW.
 */
EP3_EXTERNAL void Viewer_MainRegister(void);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция вызова визуального окна с информацией с переменным количеством
 * аргументов, полезная для показа различных сообщений пользователю.
 *
 * Принимает аргументами заголовок окна, формат сообщения и
 * последующие аргументы.
 *
 * Возвращает:
 *     RESULT_OK
 *     STATUS_APV_FAIL_SEND_EVENT      (не удалось отправить ивент)
 *     STATUS_APV_FAIL_ARGS_EMPTY      (пустые аргументы)
 */
EP3_PUBLIC_API EP3_STATUS_T EP3_API_VWR_View(const char *title, const char *format, ...);
EP3_PUBLIC_API EP3_STATUS_T EP3_API_VWR_Unicode(const WCHAR *title, const WCHAR *message);

#if defined(FTR_HOST_BUILD)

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

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_VIEWER_H */
