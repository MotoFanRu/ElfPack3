#include <P2K_SDK_Base.h>
#include <P2K_C_Arg.h>
#include <P2K_C_Lib.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_SUAPI.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_Application.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Logger.h>
#include <P2K_EP3_APP_Viewer.h>

EP3_EXTERNAL SYN_RETURN_STATUS_T AFW_InquireRoutingStackByRegId(
	const AFW_APP_REGISTRY_ID_T reg_id
) {
	P();

	L("[E3 HS I]: %s\n", "AFW_InquireRoutingStackByRegId()");
	L("[E3 HS I]:  reg_id=0x%04X\n", reg_id);

	L("[E3 HS I]:  ret=%d\n", SYN_FAIL);
	return SYN_FAIL;
}

EP3_EXTERNAL AFW_EVENT_T *AFW_GetEv(
	AFW_EVENT_GROUP_T *evg
) {
	P();

	L("[E3 HS I]: %s\n", "AFW_GetEv()");
	L("[E3 HS I]:  evg=" PRI_ADDR "\n", (ADDR) evg);

	static AFW_EVENT_T ev = { 0 };
	static char data[VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH] = { '\0' };
	data[0] = 'T';
	data[1] = 'i';
	data[2] = 't';
	data[3] = 'l';
	data[4] = 'e';
	data[5] = '\0';
	data[VIEWER_TITLE_MAX_LENGTH + 0] = 'M';
	data[VIEWER_TITLE_MAX_LENGTH + 1] = 'e';
	data[VIEWER_TITLE_MAX_LENGTH + 2] = 's';
	data[VIEWER_TITLE_MAX_LENGTH + 3] = 's';
	data[VIEWER_TITLE_MAX_LENGTH + 4] = 'a';
	data[VIEWER_TITLE_MAX_LENGTH + 5] = 'g';
	data[VIEWER_TITLE_MAX_LENGTH + 6] = 'e';
	data[VIEWER_TITLE_MAX_LENGTH + 7] = '\0';

	ev.ev_code = APP_VIEWER_STARTUP_EVENT;
	ev.ev_bsize = VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH;
	ev.ev_auxd = (AFW_EV_BUF_T *) &data;
	L("[E3 HS I]:  ev.ev_code=0x%08X\n", ev.ev_code);
	L("[E3 HS I]:  ev.ev_bsize=%d\n", ev.ev_bsize);
	L("[E3 HS I]:  ev.ev_auxd=" PRI_ADDR "\n", (ADDR) ev.ev_auxd);
	L("[E3 HS I]:  ev.ev_auxd (title)=%s\n", (const char *) ev.ev_auxd);
	L("[E3 HS I]:  ev.ev_auxd (message)=%s\n", ((const char *) ev.ev_auxd) + VIEWER_TITLE_MAX_LENGTH);

	L("[E3 HS I]:  ret=" PRI_ADDR "\n", (ADDR) &ev);
	return &ev;
}

extern SYN_RETURN_STATUS_T AFW_CreateInternalQueuedEvPriv(
	const AFW_EVENT_CODE_T ev_code,
	const AFW_AUF_SEQ_NUM_T ev_seqn,
	const AFW_EV_ROUTE_ID_T ev_rtid,
	const AFW_EVENT_CATG_T ev_catg,
	const AFW_DATA_LOG_APP_ID_T log_id,
	AFW_EVENT_DATA_T *ev_data,
	const AFW_EV_BUF_FLAG_T ev_bflag,
	const AFW_EV_BUF_SIZE_T ev_bsize,
	AFW_EV_BUF_T *ev_auxd,
	const AFW_SVC_EV_TYPE_T svc_type
) {
	P();
	L("[E3 HS I]: %s\n", "AFW_CreateInternalQueuedEvPriv()");
	L("[E3 HS I]:  ev_code=0x%08X\n", ev_code);
	L("[E3 HS I]:  ev_seqn=0x%08X\n", ev_seqn);
	L("[E3 HS I]:  ev_rtid=0x%08X\n", ev_rtid);
	L("[E3 HS I]:  ev_catg=0x%02X\n", ev_catg);
	L("[E3 HS I]:  log_id=0x%08X\n", log_id);
	L("[E3 HS I]:  ev_data=" PRI_ADDR "\n", (ADDR) ev_data);
	L("[E3 HS I]:  ev_bflag=0x%02X\n", ev_bflag);
	L("[E3 HS I]:  ev_bsize=0x%04X\n", ev_bsize);
	L("[E3 HS I]:  ev_auxd=" PRI_ADDR "\n", (ADDR) ev_auxd);
	L("[E3 HS I]:  svc_type=0x%02X\n", svc_type);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_Register(
	const APP_EVENT_REG_T event_reg_table[],
	const UINT8 number_of_events,
	const APP_STATE_TRANSIT_T *p_state_trans_table,
	const APP_STATE_T max_states,
	const AFW_START_APP_FUNCTION_T p_startup_function
) {
	P();

	L("[E3 HS I]: %s\n", "APP_Register()");
	L("[E3 HS I]:  event_reg_table=" PRI_ADDR "\n", (ADDR) event_reg_table);
	L("[E3 HS I]:  number_of_events=%d\n", number_of_events);
	L("[E3 HS I]:  p_state_trans_table=" PRI_ADDR "\n", (ADDR) p_state_trans_table);
	L("[E3 HS I]:  max_states=%d\n", max_states);
	L("[E3 HS I]:  p_startup_function=" PRI_ADDR "\n", (ADDR) p_startup_function);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL APP_INSTANCE_DATA_T *APP_InitAppData(
	const AFW_HANDLE_EVENT_FUNCTION_T handle_event_function,
	const UINT32 app_data_size,
	const AFW_APP_REGISTRY_ID_T reg_id,
	const UINT32 history_size,
	const UINT16 max_state_levels,
	const AFW_APP_PRIORITY_T token_priority,
	const AFW_APP_CENTRICNESS_T centricity,
	const AFW_APP_RSTACK_TYPE_T routing_stack,
	const AFW_APP_RSTACK_POS_T stack_priority
) {
	P();

	L("[E3 HS I]: %s\n", "APP_InitAppData()");
	L("[E3 HS I]:  handle_event_function=" PRI_ADDR "\n", (ADDR) handle_event_function);
	L("[E3 HS I]:  app_data_size=0x%08X\n", app_data_size);
	L("[E3 HS I]:  reg_id=0x%04X\n", reg_id);
	L("[E3 HS I]:  history_size=0x%08X\n", history_size);
	L("[E3 HS I]:  max_state_levels=0x%04X\n", max_state_levels);
	L("[E3 HS I]:  token_priority=0x%08X\n", token_priority);
	L("[E3 HS I]:  centricity=0x%02X\n", centricity);
	L("[E3 HS I]:  routing_stack=0x%02X\n", routing_stack);
	L("[E3 HS I]:  stack_priority=0x%02X\n", stack_priority);

	static APP_INSTANCE_DATA_T appd = { 0 };

	L("[E3 HS I]:  ret=" PRI_ADDR "\n", (ADDR) &appd);
	return &appd;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_Start(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	const APP_STATE_T init_state,
	const APP_STATE_TRANSIT_T *p_state_trans_table,
	APP_HANDLER_FUNC_T *exit_app_function,
	const char *p_app_name,
	const APP_STATE_NAME_TABLE_T *p_state_name_table
) {
	P();

	L("[E3 HS I]: %s\n", "APP_Start()");
	L("[E3 HS I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[E3 HS I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[E3 HS I]:  init_state=0x%02X\n", init_state);
	L("[E3 HS I]:  p_state_trans_table=" PRI_ADDR "\n", (ADDR) p_state_trans_table);
	L("[E3 HS I]:  exit_app_function=" PRI_ADDR "\n", (ADDR) exit_app_function);
	L("[E3 HS I]:  p_app_name=%s\n", p_app_name);
	L("[E3 HS I]:  p_state_name_table=" PRI_ADDR "\n", (ADDR) p_state_name_table);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_HandleFailedAppStart(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	AFW_APP_DATA_HDL_T *p_data
) {
	P();

	L("[E3 HS I]: %s\n", "APP_HandleFailedAppStart()");
	L("[E3 HS I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[E3 HS I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[E3 HS I]:  p_data=" PRI_ADDR "\n", (ADDR) p_data);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_UtilUISDialogDelete(
	UIS_DIALOG_HANDLE_T *p_dialog_hdl
) {
	P();

	L("[E3 HS I]: %s\n", "APP_UtilUISDialogDelete()");
	L("[E3 HS I]:  p_dialog_hdl=" PRI_ADDR "\n", (ADDR) p_dialog_hdl);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_Exit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	AFW_APP_DATA_HDL_T *p_data
) {
	P();

	L("[E3 HS I]: %s\n", "APP_Exit()");
	L("[E3 HS I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[E3 HS I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[E3 HS I]:  p_data=" PRI_ADDR "\n", (ADDR) p_data);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL void APP_HandleEvent(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	const AFW_APP_INSTANCE_ID_T app_id,
	const AFW_APP_REGISTRY_ID_T reg_id
) {
	P();

	L("[E3 HS I]: %s\n", "APP_HandleEvent()");
	L("[E3 HS I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[E3 HS I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[E3 HS I]:  app_id=0x%08X\n", app_id);
	L("[E3 HS I]:  reg_id=0x%08X\n", reg_id);
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_HandleUITokenGranted(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	L("[E3 HS I]: %s\n", "APP_HandleUITokenGranted()");
	L("[E3 HS I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[E3 HS I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T APP_HandleConsumeEvAndExit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	L("[E3 HS I]: %s\n", "APP_HandleConsumeEvAndExit()");
	L("[E3 HS I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[E3 HS I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL SYN_RETURN_STATUS_T UIS_MakeContentFromString(
	UIS_FORMAT_STRING_T *format_string,
	UIS_CONTENT_T *buffer,
	...
) {
	P();

	L("[E3 HS I]: %s\n", "UIS_MakeContentFromString()");
	L("[E3 HS I]:  format_string=" PRI_ADDR "\n", (ADDR) format_string);
	L("[E3 HS I]:  format_string (string)=%s\n", format_string);
	L("[E3 HS I]:  buffer=" PRI_ADDR "\n", (ADDR) buffer);

	L("[E3 HS I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_EXTERNAL UIS_DIALOG_HANDLE_T UIS_CreateViewer(
	UIS_APP_ENV_T *app_env,
	UIS_CONTENT_T *contents,
	UIS_ACTION_LIST_T *action_list
) {
	P();

	L("[E3 HS I]: %s\n", "UIS_CreateViewer()");
	L("[E3 HS I]:  app_env=" PRI_ADDR "\n", (ADDR) app_env);
	L("[E3 HS I]:  contents=" PRI_ADDR "\n", (ADDR) contents);
	L("[E3 HS I]:  action_list=" PRI_ADDR "\n", (ADDR) action_list);

	L("[E3 HS I]:  ret=%d\n", !(UIS_NULL_HANDLE));
	return !(UIS_NULL_HANDLE);
}

EP3_EXTERNAL DL_FS_SIZE_T DL_FsSGetFileSize(
	const WCHAR *file_uri,
	const DL_FS_OWNER_T owner_id
) {
	P();

	L("[E3 HS I]: %s\n", "DL_FsSGetFileSize()");
	L("[E3 HS I]:  file_uri=" PRI_ADDR "\n", (ADDR) file_uri);
	LU("[E3 HS I]:  file_uri (string)=%s\n", file_uri);
	L("[E3 HS I]:  owner_id=0x%02X\n", owner_id);

	char file_path[DL_FS_MAX_URI_NAME_LENGTH] = { ASCII_NULL };
	PORTABLE_u_utoa(file_uri, file_path);

	FILE *fp = fopen(file_path, "rb");
	if (fp == NULL) {
		return (DL_FS_SIZE_T) 0UL;
	}

	if (fseek(fp, 0, SEEK_END) != 0) {
		fclose(fp);
		return (DL_FS_SIZE_T) 0UL;
	}

	const long size = ftell(fp);
	fclose(fp);

	L("[E3 HS I]:  ret=%d\n", size);
	return (DL_FS_SIZE_T) size;
}

// TODO: Rework stubs like add EP3_EXTERNAL etc.
// TODO: UNTESTED!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

void EP3_API_Logger(const char *format, ...) {
	if (EMPTY_STR(format)) {
		return;
	}

	va_list args;
	va_start(args, format);

	char buffer[LOG_BUFFER_SIZE];
	PORTABLE_TINY_vsnprintf(buffer, LOG_BUFFER_SIZE, format, args);
	// vsnprintf(buffer, LOG_BUFFER_SIZE, format, args);
	buffer[LOG_BUFFER_SIZE - 1] = ASCII_NULL;

	va_end(args);

	fprintf(stderr, "%s", buffer);
}

void EP3_API_Logger_Unicode(const char *format, const WCHAR *message) {
	char buffer[LOG_BUFFER_SIZE];
	PORTABLE_u_utoa(message, buffer);
	EP3_API_Logger(format, buffer);
}

void *suAllocMem(SU_SIZE buffer_size, SU_RET_STATUS *error_ptr) {
	void *buffer = malloc(buffer_size);
	if (buffer == NULL) {
		*error_ptr = SU_EFULL;
	} else {
		*error_ptr = SU_OK;
	}
	return buffer;
}

void suFreeMem(void *buffer_ptr) {
	free(buffer_ptr);
}

void suRegisterName(const char *name, UINT32 handle, SU_RET_STATUS *err) {
	UNUSED(name);
	UNUSED(handle);

	*err = SU_OK;
}

UINT32 suFindName(const char *name, SU_TIME timeout, SU_RET_STATUS *err) {
	UNUSED(name);
	UNUSED(timeout);

	*err = SU_OK;

	return 0x00000000;
}

#define MAX_GLOBAL_FILES                                   (64)

static FILE *g_files[MAX_GLOBAL_FILES];
static DL_FS_HANDLE_T g_files_cursor = 0x0000;

DL_FS_HANDLE_T DL_FsOpenFile(const WCHAR *file_uri, const DL_FS_OPEN_MODE_T open_mode, const DL_FS_OWNER_T owner_id) {
	UNUSED(owner_id);

	char uri[DL_FS_MAX_URI_NAME_LENGTH];
	PORTABLE_u_utoa(file_uri, uri);

	const char *mode;

	switch (open_mode) {
		default:
		case DL_FS_READ_MODE:
			mode = "rb"; break;
		case DL_FS_WRITE_MODE:
			mode = "wb"; break;
		case DL_FS_WRITE_EXIST_MODE:
			mode = "wbx"; break;
		case DL_FS_APPEND_MODE:
			mode = "ab"; break;
		case DL_FS_READ_PLUS_MODE:
			mode = "r+b"; break;
		case DL_FS_WRITE_PLUS_MODE:
			mode = "w+b"; break;
		case DL_FS_WRITE_EXIST_PLUS_MODE:
			mode = "w+bx"; break;
		case DL_FS_APPEND_PLUS_MODE:
			mode = "a+b"; break;
	}

	FILE *fp = fopen(uri, mode);
	if (fp == NULL) {
		return DL_FS_HANDLE_INVALID;
	}

	g_files_cursor++;
	if (g_files_cursor >= MAX_GLOBAL_FILES) {
		g_files_cursor = 0x0000;
	}

	g_files[g_files_cursor] = fp;

	return g_files_cursor;
}

DL_FS_RESULT_T DL_FsCloseFile(const DL_FS_HANDLE_T file_handle) {
	if (g_files[g_files_cursor]) {
		if (!fclose(g_files[file_handle])) {
			return DL_FS_RESULT_FAIL;
		}
		g_files[file_handle] = NULL;
	}
	return DL_FS_RESULT_SUCCESS;
}

DL_FS_RESULT_T DL_FsReadFile(
	void *                             buffer,
	DL_FS_SIZE_T                       element_size,
	DL_FS_COUNT_T                      count,
	DL_FS_HANDLE_T                     file_handle,
	DL_FS_COUNT_T *                    elements_read
) {
	const size_t elements = fread(buffer, element_size, count, g_files[file_handle]);
	if (elements != count) {
		*elements_read = 0x00000000;
		return DL_FS_RESULT_FAIL;
	}

	*elements_read = elements;
	return DL_FS_RESULT_SUCCESS;
}
