#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_SUAPI.h>
#include <P2K_DL_File_System.h>
#include <P2K_UIS_Ustring_Portable.h>
#include <P2K_Application.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Logger.h>
#include <P2K_EP3_Task_Reactor.h>
#include <P2K_EP3_Viewer.h>
#include <P2K_EP3_CFG_Config.h>
#include <P2K_EP3_Env_Vars.h>
#include <P2K_EP3_Events.h>
#include <P2K_EP3_DEF_Library.h>
#include <P2K_EP3_Exec_Manager.h>
#include <P2K_EP3_ELF_SO_Loader.h>

#define DL_FS_MOCK_MAX_FILES                               (64)

static FILE *g_dl_fs_mock_file_slots[DL_FS_MOCK_MAX_FILES] = { 0 };

static BASE_GLOBAL_T *g_bsg = NULL;

// TODO: Should be same with ELF_Entry_Main_Register thing.
EP3_INTERNAL const BASE_GLOBAL_T *BSG_Base_Global_Host(const BOOL free_it) {
	P();

	L("[EP3 HST I]: %s\n", "BSG_Base_Global_Host()");
	L("[EP3 HST I]:  free_it=%d\n", (INT32) free_it);

	if (IS_NULL(g_bsg)) {
		P();
		BSG_Base_Global_Init(&g_bsg);
		CFG_General_Init(&g_bsg->cfg, EP3_ELF_LDR_CFG_NAME);
		ENV_Vars_Init(&g_bsg->env, g_bsg->cfg->max_env);
		EVT_Base_Init(&g_bsg->evb);
		DEF_LIB_Init(&g_bsg->def, g_bsg->cfg->max_def, EP3_ELF_DEF_NAME);
		ECM_Exec_Init(&g_bsg->ecm, g_bsg->cfg->max_exe);
		ELF_ESO_Init(&g_bsg->eso, g_bsg->cfg->max_exe);
	} else {
		P();
		if (free_it) {
			P();
			free(g_bsg->eso->libs);
			free(g_bsg->eso);
			free(g_bsg->ecm->arr);
			free(g_bsg->ecm);
			free(g_bsg->def->lib);
			free(g_bsg->def);
			free(g_bsg->evb);
			free(g_bsg->env->vars);
			free(g_bsg->env);
			free(g_bsg->cfg->autorun);
			free(g_bsg->cfg->libpath);
			free(g_bsg->cfg);
			free(g_bsg);
			g_bsg = NULL;
		}
	}
	return g_bsg;
}

EP3_FIRMWARE void *suAllocMem(
	const SU_SIZE buffer_size,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suAllocMem()");
	L("[EP3 HST I]:  buffer_size=%d\n", buffer_size);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	void *buffer = malloc(buffer_size);
	if (IS_NULL(buffer)) {
		*err = SU_EFULL;
	} else {
		*err = SU_OK;
	}
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) buffer);
	return buffer;
}

EP3_FIRMWARE void suFreeMem(
	void *buffer_ptr
) {
	P();

	L("[EP3 HST I]: %s\n", "suFreeMem()");
	L("[EP3 HST I]:  buffer_ptr=" PRI_ADDR "\n", (ADDR) buffer_ptr);

	free(buffer_ptr);
}

EP3_FIRMWARE SU_QUEUE_HANDLE suCreateQueue(
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suCreateQueue()");
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	static SU_QUEUE_HANDLE queue_handle = (SU_QUEUE_HANDLE) ((ADDR) 0x10000000UL);

	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) queue_handle);
	return queue_handle;
}

EP3_FIRMWARE SU_PORT_HANDLE suCreatePortFromQueue(
	SU_QUEUE_HANDLE qhandle,
	const UINT16 portid,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suCreatePortFromQueue()");
	L("[EP3 HST I]:  qhandle=" PRI_ADDR "\n", (ADDR) qhandle);
	L("[EP3 HST I]:  portid=0x%04X\n", portid);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	static SU_PORT_HANDLE port_handle = (SU_PORT_HANDLE) ((ADDR) 0x10000000UL);
	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) port_handle);
	return port_handle;
}

EP3_FIRMWARE void suRegisterName(
	const char *name,
	const UINT32 handle,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suRegisterName()");
	L("[EP3 HST I]:  name=%s\n", name);
	L("[EP3 HST I]:  handle=0x%08X\n", handle);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);
}

EP3_FIRMWARE UINT32 suFindName(
	const char *name,
	const SU_TIME timeout,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suFindName()");
	L("[EP3 HST I]:  name=%s\n", name);
	L("[EP3 HST I]:  timeout=0x%08X\n", timeout);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	UINT32 ret_addr = 0x00000000UL;
	if (IS_ZERO(PORTABLE_strncmp(name, BSG_STRUCT_NAME, strlen(BSG_STRUCT_NAME)))) {
		P();
		ret_addr = (UINT32) g_bsg;
	}

	L("[EP3 HST I]:  ret=0x%08X\n", (UINT32) ret_addr);
	return ret_addr;
}

EP3_FIRMWARE void *suCreateMessage(
	const UINT32 size,
	const UINT32 type,
	SU_PORT_HANDLE replyport,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suCreateMessage()");
	L("[EP3 HST I]:  size=%d\n", size);
	L("[EP3 HST I]:  type=%d\n", type);
	L("[EP3 HST I]:  replyport=" PRI_ADDR "\n", (ADDR) replyport);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	void *buffer = malloc(size);
	if (IS_NULL(buffer)) {
		*err = SU_EFULL;
	} else {
		*err = SU_OK;
	}
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) buffer);
	return buffer;
}

EP3_FIRMWARE void suDeleteMessage(
	void *message,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suDeleteMessage()");
	L("[EP3 HST I]:  message=" PRI_ADDR "\n", (ADDR) message);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	free(message);
}

EP3_FIRMWARE void suSendMessage(
	void *message,
	SU_PORT_HANDLE phandle,
	SU_RET_STATUS *err
) {
	P();

	L("[EP3 HST I]: %s\n", "suSendMessage()");
	L("[EP3 HST I]:  message=" PRI_ADDR "\n", (ADDR) message);
	L("[EP3 HST I]:  phandle=" PRI_ADDR "\n", (ADDR) phandle);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);
}

EP3_FIRMWARE void *suReceiveMessageFromQueue(
	SU_QUEUE_HANDLE qhandle,
	const SU_TIME timeout,
	SU_RET_STATUS *err
) {
	L("[EP3 HST I]: %s\n", "suReceiveMessageFromQueue()");
	L("[EP3 HST I]:  qhandle=" PRI_ADDR "\n", (ADDR) qhandle);
	L("[EP3 HST I]:  timeout=%d\n", timeout);
	L("[EP3 HST I]:  err=" PRI_ADDR "\n", (ADDR) err);

	*err = SU_OK;
	L("[EP3 HST I]:  *err=0x%08X\n", *err);

	TASK_REACTOR_MSG_T *message =
		(TASK_REACTOR_MSG_T *) suCreateMessage(
			sizeof(TASK_REACTOR_MSG_T), TASK_REACTOR_MSG_TYPE_GENERAL, NULL, err
		);

	message->func_addr = (ADDR) 0x20000000UL;
	message->args_addr = (ADDR) 0x30000000UL;

	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) message);
	return message;
}

EP3_FIRMWARE DL_FS_SIZE_T DL_FsSGetFileSize(
	const WCHAR *file_uri,
	const DL_FS_OWNER_T owner_id
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsSGetFileSize()");
	L("[EP3 HST I]:  file_uri=" PRI_ADDR "\n", (ADDR) file_uri);
	LU("[EP3 HST I]:  file_uri (string)=%s\n", file_uri);
	L("[EP3 HST I]:  owner_id=0x%02X\n", owner_id);

	char file_path[DL_FS_MAX_URI_NAME_LENGTH] = { ASCII_NULL };
	PORTABLE_u_utoa(file_uri, file_path);

	FILE *fp = fopen(file_path, "rb");
	if (IS_NULL(fp)) {
		P();
		return (DL_FS_SIZE_T) 0UL;
	}

	if (IS_NOT_ZERO(fseek(fp, 0, SEEK_END))) {
		P();
		fclose(fp);
		return (DL_FS_SIZE_T) 0UL;
	}

	const long size = ftell(fp);
	fclose(fp);

	L("[EP3 HST I]:  ret=%d\n", size);
	return (DL_FS_SIZE_T) size;
}

EP3_FIRMWARE DL_FS_HANDLE_T DL_FsOpenFile(
	const WCHAR *file_uri,
	const DL_FS_OPEN_MODE_T open_mode,
	const DL_FS_OWNER_T owner_id
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsOpenFile()");
	LU("[EP3 HST I]: file_uri=%s\n", file_uri);
	L("[EP3 HST I]:  open_mode=0x%02X\n", open_mode);
	L("[EP3 HST I]:  owner_id=0x%02X\n", owner_id);

	if (IS_EMPTY_STR(file_uri)) {
		P();
		return DL_FS_HANDLE_INVALID;
	}

	char uri[DL_FS_MAX_URI_NAME_LENGTH];
	PORTABLE_u_utoa(file_uri, uri);

	const char *mode;
	switch (open_mode) {
		default:
		case DL_FS_READ_MODE:             mode = "rb";   break;
		case DL_FS_WRITE_MODE:            mode = "wb";   break;
		case DL_FS_WRITE_EXIST_MODE:      mode = "wbx";  break;
		case DL_FS_APPEND_MODE:           mode = "ab";   break;
		case DL_FS_READ_PLUS_MODE:        mode = "r+b";  break;
		case DL_FS_WRITE_PLUS_MODE:       mode = "w+b";  break;
		case DL_FS_WRITE_EXIST_PLUS_MODE: mode = "w+bx"; break;
		case DL_FS_APPEND_PLUS_MODE:      mode = "a+b";  break;
	}

	FILE *fp = fopen(uri, mode);
	if (IS_NULL(fp)) {
		P();
		return DL_FS_HANDLE_INVALID;
	}

	DL_FS_HANDLE_T handle = DL_FS_HANDLE_INVALID;
	for (UINT16 i = 0; i < DL_FS_MOCK_MAX_FILES; ++i) {
		if (IS_NULL(g_dl_fs_mock_file_slots[i])) {
			g_dl_fs_mock_file_slots[i] = fp;
			handle = (DL_FS_HANDLE_T) i;
			break;
		}
	}

	if (handle == DL_FS_HANDLE_INVALID) {
		P();
		fclose(fp);
		return DL_FS_HANDLE_INVALID;
	}

	L("[EP3 HST I]:  ret=0x%04X\n", handle);
	return handle;
}

EP3_FIRMWARE DL_FS_RESULT_T DL_FsCloseFile(
	const DL_FS_HANDLE_T file_handle
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsCloseFile()");
	L("[EP3 HST I]:  file_handle=0x%04X\n", file_handle);

	if (file_handle == DL_FS_HANDLE_INVALID || file_handle >= DL_FS_MOCK_MAX_FILES) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	FILE *fp = g_dl_fs_mock_file_slots[file_handle];
	if (IS_NULL(fp)) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	const int rc = fclose(fp);
	g_dl_fs_mock_file_slots[file_handle] = NULL;

	const DL_FS_RESULT_T fs_result = IS_ZERO(rc) ? DL_FS_RESULT_SUCCESS : DL_FS_RESULT_FAIL;

	L("[EP3 HST I]:  ret=0x%08X\n", fs_result);
	return fs_result;
}

EP3_FIRMWARE DL_FS_RESULT_T DL_FsReadFile(
	void *buffer,
	const DL_FS_SIZE_T element_size,
	const DL_FS_COUNT_T count,
	const DL_FS_HANDLE_T file_handle,
	DL_FS_COUNT_T *elements_read
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsReadFile()");
	L("[EP3 HST I]:  buffer=" PRI_ADDR "\n", (ADDR) buffer);
	L("[EP3 HST I]:  element_size=%d\n", element_size);
	L("[EP3 HST I]:  count=%d\n", count);
	L("[EP3 HST I]:  file_handle=0x%04X\n", file_handle);
	L("[EP3 HST I]:  elements_read=" PRI_ADDR "\n", (ADDR) elements_read);

	if (IS_NULL(buffer) || IS_NULL(elements_read) || IS_ZERO(element_size) || IS_ZERO(count)) {
		P();
		return DL_FS_RESULT_FAIL;
	}
	if (file_handle == DL_FS_HANDLE_INVALID || file_handle >= DL_FS_MOCK_MAX_FILES) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	*elements_read = 0;

	FILE *fp = g_dl_fs_mock_file_slots[file_handle];
	if (IS_NULL(fp)) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	const size_t read_count = fread(buffer, (size_t) element_size, (size_t) count, fp);
	*elements_read = (DL_FS_COUNT_T) read_count;
	if (IS_NOT_ZERO(ferror(fp))) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	L("[EP3 HST I]:  ret=0x%08X\n", DL_FS_RESULT_SUCCESS);
	return DL_FS_RESULT_SUCCESS;
}

EP3_FIRMWARE DL_FS_RESULT_T DL_FsSeekFile(
	const DL_FS_HANDLE_T file_handle,
	const DL_FS_SEEK_OFFSET_T offset,
	const DL_FS_SEEK_FROM_T seek_from
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsSeekFile()");
	L("[EP3 HST I]:  file_handle=0x%04X\n", file_handle);
	L("[EP3 HST I]:  offset=0x%08X\n", offset);
	L("[EP3 HST I]:  seek_from=0x%02X\n", seek_from);

	if (file_handle == DL_FS_HANDLE_INVALID || file_handle >= DL_FS_MOCK_MAX_FILES) {
		P();
		return DL_FS_RESULT_FAIL;
	}
	if (seek_from > DL_FS_SEEK_END) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	FILE *fp = g_dl_fs_mock_file_slots[file_handle];
	if (IS_NULL(fp)) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	int seek;
	switch (seek_from) {
		default:
		case DL_FS_SEEK_SET: seek = SEEK_SET; break;
		case DL_FS_SEEK_CUR: seek = SEEK_CUR; break;
		case DL_FS_SEEK_END: seek = SEEK_END; break;
	}

	const int seek_result = fseek(fp, offset, seek);
	if (IS_NOT_ZERO(ferror(fp))) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	const DL_FS_RESULT_T fs_result = IS_ZERO(seek_result) ? DL_FS_RESULT_SUCCESS : DL_FS_RESULT_FAIL;

	L("[EP3 HST I]:  ret=0x%08X\n", fs_result);
	return fs_result;
}

EP3_FIRMWARE DL_FS_RESULT_T DL_FsWriteFile(
	void *buffer,
	const DL_FS_SIZE_T element_size,
	const DL_FS_COUNT_T count,
	const DL_FS_HANDLE_T file_handle,
	DL_FS_COUNT_T *elements_written
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsWriteFile()");
	L("[EP3 HST I]:  buffer=" PRI_ADDR "\n", (ADDR) buffer);
	L("[EP3 HST I]:  element_size=%d\n", element_size);
	L("[EP3 HST I]:  count=%d\n", count);
	L("[EP3 HST I]:  file_handle=0x%04X\n", file_handle);
	L("[EP3 HST I]:  elements_written=" PRI_ADDR "\n", (ADDR) elements_written);

	if (IS_NULL(buffer) || IS_NULL(elements_written) || IS_ZERO(element_size) || IS_ZERO(count)) {
		P();
		return DL_FS_RESULT_FAIL;
	}
	if (file_handle == DL_FS_HANDLE_INVALID || file_handle >= DL_FS_MOCK_MAX_FILES) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	*elements_written = 0;

	FILE *fp = g_dl_fs_mock_file_slots[file_handle];
	if (IS_NULL(fp)) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	const size_t written_count = fwrite(buffer, (size_t) element_size, (size_t) count, fp);
	*elements_written = (DL_FS_COUNT_T) written_count;
	if (IS_NOT_ZERO(ferror(fp))) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	L("[EP3 HST I]:  ret=0x%08X\n", DL_FS_RESULT_SUCCESS);
	return DL_FS_RESULT_SUCCESS;
}

EP3_FIRMWARE DL_FS_RESULT_T DL_FsDeleteFile(
	const WCHAR *file_uri,
	const DL_FS_OWNER_T owner_id
) {
	P();

	L("[EP3 HST I]: %s\n", "DL_FsDeleteFile()");
	LU("[EP3 HST I]: file_uri=%s\n", file_uri);
	L("[EP3 HST I]:  owner_id=0x%02X\n", owner_id);

	if (IS_EMPTY_STR(file_uri)) {
		P();
		return DL_FS_RESULT_FAIL;
	}

	char uri[DL_FS_MAX_URI_NAME_LENGTH];
	PORTABLE_u_utoa(file_uri, uri);

	const int remove_result = remove(uri);
	const DL_FS_RESULT_T fs_result = IS_ZERO(remove_result) ? DL_FS_RESULT_SUCCESS : DL_FS_RESULT_FAIL;

	L("[EP3 HST I]:  ret=0x%08X\n", fs_result);
	return fs_result;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T AFW_InquireRoutingStackByRegId(
	const AFW_APP_REGISTRY_ID_T reg_id
) {
	P();

	L("[EP3 HST I]: %s\n", "AFW_InquireRoutingStackByRegId()");
	L("[EP3 HST I]:  reg_id=0x%04X\n", reg_id);

	L("[EP3 HST I]:  ret=%d\n", SYN_FAIL);
	return SYN_FAIL;
}

EP3_FIRMWARE AFW_EVENT_T *AFW_GetEv(
	AFW_EVENT_GROUP_T *evg
) {
	P();

	L("[EP3 HST I]: %s\n", "AFW_GetEv()");
	L("[EP3 HST I]:  evg=" PRI_ADDR "\n", (ADDR) evg);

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

	ev.ev_code = VIEWER_STARTUP_EVENT;
	ev.ev_bsize = VIEWER_TITLE_MAX_LENGTH + VIEWER_MESSAGE_MAX_LENGTH;
	ev.ev_auxd = (AFW_EV_BUF_T *) &data;
	L("[EP3 HST I]:  ev.ev_code=0x%08X\n", ev.ev_code);
	L("[EP3 HST I]:  ev.ev_bsize=%d\n", ev.ev_bsize);
	L("[EP3 HST I]:  ev.ev_auxd=" PRI_ADDR "\n", (ADDR) ev.ev_auxd);
	L("[EP3 HST I]:  ev.ev_auxd (title)=%s\n", (const char *) ev.ev_auxd);
	L("[EP3 HST I]:  ev.ev_auxd (message)=%s\n", ((const char *) ev.ev_auxd) + VIEWER_TITLE_MAX_LENGTH);

	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) &ev);
	return &ev;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T AFW_CreateInternalQueuedEvPriv(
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
	L("[EP3 HST I]: %s\n", "AFW_CreateInternalQueuedEvPriv()");
	L("[EP3 HST I]:  ev_code=0x%08X\n", ev_code);
	L("[EP3 HST I]:  ev_seqn=0x%08X\n", ev_seqn);
	L("[EP3 HST I]:  ev_rtid=0x%08X\n", ev_rtid);
	L("[EP3 HST I]:  ev_catg=0x%02X\n", ev_catg);
	L("[EP3 HST I]:  log_id=0x%08X\n", log_id);
	L("[EP3 HST I]:  ev_data=" PRI_ADDR "\n", (ADDR) ev_data);
	L("[EP3 HST I]:  ev_bflag=0x%02X\n", ev_bflag);
	L("[EP3 HST I]:  ev_bsize=0x%04X\n", ev_bsize);
	L("[EP3 HST I]:  ev_auxd=" PRI_ADDR "\n", (ADDR) ev_auxd);
	L("[EP3 HST I]:  svc_type=0x%02X\n", svc_type);

	if (ev_bflag == AFW_BUF_FLAG_CONSUME) {
		/* Some free memory logic there. */
		memset(ev_auxd, 0, ev_bsize);
	}

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_Register(
	const APP_EVENT_REG_T event_reg_table[],
	const UINT8 number_of_events,
	const APP_STATE_TRANSIT_T *p_state_trans_table,
	const APP_STATE_T max_states,
	const AFW_START_APP_FUNCTION_T p_startup_function
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_Register()");
	L("[EP3 HST I]:  event_reg_table=" PRI_ADDR "\n", (ADDR) event_reg_table);
	L("[EP3 HST I]:  number_of_events=%d\n", number_of_events);
	L("[EP3 HST I]:  p_state_trans_table=" PRI_ADDR "\n", (ADDR) p_state_trans_table);
	L("[EP3 HST I]:  max_states=%d\n", max_states);
	L("[EP3 HST I]:  p_startup_function=" PRI_ADDR "\n", (ADDR) p_startup_function);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE APP_INSTANCE_DATA_T *APP_InitAppData(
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

	L("[EP3 HST I]: %s\n", "APP_InitAppData()");
	L("[EP3 HST I]:  handle_event_function=" PRI_ADDR "\n", (ADDR) handle_event_function);
	L("[EP3 HST I]:  app_data_size=0x%08X\n", app_data_size);
	L("[EP3 HST I]:  reg_id=0x%04X\n", reg_id);
	L("[EP3 HST I]:  history_size=0x%08X\n", history_size);
	L("[EP3 HST I]:  max_state_levels=0x%04X\n", max_state_levels);
	L("[EP3 HST I]:  token_priority=0x%08X\n", token_priority);
	L("[EP3 HST I]:  centricity=0x%02X\n", centricity);
	L("[EP3 HST I]:  routing_stack=0x%02X\n", routing_stack);
	L("[EP3 HST I]:  stack_priority=0x%02X\n", stack_priority);

	static APP_INSTANCE_DATA_T appd = { 0 };

	L("[EP3 HST I]:  ret=" PRI_ADDR "\n", (ADDR) &appd);
	return &appd;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_Start(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	const APP_STATE_T init_state,
	const APP_STATE_TRANSIT_T *p_state_trans_table,
	APP_HANDLER_FUNC_T *exit_app_function,
	const char *p_app_name,
	const APP_STATE_NAME_TABLE_T *p_state_name_table
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_Start()");
	L("[EP3 HST I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[EP3 HST I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[EP3 HST I]:  init_state=0x%02X\n", init_state);
	L("[EP3 HST I]:  p_state_trans_table=" PRI_ADDR "\n", (ADDR) p_state_trans_table);
	L("[EP3 HST I]:  exit_app_function=" PRI_ADDR "\n", (ADDR) exit_app_function);
	L("[EP3 HST I]:  p_app_name=%s\n", p_app_name);
	L("[EP3 HST I]:  p_state_name_table=" PRI_ADDR "\n", (ADDR) p_state_name_table);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_HandleFailedAppStart(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	AFW_APP_DATA_HDL_T *p_data
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_HandleFailedAppStart()");
	L("[EP3 HST I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[EP3 HST I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[EP3 HST I]:  p_data=" PRI_ADDR "\n", (ADDR) p_data);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_UtilUISDialogDelete(
	UIS_DIALOG_HANDLE_T *p_dialog_hdl
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_UtilUISDialogDelete()");
	L("[EP3 HST I]:  p_dialog_hdl=" PRI_ADDR "\n", (ADDR) p_dialog_hdl);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_Exit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	AFW_APP_DATA_HDL_T *p_data
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_Exit()");
	L("[EP3 HST I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[EP3 HST I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[EP3 HST I]:  p_data=" PRI_ADDR "\n", (ADDR) p_data);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE void APP_HandleEvent(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd,
	const AFW_APP_INSTANCE_ID_T app_id,
	const AFW_APP_REGISTRY_ID_T reg_id
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_HandleEvent()");
	L("[EP3 HST I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[EP3 HST I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);
	L("[EP3 HST I]:  app_id=0x%08X\n", app_id);
	L("[EP3 HST I]:  reg_id=0x%08X\n", reg_id);
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_HandleUITokenGranted(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_HandleUITokenGranted()");
	L("[EP3 HST I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[EP3 HST I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T APP_HandleConsumeEvAndExit(
	AFW_EVENT_GROUP_T *p_evg,
	APP_INSTANCE_DATA_T *p_apd
) {
	P();

	L("[EP3 HST I]: %s\n", "APP_HandleConsumeEvAndExit()");
	L("[EP3 HST I]:  p_evg=" PRI_ADDR "\n", (ADDR) p_evg);
	L("[EP3 HST I]:  p_apd=" PRI_ADDR "\n", (ADDR) p_apd);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE SYN_RETURN_STATUS_T UIS_MakeContentFromString(
	UIS_FORMAT_STRING_T *format_string,
	UIS_CONTENT_T *buffer,
	...
) {
	P();

	L("[EP3 HST I]: %s\n", "UIS_MakeContentFromString()");
	L("[EP3 HST I]:  format_string=" PRI_ADDR "\n", (ADDR) format_string);
	L("[EP3 HST I]:  format_string (string)=%s\n", format_string);
	L("[EP3 HST I]:  buffer=" PRI_ADDR "\n", (ADDR) buffer);

	L("[EP3 HST I]:  ret=%d\n", SYN_SUCCESS);
	return SYN_SUCCESS;
}

EP3_FIRMWARE UIS_DIALOG_HANDLE_T UIS_CreateViewer(
	UIS_APP_ENV_T *app_env,
	UIS_CONTENT_T *contents,
	UIS_ACTION_LIST_T *action_list
) {
	P();

	L("[EP3 HST I]: %s\n", "UIS_CreateViewer()");
	L("[EP3 HST I]:  app_env=" PRI_ADDR "\n", (ADDR) app_env);
	L("[EP3 HST I]:  contents=" PRI_ADDR "\n", (ADDR) contents);
	L("[EP3 HST I]:  action_list=" PRI_ADDR "\n", (ADDR) action_list);

	L("[EP3 HST I]:  ret=%d\n", !(UIS_NULL_HANDLE));
	return !(UIS_NULL_HANDLE);
}

EP3_FIRMWARE void APP_CALC_MainRegister(void) {
	P();

	L("[EP3 HST I]: %s\n", "APP_CALC_MainRegister()");
}
