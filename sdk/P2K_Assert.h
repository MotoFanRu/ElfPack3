#ifndef P2K_ASSERT_H
#define P2K_ASSERT_H

#include "P2K_SDK_Base.h"
#include "P2K_C_Lib.h"

#include "P2K_Logger.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define ASSERT_NULL(condition)                                                 \
	do {                                                                       \
		if ((condition) == NULL) {                                             \
			D("ASSERT_NULL: %s\n", #condition);                                \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_NOT_NULL(condition)                                             \
	do {                                                                       \
		if ((condition) != NULL) {                                             \
			D("ASSERT_NOT_NULL: %s\n", #condition);                            \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_TRUE(condition)                                                 \
	do {                                                                       \
		if (!(condition)) {                                                    \
			D("ASSERT_TRUE: %s\n", #condition);                                \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_FALSE(condition)                                                \
	do {                                                                       \
		if ((condition)) {                                                     \
			D("ASSERT_FALSE: %s\n", #condition);                               \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_EQ_INT(expected, actual)                                        \
	do {                                                                       \
		UINT64 ex = (UINT64) (expected);                                       \
		UINT64 ac = (UINT64) (actual);                                         \
		if (ex != ac) {                                                        \
			D(                                                                 \
				"ASSERT_EQ_INT: expected 0x%016llX got 0x%016llX on %s\n",     \
				ex, ac, #actual                                                \
			);                                                                 \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_EQ_STR(expected, actual)                                        \
	do {                                                                       \
		const char *ex = (expected);                                           \
		const char *ac = (actual);                                             \
		if (strncmp(ex, ac, strlen(ac)) != 0) {                                \
			D(                                                                 \
				"ASSERT_EQ_STR: expected '%s' got '%s' on %s\n",               \
				ex, ac, #actual                                                \
			);                                                                 \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define RUN_TEST(fn)                                                           \
	do {                                                                       \
		D(" => Running '%s'\n", #fn);                                          \
		fn();                                                                  \
	} while (0)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_ASSERT_H */
