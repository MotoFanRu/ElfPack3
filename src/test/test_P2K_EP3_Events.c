#include <P2K_SDK_Base.h>
#include <P2K_SDK_Constants.h>
#include <P2K_Application.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Test.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Events.h>

EP3_INTERNAL void test_EVT_Request_Base_Update(void) {
	AFW_EVENT_CODE_T ev_base = EP3_EV_BASE;
	ASSERT_EQ_INT(EP3_EV_BASE, EVT_Request_Base_Update(&ev_base));
	ASSERT_EQ_INT(EP3_EV_BASE + (EP3_EV_BASE_STEP * 1), EVT_Request_Base_Update(&ev_base));
	ASSERT_EQ_INT(EP3_EV_BASE + (EP3_EV_BASE_STEP * 2), EVT_Request_Base_Update(&ev_base));
	ASSERT_EQ_INT(EP3_EV_BASE + (EP3_EV_BASE_STEP * 3), EVT_Request_Base_Update(&ev_base));
	ASSERT_EQ_INT(EP3_EV_BASE + (EP3_EV_BASE_STEP * 4), EVT_Request_Base_Update(&ev_base));
	ASSERT_EQ_INT(EP3_EV_BASE + (EP3_EV_BASE_STEP * 5), EVT_Request_Base_Update(&ev_base));
}

EP3_INTERNAL void test_EVT_Request_Base(void) {
	ASSERT_EQ_INT(AFW_EV_NULL, EVT_Request_Base());
}

EP3_INTERNAL void test_EVT_Base_Init(void) {
	EVT_BSG_T *evb = NULL;
	ASSERT_NULL(evb);
	ASSERT_EQ_INT(STATUS_EVT_OK, EVT_Base_Init(&evb));
	ASSERT_NOT_NULL(evb);
	ASSERT_EQ_INT(EP3_EV_BASE, evb->ebs);
	free(evb);
}

EP3_INTERNAL SYN_RETURN_STATUS_T Test_Func_1(AFW_EVENT_GROUP_T *p_evg, APP_INSTANCE_DATA_T *p_apd) {
	UNUSED(p_evg);
	UNUSED(p_apd);

	P();

	return RESULT_OK;
}

EP3_INTERNAL SYN_RETURN_STATUS_T Test_Func_2(AFW_EVENT_GROUP_T *p_evg, APP_INSTANCE_DATA_T *p_apd) {
	UNUSED(p_evg);
	UNUSED(p_apd);

	P();

	return RESULT_OK;
}

EP3_INTERNAL SYN_RETURN_STATUS_T Test_Func_3(AFW_EVENT_GROUP_T *p_evg, APP_INSTANCE_DATA_T *p_apd) {
	UNUSED(p_evg);
	UNUSED(p_apd);

	P();

	return RESULT_OK;
}

EP3_INTERNAL SYN_RETURN_STATUS_T Test_Func_4(AFW_EVENT_GROUP_T *p_evg, APP_INSTANCE_DATA_T *p_apd) {
	UNUSED(p_evg);
	UNUSED(p_apd);

	P();

	return RESULT_OK;
}

EP3_INTERNAL SYN_RETURN_STATUS_T Test_Func_5(AFW_EVENT_GROUP_T *p_evg, APP_INSTANCE_DATA_T *p_apd) {
	UNUSED(p_evg);
	UNUSED(p_apd);

	P();

	return RESULT_OK;
}

EP3_INTERNAL void test_EP3_API_EVT_HDL_TBL_Init(void) {
	APP_EV_HANDLER_ENTRY_T app_state_view_ev_table[] = {
		{ .ev_code = AFW_EV_GRANT_TOKEN, .p_ev_func = &Test_Func_1                },
		{ .ev_code = EP3_EV_RESERVED,    .p_ev_func = &Test_Func_2                },
		{ .ev_code = STRANGE_CONST,      .p_ev_func = &Test_Func_2                },
		{ .ev_code = 0xC0000150,         .p_ev_func = &Test_Func_5                },
		{ .ev_code = EP3_EV_RESERVED,    .p_ev_func = &Test_Func_3                },
		{ .ev_code = UIS_EV_DONE,        .p_ev_func = &Test_Func_4                },
		{ .ev_code = EP3_EV_RESERVED,    .p_ev_func = &Test_Func_5                },
		{ .ev_code = APP_END_EV_TABLE,   .p_ev_func = APP_INVALID_FUNCTION_PTR    }
	};

	const AFW_EVENT_CODE_T ev_base = 0xA0000000;

	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Init(NULL, ev_base));
	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Init(app_state_view_ev_table, ev_base));
	ASSERT_EQ_INT((ev_base + 1) + 3, EP3_API_EVT_HDL_TBL_Init(app_state_view_ev_table, ev_base + 1));

	ASSERT_EQ_INT(APP_END_EV_TABLE, EP3_API_EVT_HDL_TBL_Init(app_state_view_ev_table, APP_END_EV_TABLE));
	ASSERT_EQ_INT(EP3_EV_RESERVED, EP3_API_EVT_HDL_TBL_Init(app_state_view_ev_table, EP3_EV_RESERVED));
}

EP3_INTERNAL void test_EP3_API_EVT_HDL_TBL_Find(void) {
	const APP_EV_HANDLER_ENTRY_T app_state_view_ev_table[] = {
		{ .ev_code = AFW_EV_GRANT_TOKEN, .p_ev_func = &Test_Func_1                },
		{ .ev_code = AFW_EV_GAIN_FOCUS,  .p_ev_func = &Test_Func_2                },
		{ .ev_code = UIS_EV_DIALOG_DONE, .p_ev_func = &Test_Func_3                },
		{ .ev_code = UIS_EV_DONE,        .p_ev_func = &Test_Func_4                },
		{ .ev_code = APP_END_EV_TABLE,   .p_ev_func = APP_INVALID_FUNCTION_PTR    }
	};

	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Find(NULL, NULL));
	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, NULL));
	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Find(NULL, Test_Func_1));

	ASSERT_EQ_INT(AFW_EV_GRANT_TOKEN, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, Test_Func_1));
	ASSERT_EQ_INT(AFW_EV_GAIN_FOCUS, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, Test_Func_2));
	ASSERT_EQ_INT(UIS_EV_DIALOG_DONE, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, Test_Func_3));
	ASSERT_EQ_INT(UIS_EV_DONE, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, Test_Func_4));
	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, Test_Func_5));
	ASSERT_EQ_INT(AFW_EV_NULL, EP3_API_EVT_HDL_TBL_Find(app_state_view_ev_table, APP_INVALID_FUNCTION_PTR));
}

EP3_INTERNAL void test_EP3_API_EVT_GLB_Send(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, EP3_API_EVT_GLB_Send(
		(AFW_EVENT_CODE_T) 0xB0000000
	));
}

EP3_INTERNAL void test_EP3_API_EVT_GLB_Send_Data(void) {
	BYTE *data = (BYTE *) malloc(1024);
	memset(data, 'A', 1024);

	ASSERT_EQ_INT(SYN_SUCCESS, EP3_API_EVT_GLB_Send_Data(
		(AFW_EVENT_CODE_T) 0xB0000000, AFW_BUF_FLAG_READ_ONLY, 1024, data
	));
	ASSERT_EQ_INT('A', data[0]);
	ASSERT_EQ_INT('A', data[1024 / 2]);
	ASSERT_EQ_INT('A', data[1024 - 1]);

	ASSERT_EQ_INT(SYN_SUCCESS, EP3_API_EVT_GLB_Send_Data(
		(AFW_EVENT_CODE_T) 0xB0000000, AFW_BUF_FLAG_CONSUME, 1024, data
	));
	ASSERT_EQ_INT(0, data[0]);
	ASSERT_EQ_INT(0, data[1024 / 2]);
	ASSERT_EQ_INT(0, data[1024 - 1]);

	free(data);
}

EP3_INTERNAL void test_EP3_API_EVT_APP_Send(void) {
	ASSERT_EQ_INT(SYN_SUCCESS, EP3_API_EVT_APP_Send(
		(AFW_EVENT_CODE_T) 0xB0000000, (AFW_EV_ROUTE_ID_T) 0xC0000000
	));
}

EP3_INTERNAL void test_EP3_API_EVT_APP_Send_Data(void) {
	BYTE *data = (BYTE *) malloc(1024);
	memset(data, 'A', 1024);

	ASSERT_EQ_INT(SYN_SUCCESS, EP3_API_EVT_APP_Send_Data(
		(AFW_EVENT_CODE_T) 0xB0000000, (AFW_EV_ROUTE_ID_T) 0xC0000000,
		AFW_BUF_FLAG_READ_ONLY, 1024, data
	));
	ASSERT_EQ_INT('A', data[0]);
	ASSERT_EQ_INT('A', data[1024 / 2]);
	ASSERT_EQ_INT('A', data[1024 - 1]);

	ASSERT_EQ_INT(SYN_SUCCESS, EP3_API_EVT_APP_Send_Data(
		(AFW_EVENT_CODE_T) 0xB0000000, (AFW_EV_ROUTE_ID_T) 0xC0000000,
		AFW_BUF_FLAG_CONSUME, 1024, data
	));
	ASSERT_EQ_INT(0, data[0]);
	ASSERT_EQ_INT(0, data[1024 / 2]);
	ASSERT_EQ_INT(0, data[1024 - 1]);

	free(data);
}

EP3_INTERNAL void test_P2K_EP3_Events(void) {
	RUN_TEST(test_EVT_Request_Base_Update);
	RUN_TEST(test_EVT_Request_Base);
	RUN_TEST(test_EVT_Base_Init);

	RUN_TEST(test_EP3_API_EVT_HDL_TBL_Init);
	RUN_TEST(test_EP3_API_EVT_HDL_TBL_Find);

	RUN_TEST(test_EP3_API_EVT_GLB_Send);
	RUN_TEST(test_EP3_API_EVT_GLB_Send_Data);
	RUN_TEST(test_EP3_API_EVT_APP_Send);
	RUN_TEST(test_EP3_API_EVT_APP_Send_Data);
}

int main(void) {
	test_P2K_EP3_Events();
	return RESULT_OK;
}
