#ifndef P2K_SDK_BASE_HOST_H
#define P2K_SDK_BASE_HOST_H

#if defined(FTR_HOST_BUILD)
	#include <stdlib.h>
	#include <stdio.h>
	#include <stdint.h>
	#include <stddef.h>
	#include <stdarg.h>
	#include <string.h>
	#include <limits.h>

	/*
	 * EXL, 15-Nov-2026:
	 *
	 * В целях тестирования функций на хосте их видимость должна быть повышена.
	 * А в целях сборки под платформу в целях оптимизации понижена,
	 * это включает инлайнинг.
	 */
	#define EP3_INLINE                 static inline
	#define EP3_INTERNAL               extern
	#define EP3_EXTERNAL               extern
	#define EP3_FIRMWARE               extern
	#define EP3_PUBLIC_API             extern
	#define EP3_ENTRY_POINT            extern
#endif /* FTR_HOST_BUILD */

#endif /* !P2K_SDK_BASE_HOST_H */
