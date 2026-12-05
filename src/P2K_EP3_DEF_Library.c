#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_SUAPI.h>
#include <P2K_Hash_Portable.h>
#include <P2K_DL_File_System.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_PFW_Version.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_Text_Portable.h>
#include <P2K_EP3_DEF_Library.h>
#include <P2K_EP3_Memory.h>

EP3_INTERNAL EP3_STATUS_T Check_PFW(const char *p) {
	const INT32 pfw_len = PORTABLE_Line_Length(p + DEF_LIB_HEADER_VALUE_OFFSET);
	if ((pfw_len <= 0) || (pfw_len >= DEF_LIB_HEADER_VALUE_PFW_MAX_LEN)) {
		return RESULT_DEF_FAIL_WRONG_LENGTH;
	}

	char pfw_str[DEF_LIB_HEADER_VALUE_PFW_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(pfw_str, p + DEF_LIB_HEADER_VALUE_OFFSET, pfw_len);
	const char *p_sep = PORTABLE_strchr(pfw_str, '_');
	if (IS_NULL(p_sep)) {
		return RESULT_DEF_FAIL_SEPARATOR_NOT_FOUND;
	}
	const UINT32 o_sep = (UINT32) (p_sep - pfw_str);
	if (IS_ZERO(o_sep)) {
		return RESULT_DEF_FAIL_SEPARATOR_AT_START;
	}
	pfw_str[o_sep] = ASCII_NULL;
	pfw_str[pfw_len] = ASCII_NULL;

	const char *EP3_phone_str = EP3_API_Get_Phone();
	if (IS_NOT_ZERO(PORTABLE_strncmp(pfw_str, EP3_phone_str, o_sep))) {
		L("[EP3 DEF E]: Wrong Phone! '%s' != '%s'\n", pfw_str, EP3_phone_str);
		return RESULT_DEF_FAIL_WRONG_PHONE;
	}

	const char *EP3_firmware_str = EP3_API_Get_Firmware();
	if (IS_NOT_ZERO(PORTABLE_strncmp(pfw_str + (o_sep + 1), EP3_firmware_str, pfw_len - (o_sep + 1)))) {
		L("[EP3 DEF E]: Wrong Firmware! '%s' != '%s'\n", pfw_str + (o_sep + 1), EP3_firmware_str);
		return RESULT_DEF_FAIL_WRONG_FIRMWARE;
	}

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T Check_VER(const char *p) {
	const INT32 ver_len = PORTABLE_Line_Length(p + DEF_LIB_HEADER_VALUE_OFFSET);
	if ((ver_len <= 0) || (ver_len >= DEF_LIB_HEADER_VALUE_VER_MAX_LEN)) {
		return RESULT_DEF_FAIL_WRONG_LENGTH;
	}

	char ver_str[DEF_LIB_HEADER_VALUE_VER_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(ver_str, p + DEF_LIB_HEADER_VALUE_OFFSET, ver_len);
	const char *p_sep = PORTABLE_strchr(ver_str, '_');
	if (IS_NULL(p_sep)) {
		return RESULT_DEF_FAIL_SEPARATOR_NOT_FOUND;
	}
	const UINT32 o_sep = (UINT32) (p_sep - ver_str);
	if (IS_ZERO(o_sep)) {
		return RESULT_DEF_FAIL_SEPARATOR_AT_START;
	}
	ver_str[o_sep] = ASCII_NULL;
	ver_str[ver_len] = ASCII_NULL;

	if (IS_NOT_ZERO(PORTABLE_strncmp(ver_str, DEF_LIB_HEADER_VALUE_VER_SLUG, o_sep))) {
		L("[EP3 DEF E]: Wrong Version! '%s' != '%s'\n", ver_str, DEF_LIB_HEADER_VALUE_VER_SLUG);
		return RESULT_DEF_FAIL_WRONG_VERSION;
	}

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T Check_CPU(const char *p) {
	const INT32 cpu_len = PORTABLE_Line_Length(p + DEF_LIB_HEADER_VALUE_OFFSET);
	if ((cpu_len <= 0) || (cpu_len >= DEF_LIB_HEADER_VALUE_CPU_MAX_LEN)) {
		return RESULT_DEF_FAIL_WRONG_LENGTH;
	}

	char cpu_str[DEF_LIB_HEADER_VALUE_CPU_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(cpu_str, p + DEF_LIB_HEADER_VALUE_OFFSET, cpu_len);

	if (IS_ZERO(PORTABLE_strncmp(cpu_str, DEF_LIB_HEADER_VALUE_CPU_NONE, cpu_len))) {
		L("[EP3 DEF E]: Wrong CPU! cpu_str=%s\n", DEF_LIB_HEADER_VALUE_CPU_NONE);
		return RESULT_DEF_FAIL_WRONG_CPU;
	}

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T Parse_Symbol(DEF_LIB_SYM_T *sym, const char *p) {
	if (IS_NULL(sym)) {
		return RESULT_DEF_FAIL_NULL_ARG;
	}
	const INT32 line_len = PORTABLE_Line_Length(p);
	if ((line_len <= DEF_LIB_CONTENT_NAME_OFFSET) || (line_len >= DEF_LIB_CONTENT_SYM_LINE_MAX_LEN)) {
		return RESULT_DEF_FAIL_WRONG_LENGTH;
	}
	const INT32 sym_len = PORTABLE_Line_Length(p + DEF_LIB_CONTENT_NAME_OFFSET);
	if (sym_len <= 0 || sym_len >= DEF_LIB_CONTENT_SYM_NAME_MAX_LEN) {
		return RESULT_DEF_FAIL_WRONG_LENGTH;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверим строчку на всякий случай, что формат адекватный.
	 * По краям от `DEF_LIB_CONTENT_TYPE_OFFSET` должны быть пробелы.
	 * 0x00000000 T Func_Name
	 */
	if (*(p + (DEF_LIB_CONTENT_TYPE_OFFSET - 1)) != ' ') {
		return RESULT_DEF_FAIL_WRONG_SYMBOL_FORMAT;
	}
	if (*(p + (DEF_LIB_CONTENT_TYPE_OFFSET + 1)) != ' ') {
		return RESULT_DEF_FAIL_WRONG_SYMBOL_FORMAT;
	}

	char sym_str[DEF_LIB_CONTENT_SYM_NAME_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(sym_str, p + DEF_LIB_CONTENT_NAME_OFFSET, sym_len);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Здесь немного понижается точность хеширования констант
	 * с 32-bit до 28-bit. Константы обязательно должны иметь
	 * префикс 0xC0000000 чтобы в библиотеке которая сохранена
	 * в памяти без типов можно было удобно найти константу.
	 */
	sym->hash = FNV1A32(sym_str);
	if (*(p + DEF_LIB_CONTENT_TYPE_OFFSET) == 'C') {
		sym->hash = ((sym->hash & DEF_LIB_CONTENT_CONST_MASK) | DEF_LIB_CONTENT_CONST_BASE);
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Адреса Thumb обязательно должны иметь нечётный адрес.
	 */
	sym->addr = PORTABLE_HEX_To_UINT32(p + DEF_LIB_CONTENT_ADDR_OFFSET);
	if (*(p + DEF_LIB_CONTENT_TYPE_OFFSET) == 'T') {
		sym->addr = sym->addr | 1;
	}

	D("[EP3 DEF I]: Parsed: 0x%08X 0x%08X %s\n", sym->hash, sym->addr, sym_str);

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Init(DEF_LIB_SYM_T *lib, const UINT32 max) {
	if (IS_NULL(lib)) {
		return RESULT_DEF_FAIL_NULL_ARG;
	}
	if ((max <= DEF_LIB_SYMBOL_COUNT_MIN_LIMIT) || (max >= DEF_LIB_SYMBOL_COUNT_MAX_LIMIT)) {
		return RESULT_DEF_FAIL_WRONG_RANGE;
	}
	if (lib[DEF_LIB_SYMBOL_COUNT_MAX_INDEX].hash == DEF_LIB_SYMBOL_COUNT_MAX_HASH) {
		return RESULT_DEF_FAIL_LIBRARY_ALREADY_INITIALIZED;
	}
	if (lib[DEF_LIB_SYMBOL_COUNT_INDEX].hash == DEF_LIB_SYMBOL_COUNT_HASH) {
		return RESULT_DEF_FAIL_LIBRARY_ALREADY_INITIALIZED;
	}

	lib[DEF_LIB_SYMBOL_COUNT_MAX_INDEX].hash = DEF_LIB_SYMBOL_COUNT_MAX_HASH;
	lib[DEF_LIB_SYMBOL_COUNT_MAX_INDEX].addr = max;

	lib[DEF_LIB_SYMBOL_COUNT_INDEX].hash = DEF_LIB_SYMBOL_COUNT_HASH;
	lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr = DEF_LIB_SYMBOL_COUNT_MIN_LIMIT;     /* 2 */

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Count(DEF_LIB_SYM_T *lib) {
	if (lib[DEF_LIB_SYMBOL_COUNT_MAX_INDEX].hash != DEF_LIB_SYMBOL_COUNT_MAX_HASH) {
		return RESULT_DEF_FAIL_LIBRARY_NOT_INITIALIZED;
	}
	if (lib[DEF_LIB_SYMBOL_COUNT_INDEX].hash != DEF_LIB_SYMBOL_COUNT_HASH) {
		return RESULT_DEF_FAIL_LIBRARY_NOT_INITIALIZED;
	}

	UINT32 cnt = 0;
	const UINT32 max = lib[DEF_LIB_SYMBOL_COUNT_MAX_INDEX].addr;
	for (UINT32 i = 0; i < max; ++i) {
		if (lib[i].hash != 0x00000000UL) {
			cnt++;
		}
	}
	lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr = cnt;

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Sort_Check(DEF_LIB_SYM_T *lib) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Нет смысла проверять и сортировать одну запись.
	 *
	 * 0x00000001 0x00000000 DEF_LIB_SYMBOL_COUNT_MAX_INDEX
	 * 0x00000002 0x00000000 DEF_LIB_SYMBOL_COUNT_INDEX
	 * 0xA0000000 0x00000000 SYMBOL 1
	 * 0xB0000000 0x00000000 SYMBOL 2
	 * 0xC0000000 0x00000000 SYMBOL 3
	 */
	const UINT32 cnt = lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr;
	if (cnt < DEF_LIB_SYMBOL_COUNT_TOO_SMALL) {
		return RESULT_DEF_FAIL_LIBRARY_TOO_SMALL;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверять коллизии нужно только на отсортированной вставкой библиотеке.
	 */
	for (UINT32 i = 1; i < cnt; ++i) {
		const DEF_LIB_SYM_T key = lib[i];
		UINT32 j = i;

		while (j > 0 && lib[j - 1].hash > key.hash) {
			lib[j] = lib[j - 1];
			--j;
		}

		lib[j] = key;
	}

	for (UINT32 i = 1; i < cnt; ++i) {
		if (lib[i].hash == lib[i - 1].hash) {
			L("[EP3 DEF E]: Collision at %d: 0x%08X 0x%08X\n", i - 1, lib[i - 1].hash, lib[i - 1].addr);
			return RESULT_DEF_FAIL_COLLISION_FOUND;
		}
	}

	return RESULT_DEF_OK;
}

EP3_INTERNAL INT32 DEF_LIB_Get_Idx(const DEF_LIB_SYM_T *lib, const UINT32 hash) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Ищем индекс заданного хеша используя бинарный поиск.
	 */
	const UINT32 cnt = lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr;
	if (IS_ZERO(cnt)) {
		return -1;
	}

	int low = 0;
	int high = (int) cnt - 1;

	while (low <= high) {
		const int mid = low + (high - low) / 2;

		if (lib[mid].hash == hash) {
			return mid;
		}

		if (lib[mid].hash < hash) {
			low = mid + 1;
		} else {
			high = mid - 1;
		}
	}

	return -1;
}

EP3_INTERNAL UINT32 DEF_LIB_Get(const DEF_LIB_SYM_T *lib, const UINT32 hash, BOOL *found) {
	const int idx = DEF_LIB_Get_Idx(lib, hash);
	if (idx >= 0) {
		*found = TRUE;
		return lib[idx].addr;
	}
	*found = FALSE;
	return 0x00000000;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Add(DEF_LIB_SYM_T *lib, const UINT32 hash, const UINT32 addr) {
	if ((hash == DEF_LIB_SYMBOL_COUNT_MAX_INDEX) || (hash == DEF_LIB_SYMBOL_COUNT_INDEX)) {
		return RESULT_DEF_FAIL_WRONG_ARG;
	}

	const UINT32 max = lib[DEF_LIB_SYMBOL_COUNT_MAX_INDEX].addr;
	const UINT32 cnt = lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr;

	const int idx = DEF_LIB_Get_Idx(lib, hash);
	if (idx >= 0) {
		L("[EP3 DEF W]: Replacing sym at %d: 0x%08X 0x%08X\n", idx, lib[idx].hash, lib[idx].addr);
		lib[idx].addr = addr;
		return RESULT_DEF_OK;
	}

	if (cnt >= max) {
		L("[EP3 DEF E]: Library full: %d\n", cnt);
		return RESULT_DEF_FAIL_LIBRARY_FULL;
	}

	UINT32 pos = 0;
	while (pos < cnt && lib[pos].hash < hash) {
		++pos;
	}

	for (UINT32 i = cnt; i > pos; --i) {
		lib[i] = lib[i - 1];
	}

	lib[pos].hash = hash;
	lib[pos].addr = addr;

	DEF_LIB_Count(lib);

	L("[EP3 DEF I]: Inserted sym %d: 0x%08X 0x%08X\n", pos, lib[pos].hash, lib[pos].addr);

	return RESULT_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Delete(DEF_LIB_SYM_T *lib, const UINT32 hash) {
	if ((hash == DEF_LIB_SYMBOL_COUNT_MAX_INDEX) || (hash == DEF_LIB_SYMBOL_COUNT_INDEX)) {
		return RESULT_DEF_FAIL_WRONG_ARG;
	}
	const int idx = DEF_LIB_Get_Idx(lib, hash);
	if (idx < 0) {
		L("[EP3 DEF E]: Not found: 0x%08X\n", hash);
		return RESULT_DEF_FAIL_SYMBOL_NOT_FOUND;
	}

	const UINT32 cnt = lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr;
	for (UINT32 i = (UINT32) idx; i < cnt - 1; ++i) {
		lib[i] = lib[i + 1];
	}

	lib[cnt - 1].hash = 0x00000000UL;
	lib[cnt - 1].addr = 0x00000000UL;

	DEF_LIB_Count(lib);

	L("[EP3 DEF I]: Deleted %d: 0x%08X 0x%08X\n", idx, lib[idx].hash, lib[idx].addr);

	return RESULT_DEF_OK;
}

EP3_INTERNAL void DEF_LIB_Parse_Symbol_Error(const char *line) {
	char str[DEF_LIB_CONTENT_SYM_LINE_MAX_LEN] = { ASCII_NULL };
	INT32 len = PORTABLE_Line_Length(line);
	if (len > DEF_LIB_CONTENT_SYM_LINE_MAX_LEN) {
		len = DEF_LIB_CONTENT_SYM_LINE_MAX_LEN;
	}
	PORTABLE_strncpy(str, line, len);
	str[len] = ASCII_NULL;
	L("[EP3 DEF E]: Bad symbol at line: '%s'\n", str);
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Parse(DEF_LIB_SYM_T *lib, const char *buf, const UINT32 max) {
	if (IS_NULL(lib)) {
		return RESULT_DEF_FAIL_NULL_ARG;
	}
	if (IS_EMPTY_STR(buf)) {
		return RESULT_DEF_FAIL_EMPTY_STRING;
	}

	EP3_STATUS_T is_pfw_ok = RESULT_DEF_FAIL;
	EP3_STATUS_T is_ver_ok = RESULT_DEF_FAIL;
	EP3_STATUS_T is_cpu_ok = RESULT_DEF_FAIL;

	const char *p = buf;

	const EP3_STATUS_T init_status = DEF_LIB_Init(lib, max);
	if (init_status != RESULT_DEF_OK) {
		if (init_status == RESULT_DEF_FAIL_LIBRARY_ALREADY_INITIALIZED) {
			D("[EP3 DEF I]: %s\n", "Refreshing library...");
		} else {
			return init_status;
		}
	}

	while (*p) {
		const char *pfw_s = "# PFW ";
		const char *ver_s = "# VER ";
		const char *cpu_s = "# CPU ";
		const char *sym_s = "0x";

		if (IS_ZERO(PORTABLE_strncmp(p, pfw_s, DEF_LIB_HEADER_VALUE_OFFSET))) {
			is_pfw_ok = Check_PFW(p);
		} else if (IS_ZERO(PORTABLE_strncmp(p, ver_s, DEF_LIB_HEADER_VALUE_OFFSET))) {
			is_ver_ok = Check_VER(p);
		} else if (IS_ZERO(PORTABLE_strncmp(p, cpu_s, DEF_LIB_HEADER_VALUE_OFFSET))) {
			is_cpu_ok = Check_CPU(p);
		} else if (IS_ZERO(PORTABLE_strncmp(p, sym_s, DEF_LIB_CONTENT_ADDR_OFFSET))) {
			DEF_LIB_SYM_T sym;
			if (Parse_Symbol(&sym, p) != RESULT_DEF_OK) {
				DEF_LIB_Parse_Symbol_Error(p);
				return RESULT_DEF_FAIL_SYMBOL_PARSE_ERROR;
			}
			if (DEF_LIB_Add(lib, sym.hash, sym.addr) != RESULT_DEF_OK) {
				DEF_LIB_Parse_Symbol_Error(p);
				return RESULT_DEF_FAIL_SYMBOL_CANT_ADD;
			}
		}
		PORTABLE_Line_Next(&p);
	}

	if (is_pfw_ok != RESULT_DEF_OK) {
		L("[EP3 DEF E]: %s\n", "Wrong PFW header.");
		return RESULT_DEF_FAIL_WRONG_HEADER_PFW;
	}
	if (is_ver_ok != RESULT_DEF_OK) {
		L("[EP3 DEF E]: %s\n", "Wrong VER header.");
		return RESULT_DEF_FAIL_WRONG_HEADER_VER;
	}
	if (is_cpu_ok != RESULT_DEF_OK) {
		L("[EP3 DEF E]: %s\n", "Wrong CPU header.");
		return RESULT_DEF_FAIL_WRONG_HEADER_CPU;
	}
	if (DEF_LIB_Sort_Check(lib) != RESULT_DEF_OK) {
		return RESULT_DEF_FAIL_SORT_CHECK;
	}

	L("[EP3 DEF I]: Library parsed: %d\n", lib[DEF_LIB_SYMBOL_COUNT_INDEX].addr);

	return RESULT_DEF_OK;
}

// TODO: Move huge things of this to Component?
EP3_INTERNAL EP3_STATUS_T DEF_LIB_Load(DEF_LIB_SYM_T *lib, const UINT16 max_def, const char *file_name) {
	if (IS_NULL(lib)) {
		return RESULT_DEF_FAIL_NULL_ARG;
	}
	if (IS_EMPTY_STR(file_name)) {
		return RESULT_DEF_FAIL_EMPTY_STRING;
	}

	WCHAR file_path[FS_COMPONENT_PATH_MAX] = { UNICODE_NULL };
	if (FS_Find_Component(file_name, file_path) != STATUS_FS_OK) {
		V("[EP3 DEF V]:", "Cannot find '%s' library.\n", file_name);
		return RESULT_DEF_FAIL_LIBRARY_FILE_NOT_FOUND;
	}

	/* Use `DL_FsSGetFileSize()` instead `DL_FsGetFileSize()` to reduce the number of functions. */
	const DL_FS_SIZE_T file_size = DL_FsSGetFileSize(file_path, DL_FS_OWNER_RESERVED);
	if (file_size < FS_FILE_SIZE_TOO_SMALL) {
		V("[EP3 DEF V]:", "Library '%s' too small (%d bytes).\n", file_name, file_size);
		return RESULT_DEF_FAIL_LIBRARY_TOO_SMALL;
	}

	const DL_FS_HANDLE_T file_handle = DL_FsOpenFile(file_path, DL_FS_READ_MODE, DL_FS_OWNER_RESERVED);
	if (file_handle == DL_FS_HANDLE_INVALID) {
		V("[EP3 DEF V]:", "Cannot open '%s' library.\n", file_name);
		return RESULT_DEF_FAIL_LIBRARY_CANT_OPEN;
	}

	/* Add additional 4 bytes to add line ending characters. */
	char *buf = (char *) MEM_Alloc(file_size + 4);
	if (IS_NULL(buf)) {
		V("[EP3 DEF V]:", "Cannot allocate %d bytes for buffer.\n", file_size + 4);
		DL_FsCloseFile(file_handle);
		return RESULT_DEF_FAIL_LIBRARY_CANT_ALLOCATE_BUFFER;
	}
	memset(buf, 0, file_size + 4);

	DL_FS_COUNT_T elements_read;
	const DL_FS_RESULT_T fs_res = DL_FsReadFile(buf, file_size, 1, file_handle, &elements_read);
	if ((fs_res != DL_FS_RESULT_SUCCESS) || (elements_read != 1)) {
		V("[EP3 DEF V]:", "Failed to read '%s' into '0x%08X' buffer.\n", file_name, (UINTPTR) buf);
		MEM_Free(buf);
		DL_FsCloseFile(file_handle);
		return RESULT_DEF_FAIL_LIBRARY_CANT_READ_TO_BUFFER;
	}

	L("[EP3 DEF I]: Loaded %d bytes to '0x%08X' buffer.\n", file_size, (UINTPTR) buf);

	DL_FsCloseFile(file_handle);

	/* Add a proper line endings (if missed). */
	if (buf[file_size - 1] != '\r' && buf[file_size - 1] != '\n') {
		D("[EP3 DEF W]: %s\n", "No crlf at end of file.");
		buf[file_size + 0] = '\r';
		buf[file_size + 1] = '\n';
	}

	if (DEF_LIB_Parse(lib, buf, max_def) != RESULT_DEF_OK) {
		V("[EP3 DEF V]:", "Failed to parse '%s'.\n", file_name);
		MEM_Free(buf);
		return RESULT_DEF_FAIL_LIBRARY_CANT_PARSE;
	}

	MEM_Free(buf);

	return RESULT_DEF_OK;
}

/// TODO: Reimplement it properly.
EP3_PUBLIC_API EP3_STATUS_T EP3_DEF_LIB_Reload(void) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Получаем зарегистрированный адрес глобальной структуры из SUAPI.
	 */
	SU_RET_STATUS status;
	EP3_BASE_T *ep3_base = (EP3_BASE_T *) suFindName(EP3_GLOBAL_BASE, SU_NOWAIT, &status);
	if ((status != SU_OK) || IS_NULL(ep3_base)) {
		D("[EP3 DEF E]: %s\n", "Cannot find " EP3_GLOBAL_BASE);
		D("[EP3 DEF E]: %s\n", "suFindName()");
		D("[EP3 DEF E]:  ep3_base=0x%08X\n", (UINTPTR) ep3_base);
		D("[EP3 DEF E]:  status=%d\n", status);
		return RESULT_DEF_FAIL_LIBRARY_CANT_FIND_SU_HANDLE;
	}
	D("[EP3 DEF D]: %s\n", "Found " EP3_GLOBAL_BASE);
	D("[EP3 DEF D]: %s\n", "suFindName()");
	D("[EP3 DEF D]:  status=%d\n", status);
	D("[EP3 DEF D]:  ep3_base=0x%08X\n", (UINTPTR) ep3_base);

#if defined(FTR_HOST_BUILD)
	return RESULT_DEF_FAIL_LIBRARY_CANT_FIND_SU_HANDLE;
#endif /* FTR_HOST_BUILD */

	if ((ep3_base->max_def <= DEF_LIB_SYMBOL_COUNT_MIN_LIMIT) ||
		(ep3_base->max_def >= DEF_LIB_SYMBOL_COUNT_MAX_LIMIT)) {
		return RESULT_DEF_FAIL_WRONG_RANGE;
	}

	if (IS_NULL_ADDR(ep3_base->lib_addr)) {
		ep3_base->lib_addr = (UINTPTR) MEM_Alloc(sizeof(DEF_LIB_SYM_T) * ep3_base->max_def);
		D("[EP3 DEF I]: Allocated %d bytes for def lib.\n", sizeof(DEF_LIB_SYM_T) * ep3_base->max_def);
		if (IS_NULL_ADDR(ep3_base->lib_addr)) {
			V("[EP3 DEF V]:", "Cannot allocate %d bytes'.\n", sizeof(DEF_LIB_SYM_T) * ep3_base->max_def);
			return RESULT_DEF_FAIL_LIBRARY_CANT_ALLOCATE;
		}
		memset((void *) ep3_base->lib_addr, 0, sizeof(DEF_LIB_SYM_T) * ep3_base->max_def);
	}
	D("[EP3 DEF I]:  0x%08X\n", (UINTPTR) ep3_base->lib_addr);

	return DEF_LIB_Load((DEF_LIB_SYM_T *) ep3_base->lib_addr, ep3_base->max_def, EP3_ELF_DEF_NAME);
}

// TODO: Re-Implement it properly.
STATUS EP3_DEF_Library_Get(UINT32 hash, UINT32 *value) {
	BOOL found = FALSE;
	*value = DEF_LIB_Get(NULL, hash, &found);
	return (found) ? RESULT_OK : RESULT_FAIL;
}

STATUS EP3_DEF_Library_Insert(DEF_LIB_SYM_T *lib, const UINT32 hash, const UINT32 addr) {
	return (DEF_LIB_Add(lib, hash, addr) == RESULT_DEF_OK) ? RESULT_OK : RESULT_FAIL;
}
