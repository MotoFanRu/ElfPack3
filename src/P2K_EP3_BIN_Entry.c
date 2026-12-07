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
	L("[EP3 BNE I]: %s\n", "Hello Moto");
	L("[EP3 BNE I]: %s %s\n", "Phone:", EP3_API_Get_Phone());
	L("[EP3 BNE I]: %s %s\n", "Firmware:", EP3_API_Get_Firmware());
	L("[EP3 BNE I]: %s %s\n", "Version:", EP3_API_Get_Version());
	D("[EP3 BNE D]: %s\n", "Debug!");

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
		V("[EP3 BNE V]:", "The '0' key was pressed during startup, '%s' is disabled.", EP3_ELF_LDR_NAME);
		return;
	}

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * Ищем нужный компонент в файловой системе телефона. Если ничего не нашли,
	 * просто выводим ошибку в лог вместо дисплея телефона и ничего не делаем.
	 */
	WCHAR file_path[FS_COMPONENT_PATH_MAX];
	if (FS_Find_Component(file_path, EP3_ELF_LDR_NAME) != STATUS_FST_OK) {
		L("[EP3 BNE E]: Not found: %s", EP3_ELF_LDR_NAME);
		return;
	}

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

	const EP3_STATUS_T ret_status = EP3_API_BIN_Jump(&args);
	L("[EP3 BNE I]: (EP3_API_BIN_Jump) ret=0x%08X\n", (UINT32) ret_status);
}
