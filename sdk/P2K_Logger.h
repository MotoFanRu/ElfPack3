#ifndef P2K_LOGGER_H
#define P2K_LOGGER_H

#include "P2K_C_Arg.h"

#include "P2K_EP3_Base.h"
#include "P2K_EP3_Logger.h"
#include "P2K_EP3_Viewer.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define P2K_LOG(format, ...) \
	do { \
		EP3_API_LGR_Log("%s:%d: " format, __func__, __LINE__, ##__VA_ARGS__); \
	} while (0)

#define L(...)                         EP3_API_LGR_Log(__VA_ARGS__)
#define V(title, ...)                  EP3_API_VWR_View(title, __VA_ARGS__)

#define LU(format, message)            EP3_API_LGR_Unicode(format, message)
#define VU(title, message)             EP3_API_VWR_Unicode(title, message)

#if defined(FTR_DEBUG)
	#define D(...)                     EP3_API_LGR_Log(__VA_ARGS__)
	#define DU(format, message)        EP3_API_LGR_Unicode(format, message)
	#define P()                        P2K_LOG("%s\n", "Debug!")
#else
	#define D(...)                     do { } while (0)
	#define DU(format, message)        do { } while (0)
	#define P()                        do { } while (0)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_LOGGER_H */
