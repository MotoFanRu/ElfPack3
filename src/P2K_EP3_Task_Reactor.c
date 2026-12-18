#include <P2K_SDK_Base.h>
#include <P2K_SUAPI.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Task_Reactor.h>

EP3_INTERNAL SU_QUEUE_HANDLE TAR_Create_Task_Port_Queue(
	const UINT16 port_id,
	const char *port_name
) {
	P();

	SU_RET_STATUS ret_status;

	SU_QUEUE_HANDLE queue_hdl = suCreateQueue(&ret_status);
	if (ret_status != SU_OK) {
		D("[EP3 TAR E]: %s\n", "suCreateQueue()");
		D("[EP3 TAR E]:  ret_status=0x%08X\n", ret_status);
		return NULL;
	}

	SU_PORT_HANDLE port_hdl = suCreatePortFromQueue(queue_hdl, port_id, &ret_status);
	if (ret_status != SU_OK) {
		D("[EP3 TAR E]: %s\n", "suCreatePortFromQueue()");
		D("[EP3 TAR E]:  ret_status=0x%08X\n", ret_status);
		return NULL;
	}

	suRegisterName(port_name, (UINT32) ((ADDR) port_hdl), &ret_status);
	if (ret_status != SU_OK) {
		D("[EP3 TAR E]: %s\n", "suRegisterName()");
		D("[EP3 TAR E]:  ret_status=0x%08X\n", ret_status);
		return NULL;
	}

	D("[EP3 TAR D]: %s\n", "Task registered!");
	D("[EP3 TAR D]:  port_name=%s\n", port_name);
	D("[EP3 TAR D]:  port_id=0x%04X\n", port_id);
	D("[EP3 TAR D]:  port_hdl=" PRI_ADDR "\n", (ADDR) port_hdl);
	D("[EP3 TAR D]:  queue_hdl=" PRI_ADDR "\n", (ADDR) queue_hdl);

	return queue_hdl;
}

__attribute__((used, section(".text.ep3.task_a_entry_point")))
EP3_ENTRY_POINT void EP3_Task_Reactor_A(void) {
	P();

	SU_RET_STATUS ret_status;

	SU_QUEUE_HANDLE queue_hdl = TAR_Create_Task_Port_Queue(TASK_REACTOR_PORT_A, TASK_REACTOR_PORT_NAME_A);
	if (IS_NULL(queue_hdl)) {
		P();
		return;
	}
	L("[EP3 TAR I]: [A]: %s\n", "Registered " TASK_REACTOR_PORT_NAME_A);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Регистрируем в SUAPI функцию отправки функций в таски на
	 * исполнение как API. Это позволит использовать её глобально
	 * без внесения в библиотеки.
	 */
	const ADDR func_addr = (ADDR) &EP3_API_TAR_Send_To_Reactor_Core;
	suRegisterName(TASK_REACTOR_FUNC_NAME, (UINT32) ((ADDR) func_addr), &ret_status);
	if (ret_status != SU_OK) {
		D("[EP3 TAR E]: [A]: %s\n", "suRegisterName()");
		D("[EP3 TAR E]: [A]:  ret_status=0x%08X\n", ret_status);
		return;
	}
	L("[EP3 TAR I]: [A]: %s\n", "Registered " TASK_REACTOR_FUNC_NAME);
	D("[EP3 TAR D]: [A]:  func_addr=" PRI_ADDR "\n", (ADDR) func_addr);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Бесконечный цикл для `EP3_Reactor_Task_A()` таска.
	 */
	while (TRUE) {
		TASK_REACTOR_MSG_T *msg = (TASK_REACTOR_MSG_T *) suReceiveMessageFromQueue(
			queue_hdl, SU_WAIT_FOREVER, &ret_status
		);

		if ((ret_status == SU_OK) && IS_NOT_NULL(msg)) {
			const ADDR f_addr = msg->func_addr;
			const ADDR a_addr = msg->args_addr;

			L("[EP3 TAR I]: [A]: %s\n", "Got Message!");
			D("[EP3 TAR D]: [A]:  msg=" PRI_ADDR "\n", (ADDR) msg);
			D("[EP3 TAR D]: [A]:  f_addr=" PRI_ADDR "\n", (ADDR) f_addr);
			D("[EP3 TAR D]: [A]:  a_addr=" PRI_ADDR "\n", (ADDR) a_addr);

			suDeleteMessage(msg, &ret_status);
			if (ret_status != SU_OK) {
				P();
			}

#if !defined(FTR_HOST_BUILD)
			const EP3_REACTOR_FUNC_T task_func = (const EP3_REACTOR_FUNC_T) f_addr;
			const EP3_STATUS_T ret_task = task_func((const ADDR *) a_addr);
#else
			const EP3_STATUS_T ret_task = STATUS_TAR_OK;
#endif /* !FTR_HOST_BUILD */

			L("[EP3 TAR I]: [A]:  ret_task=0x%08X\n", ret_task);

#if defined(FTR_HOST_BUILD)
			return;
#endif /* FTR_HOST_BUILD */
		}
	}
}

__attribute__((used, section(".text.ep3.task_b_entry_point")))
EP3_ENTRY_POINT void EP3_Task_Reactor_B(void) {
	P();

	SU_RET_STATUS ret_status;

	SU_QUEUE_HANDLE queue_hdl = TAR_Create_Task_Port_Queue(TASK_REACTOR_PORT_B, TASK_REACTOR_PORT_NAME_B);
	if (IS_NULL(queue_hdl)) {
		P();
		return;
	}
	L("[EP3 TAR I]: [B]: %s\n", "Registered " TASK_REACTOR_PORT_NAME_B);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Бесконечный цикл для `EP3_Reactor_Task_B()` таска.
	 */
	while (TRUE) {
		TASK_REACTOR_MSG_T *msg = (TASK_REACTOR_MSG_T *) suReceiveMessageFromQueue(
				queue_hdl, SU_WAIT_FOREVER, &ret_status
		);
		if ((ret_status == SU_OK) && IS_NOT_NULL(msg)) {
			const ADDR f_addr = msg->func_addr;
			const ADDR a_addr = msg->args_addr;

			L("[EP3 TAR I]: [B]: %s\n", "Got Message!");
			D("[EP3 TAR D]: [B]:  msg=" PRI_ADDR "\n", (ADDR) msg);
			D("[EP3 TAR D]: [B]:  f_addr=" PRI_ADDR "\n", (ADDR) f_addr);
			D("[EP3 TAR D]: [B]:  a_addr=" PRI_ADDR "\n", (ADDR) a_addr);

			suDeleteMessage(msg, &ret_status);
			if (ret_status != SU_OK) {
				P();
			}

#if !defined(FTR_HOST_BUILD)
			const EP3_REACTOR_FUNC_T task_func = (const EP3_REACTOR_FUNC_T) f_addr;
			const EP3_STATUS_T ret_task = task_func((const ADDR *) a_addr);
#else
			const EP3_STATUS_T ret_task = STATUS_TAR_OK;
#endif /* !FTR_HOST_BUILD */
			L("[EP3 TAR I]: [B]  ret_task=0x%08X\n", ret_task);

#if defined(FTR_HOST_BUILD)
			return;
#endif /* FTR_HOST_BUILD */
		}
	}
}

EP3_PUBLIC_API EP3_STATUS_T EP3_API_TAR_Send_To_Reactor_Core(const TASK_ARGS_T *args) {
	P();

	if (IS_NULL(args)) {
		P();
		return STATUS_TAR_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(args->port_name)) {
		P();
		return STATUS_TAR_FAIL_ARGS_EMPTY;
	}
	if (IS_NULL_ADDR(args->func_addr)) {
		P();
		return STATUS_TAR_FAIL_ARGS_WRONG;
	}

	SU_RET_STATUS ret_status;

	SU_PORT_HANDLE port_hdl = (SU_PORT_HANDLE) ((ADDR) suFindName(
		args->port_name, SU_NOWAIT, &ret_status
	));
	if ((ret_status != SU_OK) || IS_NULL(port_hdl)) {
		P();
		return STATUS_TAR_FAIL_PORT_NOT_FOUND;
	}

	TASK_REACTOR_MSG_T *msg = (TASK_REACTOR_MSG_T *) suCreateMessage(
		sizeof(TASK_REACTOR_MSG_T), TASK_REACTOR_MSG_TYPE_GENERAL, port_hdl, &ret_status
	);
	if ((ret_status != SU_OK) || IS_NULL(msg)) {
		P();
		return STATUS_TAR_FAIL_MESSAGE_CANT_CREATE;
	}

	msg->func_addr = args->func_addr;
	msg->args_addr = args->args_addr;

	suSendMessage(msg, port_hdl, &ret_status);
	if (ret_status != SU_OK) {
		P();
		suDeleteMessage(msg, &ret_status);
		if (ret_status != SU_OK) {
			P();
		}
		return STATUS_TAR_FAIL_MESSAGE_CANT_SEND;
	}

	D("[EP3 TAR D]: %s\n", "Sent Message!");
	D("[EP3 TAR D]:  port_name=%s\n", args->port_name);
	D("[EP3 TAR D]:  port_hdl=" PRI_ADDR "\n", (ADDR) port_hdl);
	D("[EP3 TAR D]:  msg=" PRI_ADDR "\n", (ADDR) msg);
	D("[EP3 TAR D]:  func_addr=" PRI_ADDR "\n", (ADDR) msg->func_addr);
	D("[EP3 TAR D]:  args_addr=" PRI_ADDR "\n", (ADDR) msg->args_addr);

	return STATUS_TAR_OK;
}
