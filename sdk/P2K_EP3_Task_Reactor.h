#ifndef P2K_EP3_TASK_REACTOR_H
#define P2K_EP3_TASK_REACTOR_H

#include "P2K_SDK_Base.h"
#include "P2K_SUAPI.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define TASK_REACTOR_PORT_A            (0xFEED)
#define TASK_REACTOR_PORT_B            (0xFACE)
#define TASK_REACTOR_FUNC_NAME         "ep3/tar"
#define TASK_REACTOR_PORT_NAME_A       "ep3/tar_a"
#define TASK_REACTOR_PORT_NAME_B       "ep3/tar_b"
#define TASK_REACTOR_MSG_TYPE_GENERAL  (0)

typedef struct tagREACTOR_MSG_T {
	ADDR func_addr;
	ADDR args_addr;
} TASK_REACTOR_MSG_T;

typedef struct tagREACTOR_ARGS_T {
	const char *port_name;
	ADDR func_addr;
	ADDR args_addr;
} TASK_REACTOR_ARGS_T;

/*
 * EXL, 15-Nov-2026:
 *
 * Эти две функции тасок подменяют патчем существующие в прошивке телефона
 * отладочные таски `logger_config_main_task()` и `logger_flusher_task()`,
 * которые отключаются вместе с функциями `suLogData()` и `suLogMessage()`.
 *
 * Приоритеты тасок могут быть выставлены в специальной таблице VRTXmc внутри
 * самой прошивки телефона.
 */
EP3_ENTRY_POINT void EP3_Task_Reactor_A(void);
EP3_ENTRY_POINT void EP3_Task_Reactor_B(void);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция прокинутая в API проекта, с помощью которой можно отправить
 * на исполнение любую функцию внутрь одного из двух доступных в постоянном
 * ожидании тасок.
 */
EP3_PUBLIC_API EP3_STATUS_T EP3_API_Send_To_Task_Reactor_Core(const TASK_REACTOR_ARGS_T *args);
typedef EP3_STATUS_T (* EP3_API_SEND_TO_TASK_REACTOR_CORE_T)(const TASK_REACTOR_ARGS_T *args);

/*
 * EXL, 15-Nov-2026:
 *
 * Функция, которая отправляется внутрь таска на исполнение должна
 * иметь следующий вид.
 */
typedef EP3_STATUS_T (* EP3_REACTOR_FUNC_T)(const ADDR *args);

#if defined(FTR_HOST_BUILD)

EP3_INTERNAL SU_QUEUE_HANDLE TAR_Create_Task_Port_Queue(
	const UINT16 port_id,
	const char *port_name
);

#endif /* FTR_HOST_BUILD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_EP3_TASK_REACTOR_H */
