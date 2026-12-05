#include <P2K_SDK_Base.h>

#include <P2K_Logger.h>

#include <P2K_EP3_Base.h>
#include <P2K_EP3_PFW_Version.h>
#include <P2K_EP3_Viewer.h>
#include <P2K_EP3_Keyboard.h>
#include <P2K_EP3_File_System.h>
#include <P2K_EP3_BIN_Loader.h>
#include <P2K_EP3_BIN_Entry.h>

__attribute__((used, section(".text.ep3.bin_entry_point")))
EP3_ENTRY_POINT void EP3_BIN_Entry_MainRegister(void) {
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Для проверки правильной работы "va_args" мы вызываем некоторые функции
	 * для вывода логов через определённый логгер.
	 *
	 * Базовые функции:
	 *     P() (DEBUG) - Вывод отладочного лога, если -DFTR_DEBUG активирован.
	 *     L() (LOG)   - Вывод обычного лога.
	 *     D() (DEBUG) - Вывод отладочного лога, если -DFTR_DEBUG активирован.
	 *     V() (VIEW)  - Вывод сообщения на экран телефона.
	 */
	P();
	L("[E3 BE I]: %s\n", "Hello Moto");
	L("[E3 BE I]: %s %s\n", "Phone:", EP3_API_Get_Phone());
	L("[E3 BE I]: %s %s\n", "Firmware:", EP3_API_Get_Firmware());
	L("[E3 BE I]: %s %s\n", "Version:", EP3_API_Get_Version());
	D("[E3 BE D]: %s\n", "Debug!");

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Мы подменяем адрес функции `APP_CALC_MainRegister()` внутри
	 * таблицы `app_pra_registration_table[]` на адрес
	 * функции `EP3_Agent_Main_Register_Entry()` и поэтому должны
	 * обязательно вызывать оригинальную функцию регистрации приложения
	 * будь то это калькулятор или что-либо ещё.
	 */
	APP_CALC_MainRegister();

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Регистрируем простое приложение для просмотра сообщений на
	 * дисплее телефона.
	 */
	Viewer_MainRegister();

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Проверяем, нажата ли кнопка "0" на телефоне во время включения.
	 * Если кнопки нажата, то ничего не запускаем и выводим сообщение.
	 */
	if (KBD_IsZeroDisableKeyPressed()) {
		V("[E3 BE V]:", "The '0' key was pressed during startup, '%s' is disabled.", EP3_ELF_LDR_NAME);
		return;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Ищем нужный компонент в файловой системе телефона. Если ничего не нашли,
	 * просто выводим ошибку в лог вместо дисплея телефона и ничего не делаем.
	 */
	WCHAR file_path[FS_COMPONENT_PATH_MAX];
	if (FS_Find_Component(EP3_ELF_LDR_NAME, file_path) != STATUS_FS_OK) {
		L("[E3 BE E]: Not found: %s", EP3_ELF_LDR_NAME);
		return;
	}

	// TODO: Can I delete this?
#if 0
	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Регистрируем в SUAPI главную функцию бинарного загрузчика как API.
	 * Это позволит использовать её глобально без внесения в библиотеки.
	 */
	SU_RET_STATUS status;
	const UINTPTR func_addr = (UINTPTR) &EP3_API_BIN_Load;
	suRegisterName(BINLOADER_FUNC_NAME, (UINT32) func_addr, &status);
	if (status != SU_OK) {
		D("[EP3 AGT E]: %s\n", "Cannot register " BINLOADER_FUNC_NAME);
		D("[EP3 AGT E]: %s\n", "suRegisterName()");
		D("[EP3 AGT E]:  status=%d\n", status);
		D("[EP3 AGT E]:  func_addr=0x%08X\n", (UINTPTR) func_addr);
		return;
	}
	D("[EP3 AGT D]: %s\n", "Registered " BINLOADER_FUNC_NAME);
	D("[EP3 AGT D]: %s\n", "suRegisterName()");
	D("[EP3 AGT D]:  status=%d\n", status);
	D("[EP3 AGT D]:  func_addr=0x%08X\n", (UINTPTR) func_addr);

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Получаем зарегистрированный адрес функции бинарного загрузчика из SUAPI.
	 * Просто для проверки, что система регистрации функций в SUAPI работает.
	 */
	const EP3_API_BIN_LOAD_T bin_load_func = (EP3_API_BIN_LOAD_T) suFindName(
		BINLOADER_FUNC_NAME, SU_NOWAIT, &status
	);
	if (status != SU_OK) {
		D("[EP3 AGT E]: %s\n", "Cannot find " BINLOADER_FUNC_NAME);
		D("[EP3 AGT E]: %s\n", "suFindName()");
		D("[EP3 AGT E]:  status=%d\n", status);
		return;
	}
	if (bin_load_func == NULL) {
		D("[EP3 AGT E]: func_hdl=%s\n", "NULL");
		return;
	}
	D("[EP3 AGT D]: %s\n", "Found " BINLOADER_FUNC_NAME);
	D("[EP3 AGT D]: %s\n", "suFindName()");
	D("[EP3 AGT D]:  status=%d\n", status);
	D("[EP3 AGT D]:  bin_load_func=0x%08X\n", (UINTPTR) bin_load_func);
#endif

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Расставляем параметры, загружаем в RAM компонент и запускаем.
	 *
	 * Следует обратить внимание, что в случае если компиляция была выполнена
	 * в режиме `-mthumb` вместо `-marm` мы должны установить бит, который
	 * сделает загружаемый адрес нечётным для Thumb.
	 */
	LOAD_ARGS_T args = { 0 };
	args.fpath = file_path;

#if defined(FTR_LOAD_TO_ADDR)
	args.load_addr = (ADDR) FTR_LOAD_TO_ADDR;
	args.load_mode = LOAD_MODE_NONE;
#else
	args.load_addr = NULL_ADDR;
	args.load_mode = LOAD_MODE_ALLOC;
#endif /* FTR_LOAD_TO_ADDR */

#if defined(FTR_THUMB_MODE)
	args.bit_addr = TRUE;
#endif /* FTR_THUMB_MODE */

	const EP3_STATUS_T ret_bin_jump = EP3_API_BIN_Jump(&args);
	D("[E3 BE D]: ret_bin_jump=0x%08X\n", ret_bin_jump);
}
