#ifndef P2K_EP3_TEST_H
#define P2K_EP3_TEST_H

#include "P2K_SDK_Base.h"
#include "P2K_C_Lib.h"

#include "P2K_Logger.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define ASSERT_NULL(condition)                                                 \
	do {                                                                       \
		if ((condition) != NULL) {                                             \
			P2K_LOG("ASSERT_NULL: %s\n", #condition);                          \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_NOT_NULL(condition)                                             \
	do {                                                                       \
		if ((condition) == NULL) {                                             \
			P2K_LOG("ASSERT_NOT_NULL: %s\n", #condition);                      \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_TRUE(condition)                                                 \
	do {                                                                       \
		if (!(condition)) {                                                    \
			P2K_LOG("ASSERT_TRUE: %s\n", #condition);                          \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_FALSE(condition)                                                \
	do {                                                                       \
		if ((condition)) {                                                     \
			P2K_LOG("ASSERT_FALSE: %s\n", #condition);                         \
			exit(RESULT_FAIL);                                                 \
		}                                                                      \
	} while (0)

#define ASSERT_EQ_INT(expected, actual)                                        \
	do {                                                                       \
		UINT64 ex = (UINT64) (expected);                                       \
		UINT64 ac = (UINT64) (actual);                                         \
		if (ex != ac) {                                                        \
			P2K_LOG(                                                           \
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
		if (                                                                   \
			(ex == NULL) ||                                                    \
			(ac == NULL) ||                                                    \
			(strncmp(ex, ac, strlen(ex) + 1) != 0)                             \
		) {                                                                    \
			P2K_LOG(                                                           \
				"ASSERT_EQ_STR: expected '%s' got '%s' on %s\n",               \
				ex ? ex : "<NULL>", ac ? ac : "<NULL>", #actual                \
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

#endif /* !P2K_EP3_TEST_H */
