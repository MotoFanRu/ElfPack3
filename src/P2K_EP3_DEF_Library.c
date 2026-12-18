#include <P2K_SDK_Base.h>
#include <P2K_C_Lib_Portable.h>
#include <P2K_Hash_Portable.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_Args.h>
#include <P2K_EP3_PFW_Version.h>
#include <P2K_EP3_Memory.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_Parser_Portable.h>
#include <P2K_EP3_DEF_Library.h>

EP3_INTERNAL BOOL Check_PFW(const char *p) {
	const INT32 pfw_len = PORTABLE_Line_Length(p + DEF_LIB_HEADER_VALUE_OFFSET);
	if ((pfw_len <= 0) || (pfw_len >= DEF_LIB_HEADER_VALUE_PFW_MAX_LEN)) {
		P();
		return FALSE;
	}

	char pfw_str[DEF_LIB_HEADER_VALUE_PFW_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(pfw_str, p + DEF_LIB_HEADER_VALUE_OFFSET, pfw_len);
	const char *p_sep = PORTABLE_strchr(pfw_str, '_');
	if (IS_NULL(p_sep)) {
		P();
		return FALSE;
	}
	const UINT32 o_sep = (UINT32) (p_sep - pfw_str);
	if (IS_ZERO(o_sep)) {
		P();
		return FALSE;
	}
	pfw_str[o_sep] = ASCII_NULL;
	pfw_str[pfw_len] = ASCII_NULL;

	const char *EP3_phone_str = EP3_API_Get_Phone();
	if (IS_NOT_ZERO(PORTABLE_strncmp(pfw_str, EP3_phone_str, o_sep))) {
		L("[EP3 DEF E]: Wrong Phone: '%s' != '%s'\n", pfw_str, EP3_phone_str);
		return FALSE;
	}

	const char *EP3_firmware_str = EP3_API_Get_Firmware();
	if (IS_NOT_ZERO(PORTABLE_strncmp(pfw_str + (o_sep + 1), EP3_firmware_str, pfw_len - (o_sep + 1)))) {
		L("[EP3 DEF E]: Wrong Firmware: '%s' != '%s'\n", pfw_str + (o_sep + 1), EP3_firmware_str);
		return FALSE;
	}

	return TRUE;
}

EP3_INTERNAL BOOL Check_VER(const char *p) {
	const INT32 ver_len = PORTABLE_Line_Length(p + DEF_LIB_HEADER_VALUE_OFFSET);
	if ((ver_len <= 0) || (ver_len >= DEF_LIB_HEADER_VALUE_VER_MAX_LEN)) {
		P();
		return FALSE;
	}

	char ver_str[DEF_LIB_HEADER_VALUE_VER_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(ver_str, p + DEF_LIB_HEADER_VALUE_OFFSET, ver_len);
	const char *p_sep = PORTABLE_strchr(ver_str, '_');
	if (IS_NULL(p_sep)) {
		P();
		return FALSE;
	}
	const UINT32 o_sep = (UINT32) (p_sep - ver_str);
	if (IS_ZERO(o_sep)) {
		P();
		return FALSE;
	}
	ver_str[o_sep] = ASCII_NULL;
	ver_str[ver_len] = ASCII_NULL;

	if (IS_NOT_ZERO(PORTABLE_strncmp(ver_str, DEF_LIB_HEADER_VALUE_VER_SLUG, o_sep))) {
		L("[EP3 DEF E]: Wrong Version: '%s' != '%s'\n", ver_str, DEF_LIB_HEADER_VALUE_VER_SLUG);
		return FALSE;
	}

	return TRUE;
}

EP3_INTERNAL BOOL Check_CPU(const char *p) {
	const INT32 cpu_len = PORTABLE_Line_Length(p + DEF_LIB_HEADER_VALUE_OFFSET);
	if ((cpu_len <= 0) || (cpu_len >= DEF_LIB_HEADER_VALUE_CPU_MAX_LEN)) {
		P();
		return FALSE;
	}

	char cpu_str[DEF_LIB_HEADER_VALUE_CPU_MAX_LEN] = { ASCII_NULL };
	PORTABLE_strncpy(cpu_str, p + DEF_LIB_HEADER_VALUE_OFFSET, cpu_len);

	if (IS_ZERO(PORTABLE_strncmp(cpu_str, DEF_LIB_HEADER_VALUE_CPU_NONE, cpu_len))) {
		L("[EP3 DEF E]: Wrong CPU: '%s'\n", DEF_LIB_HEADER_VALUE_CPU_NONE);
		return FALSE;
	}

	return TRUE;
}

EP3_INTERNAL EP3_STATUS_T Parse_Symbol(DEF_LIB_SYM_T *sym, const char *p) {
	if (IS_NULL(sym)) {
		P();
		return STATUS_DEF_FAIL_ARGS_NULL;
	}
	const INT32 line_len = PORTABLE_Line_Length(p);
	if ((line_len <= DEF_LIB_CONTENT_NAME_OFFSET) || (line_len >= DEF_LIB_CONTENT_SYM_LINE_MAX_LEN)) {
		P();
		return STATUS_DEF_FAIL_ARGS_WRONG;
	}
	const INT32 sym_len = PORTABLE_Line_Length(p + DEF_LIB_CONTENT_NAME_OFFSET);
	if (sym_len <= 0 || sym_len >= DEF_LIB_CONTENT_SYM_NAME_MAX_LEN) {
		P();
		return STATUS_DEF_FAIL_ARGS_WRONG;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверим строчку на всякий случай, что формат адекватный.
	 * По краям от `DEF_LIB_CONTENT_TYPE_OFFSET` должны быть пробелы.
	 * 0x00000000 T Func_Name
	 */
	if (
		(*(p + (DEF_LIB_CONTENT_TYPE_OFFSET - 1)) != ' ') ||
		(*(p + (DEF_LIB_CONTENT_TYPE_OFFSET + 1)) != ' ')
	) {
		P();
		return STATUS_DEF_FAIL_PARSE_SYM_FORMAT;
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
	sym->addr = (ADDR) PORTABLE_HEX_To_UINT32(p + DEF_LIB_CONTENT_ADDR_OFFSET);
	if (*(p + DEF_LIB_CONTENT_TYPE_OFFSET) == 'T') {
		sym->addr = sym->addr | ((ADDR) 1);
	}

	D("[EP3 DEF D]: Parsed: 0x%08X " PRI_ADDR " %s\n", sym->hash, (ADDR) sym->addr, sym_str);

	return STATUS_DEF_OK_PARSE;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Sort_Check(DEF_LIB_T *def) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Нет смысла проверять и сортировать одну запись.
	 */
	if (IS_ZERO(def->cnt)) {
		P();
		return STATUS_DEF_FAIL_LIB_EMPTY;
	}
	if (def->cnt == 1) {
		P();
		return STATUS_DEF_OK;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверять коллизии нужно только на отсортированной вставкой библиотеке.
	 */
	for (UINT32 i = 1; i < def->cnt; ++i) {
		const DEF_LIB_SYM_T key = def->lib[i];
		UINT32 j = i;

		while (j > 0 && def->lib[j - 1].hash > key.hash) {
			def->lib[j] = def->lib[j - 1];
			--j;
		}

		def->lib[j] = key;
	}

	for (UINT32 i = 1; i < def->cnt; ++i) {
		if (def->lib[i].hash == def->lib[i - 1].hash) {
			L("[EP3 DEF E]: Collision sym at %d:\n", i - 1);
			L("[EP3 DEF E]:  hash=0x%08X:\n", def->lib[i - 1].hash);
			L("[EP3 DEF E]:  addr=" PRI_ADDR "\n", (ADDR) def->lib[i - 1].addr);
			return STATUS_DEF_FAIL_LIB_COLLISION;
		}
	}

	return STATUS_DEF_OK;
}

EP3_INTERNAL INT32 DEF_LIB_Get_Idx(const DEF_LIB_T *def, const UINT32 hash) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Ищем индекс заданного хеша используя бинарный поиск.
	 */
	if (IS_ZERO(def->cnt)) {
		return -1;
	}

	int low = 0;
	int high = (int) def->cnt - 1;

	while (low <= high) {
		const int mid = low + (high - low) / 2;

		if (def->lib[mid].hash == hash) {
			return mid;
		}

		if (def->lib[mid].hash < hash) {
			low = mid + 1;
		} else {
			high = mid - 1;
		}
	}

	return -1;
}

EP3_INTERNAL ADDR DEF_LIB_Get(BOOL *found, const DEF_LIB_T *def, const UINT32 hash) {
	const int idx = DEF_LIB_Get_Idx(def, hash);
	if (idx >= 0) {
		*found = TRUE;
		return def->lib[idx].addr;
	}
	*found = FALSE;
	return NULL_ADDR;
}

EP3_EXTERNAL ADDR DEF_LIB_Get_Value(BOOL *found, const UINT32 hash) {
	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg) || IS_NULL(bsg->def)) {
		P();
		*found = FALSE;
		return STATUS_DEF_FAIL;
	}
	return DEF_LIB_Get(found, bsg->def, hash);
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Insert(DEF_LIB_T *def, const UINT32 hash, const ADDR addr) {
	const int idx = DEF_LIB_Get_Idx(def, hash);
	if (idx >= 0) {
		if (def->lib[idx].addr != addr) {
			def->lib[idx].addr = addr;
			L("[EP3 DEF W]: Replaced sym at %d:\n", idx);
			L("[EP3 DEF W]:  hash=0x%08X:\n", def->lib[idx].hash);
			L("[EP3 DEF W]:  addr=" PRI_ADDR "\n", (ADDR) def->lib[idx].addr);
		}
		return STATUS_DEF_OK;
	}

	if (def->cnt >= def->max) {
		L("[EP3 DEF E]: Library full: %d\n", def->cnt);
		return STATUS_DEF_FAIL_LIB_FULL;
	}

	UINT32 pos = 0;
	while ((pos < def->cnt) && (def->lib[pos].hash < hash)) {
		++pos;
	}

	for (UINT32 i = def->cnt; i > pos; --i) {
		def->lib[i] = def->lib[i - 1];
	}

	def->lib[pos].hash = hash;
	def->lib[pos].addr = addr;

	def->cnt += 1;

	D("[EP3 DEF D]: Inserted sym at %d:\n", pos);
	D("[EP3 DEF D]:  hash=0x%08X:\n", def->lib[pos].hash);
	D("[EP3 DEF D]:  addr=" PRI_ADDR "\n", (ADDR) def->lib[pos].addr);

	return STATUS_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Delete(DEF_LIB_T *def, const UINT32 hash) {
	const int idx = DEF_LIB_Get_Idx(def, hash);
	if (idx < 0) {
		L("[EP3 DEF E]: Not found: 0x%08X\n", hash);
		return STATUS_DEF_FAIL_LIB_SYM_NOT_FOUND;
	}

	const DEF_LIB_SYM_T deleted = def->lib[idx];

	for (UINT32 i = (UINT32) idx; i < (UINT32) def->cnt - 1; ++i) {
		def->lib[i] = def->lib[i + 1];
	}

	def->lib[def->cnt - 1].hash = 0x00000000UL;
	def->lib[def->cnt - 1].addr = NULL_ADDR;

	def->cnt -= 1;

	D("[EP3 DEF D]: Deleted sym at %d:\n", idx);
	D("[EP3 DEF D]:  hash=0x%08X:\n", deleted.hash);
	D("[EP3 DEF D]:  addr=" PRI_ADDR "\n", (ADDR) deleted.addr);

	return STATUS_DEF_OK;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Parse(DEF_LIB_T *def, const char *buf) {
	if (IS_NULL(def) || IS_NULL(def->lib)) {
		P();
		return STATUS_DEF_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(buf)) {
		P();
		return STATUS_DEF_FAIL_ARGS_EMPTY;
	}

	BOOL is_header_pfw_present = FALSE;
	BOOL is_header_ver_present = FALSE;
	BOOL is_header_cpu_present = FALSE;

	const char *p = buf;

	while (*p) {
		const char *pfw_s = "# PFW ";
		const char *ver_s = "# VER ";
		const char *cpu_s = "# CPU ";
		const char *sym_s = "0x";

		if (IS_ZERO(PORTABLE_strncmp(p, pfw_s, DEF_LIB_HEADER_VALUE_OFFSET))) {
			if (!Check_PFW(p)) {
				L("[EP3 DEF E]: Wrong %s header.\n", "PFW");
				return STATUS_DEF_FAIL_PARSE_HEADER_PFW;
			}
			is_header_pfw_present = TRUE;
		} else if (IS_ZERO(PORTABLE_strncmp(p, ver_s, DEF_LIB_HEADER_VALUE_OFFSET))) {
			if (!Check_VER(p)) {
				L("[EP3 DEF E]: Wrong %s header.\n", "VER");
				return STATUS_DEF_FAIL_PARSE_HEADER_VER;
			}
			is_header_ver_present = TRUE;
		} else if (IS_ZERO(PORTABLE_strncmp(p, cpu_s, DEF_LIB_HEADER_VALUE_OFFSET))) {
			if (!Check_CPU(p)) {
				L("[EP3 DEF E]: Wrong %s header.\n", "CPU");
				return STATUS_DEF_FAIL_PARSE_HEADER_CPU;
			}
			is_header_cpu_present = TRUE;
		} else if (IS_ZERO(PORTABLE_strncmp(p, sym_s, DEF_LIB_CONTENT_ADDR_OFFSET))) {
			DEF_LIB_SYM_T sym;
			EP3_STATUS_T ret_status = Parse_Symbol(&sym, p);
			if (ret_status != STATUS_DEF_OK_PARSE) {
				char str[DEF_LIB_CONTENT_SYM_LINE_MAX_LEN] = { ASCII_NULL };
				INT32 len = PORTABLE_Line_Length(p);
				if (len >= DEF_LIB_CONTENT_SYM_LINE_MAX_LEN) {
					len = DEF_LIB_CONTENT_SYM_LINE_MAX_LEN - 1;
				}
				PORTABLE_strncpy(str, p, len);
				str[len] = ASCII_NULL;
				L("[EP3 DEF E]: Bad sym at line: '%s'\n", str);
				return ret_status;
			}
			ret_status = DEF_LIB_Insert(def, sym.hash, sym.addr);
			if (ret_status != STATUS_DEF_OK) {
				P();
				return ret_status;
			}
		}
		PORTABLE_Line_Next(&p);
	}

	if (!(is_header_pfw_present && is_header_ver_present && is_header_cpu_present)) {
		P();
		return STATUS_DEF_FAIL_PARSE_HEADER;
	}

	const EP3_STATUS_T ret_sort = DEF_LIB_Sort_Check(def);
	if (ret_sort != STATUS_DEF_OK) {
		P();
		return ret_sort;
	}

	L("[EP3 DEF I]: Parsed def lib, cnt: %d\n", def->cnt);

	return STATUS_DEF_OK_PARSE;
}

EP3_INTERNAL EP3_STATUS_T DEF_LIB_Load(DEF_LIB_T *def, const char *file_name) {
	if (IS_NULL(def) || IS_NULL(def->lib)) {
		P();
		return STATUS_DEF_FAIL_ARGS_NULL;
	}
	if (IS_EMPTY_STR(file_name)) {
		P();
		return STATUS_DEF_FAIL_ARGS_EMPTY;
	}

	LOAD_ARGS_T args;
	EP3_STATUS_T ret_status = FS_Find_Component(&args, file_name);
	if (ret_status != STATUS_FST_OK) {
		V("[EP3 DEF E]:", "Not found: %s\n\nerror=0x%08X", file_name, (UINT32) ret_status);
		return ret_status;
	}

	args.min_size = FS_FILE_SIZE_TOO_SMALL;
	args.max_size = 0x10000; /* 64 KiB. */
	args.load_mode = LOAD_MODE_ALLOC;
	ret_status = FS_Load_Text_File(&args);
	if (ret_status != STATUS_FST_OK) {
		V("[EP3 DEF E]:", "Load error: %s\n\nerror=0x%08X", file_name, (UINT32) ret_status);
		return ret_status;
	}

	ret_status = DEF_LIB_Parse(def, (const char *) args.load_addr);
	if (ret_status != STATUS_DEF_OK_PARSE) {
		V("[EP3 DEF E]:", "Parse error: %s\n\nerror=0x%08X", file_name, (UINT32) ret_status);
		MEM_Free((void *) args.load_addr);
		return ret_status;
	}

	MEM_Free((void *) args.load_addr);

	return STATUS_DEF_OK;
}

EP3_EXTERNAL EP3_STATUS_T DEF_LIB_Init(DEF_LIB_T **def, const UINT16 max, const char *file_name) {
	P();

	if (IS_NULL(def)) {
		P();
		return STATUS_DEF_FAIL_ARGS_NULL;
	}

	*def = NULL;

	if (IS_ZERO(max)) {
		P();
		return STATUS_DEF_FAIL_ARGS_WRONG;
	}

	DEF_LIB_T *def_lib = (DEF_LIB_T *) MEM_Alloc(sizeof(DEF_LIB_T));
	if (IS_NULL(def_lib)) {
		P();
		return STATUS_DEF_FAIL_CANT_ALLOCATE;
	}

	memset(def_lib, 0, sizeof(DEF_LIB_T));

	def_lib->cnt = 0;
	def_lib->max = max;
	def_lib->lib = (DEF_LIB_SYM_T *) MEM_Alloc(sizeof(DEF_LIB_SYM_T) * def_lib->max);
	if (IS_NULL(def_lib->lib)) {
		P();
		MEM_Free((void *) def_lib);
		return STATUS_DEF_FAIL_CANT_ALLOCATE;
	}

	memset(def_lib->lib, 0, sizeof(DEF_LIB_SYM_T) * def_lib->max);

	const EP3_STATUS_T ret_status = DEF_LIB_Load(def_lib, file_name);
	if (ret_status != STATUS_DEF_OK) {
		P();
		MEM_Free((void *) def_lib->lib);
		MEM_Free((void *) def_lib);
		return ret_status;
	}

	*def = def_lib;

	return STATUS_DEF_OK;
}

EP3_PUBLIC_API EP3_STATUS_T EP3_DEF_LIB_Reload(void) {
	P();

	const BASE_GLOBAL_T *bsg = BSG_Base_Global();
	if (IS_NULL(bsg)) {
		P();
		return STATUS_DEF_FAIL;
	}
	return DEF_LIB_Load(bsg->def, EP3_ELF_DEF_NAME);
}
