#include <P2K_SDK_Base.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_Task_Reactor.h>

EP3_INTERNAL void test_TAR_Create_Task_Port_Queue(void) {
	ASSERT_NOT_NULL(TAR_Create_Task_Port_Queue(TASK_REACTOR_PORT_A, TASK_REACTOR_PORT_NAME_A));
}

EP3_INTERNAL void test_EP3_Task_Reactor_A(void) {
	EP3_Task_Reactor_A();
}

EP3_INTERNAL void test_EP3_Task_Reactor_B(void) {
	EP3_Task_Reactor_B();
}

EP3_INTERNAL void test_EP3_API_TAR_Send_To_Reactor_Core(void) {
	TASK_ARGS_T args = { 0 };

	ASSERT_EQ_INT(STATUS_TAR_FAIL_ARGS_NULL, EP3_API_TAR_Send_To_Reactor_Core(NULL));
	ASSERT_EQ_INT(STATUS_TAR_FAIL_ARGS_EMPTY, EP3_API_TAR_Send_To_Reactor_Core(&args));

	args.port_name = TASK_REACTOR_PORT_NAME_A;
	ASSERT_EQ_INT(STATUS_TAR_FAIL_ARGS_WRONG, EP3_API_TAR_Send_To_Reactor_Core(&args));

	args.port_name = TASK_REACTOR_PORT_NAME_A;
	args.func_addr = (ADDR) 0x20000000UL;
	ASSERT_EQ_INT(STATUS_TAR_FAIL_PORT_NOT_FOUND, EP3_API_TAR_Send_To_Reactor_Core(&args));
}

EP3_INTERNAL void test_P2K_EP3_Task_Reactor(void) {
	RUN_TEST(test_TAR_Create_Task_Port_Queue);

	RUN_TEST(test_EP3_Task_Reactor_A);
	RUN_TEST(test_EP3_Task_Reactor_B);

	RUN_TEST(test_EP3_API_TAR_Send_To_Reactor_Core);
}

int main(void) {
	test_P2K_EP3_Task_Reactor();
	return RESULT_OK;
}
