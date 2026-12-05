#ifndef P2K_SDK_FEATURES_H
#define P2K_SDK_FEATURES_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*
 * EXL, 15-Nov-2026:
 *
 * Базовые настройки SDK.
 */
#if (0)
	#define FTR_DONT_DEFINE_SDK_P2K_TYPES                  (0)
	#define FTR_DONT_DEFINE_SDK_CLIKE_TYPES                (0)
	#define FTR_DONT_DEFINE_SDK_RUST_TYPES                 (0)
	#define FTR_DONT_DEFINE_ADDR                           (0)
	#define FTR_DONT_DEFINE_SDK_NULL                       (0)
	#define FTR_DONT_DEFINE_SDK_NULL_ADDR                  (0)
	#define FTR_DONT_DEFINE_SDK_NULL_ASCII                 (0)
	#define FTR_DONT_DEFINE_SDK_NULL_UNICODE               (0)
	#define FTR_DONT_DEFINE_SDK_BOOL                       (0)
	#define FTR_DONT_DEFINE_SDK_RESULT_STATUS              (0)
	#define FTR_DONT_DEFINE_SDK_BYTEWORDS                  (0)
	#define FTR_DONT_DEFINE_SDK_WIDECHAR                   (0)
	#define FTR_DONT_DEFINE_ARRAY_SIZE                     (0)
	#define FTR_DONT_DEFINE_LIMITS                         (0)
	#define FTR_DONT_DEFINE_UNUSED                         (0)
	#define FTR_DONT_DEFINE_DEPRECATED_MACROS              (0)
	#define FTR_DONT_DEFINE_ACCESS_MACROS                  (0)
	#define FTR_DONT_DEFINE_IS_MACROS                      (0)
	#define FTR_DONT_DEFINE_VISIBILITY_MACROS              (0)
	#define FTR_DONT_DEFINE_C_STD_VA_ARGS                  (0)
	#define FTR_DONT_DEFINE_C_STDLIB_FUNCTIONS             (0)
	#define FTR_WARN_ON_RAW_DATA_ACCESS                    (0) /* TODO: */
	#define FTR_HOST_BUILD                                 (0)
#endif

/*
 * EXL, 15-Nov-2026:
 *
 * Настройки проекта ElfPack3.
 */
#if (0)
	#define FTR_BIN_LDR                                    (0)
	#define FTR_ELF_LDR                                    (0)
	#define FTR_SO_LIB                                     (0)
	#define FTR_DEBUG                                      (0)
	#define FTR_LOGGER_JAL                                 (0)
	#define FTR_LOGGER_SUAPI                               (0)
	#define FTR_LOGGER_FILE                                "/b/ep3.log"
	#define FTR_DISKS_A                                    (0)
	#define FTR_DISKS_AB                                   (0)
	#define FTR_DISKS_ABC                                  (0)
	#define FTR_DISKS_ALL                                  (0)
	#define FTR_ALLOC_SUAPI                                (0)
	#define FTR_ALLOC_UIS                                  (0)
	#define FTR_ALLOC_J2ME                                 (0)
	#define FTR_LOAD_TO_ADDR                               (0x00000000)
	#define FTR_EP3_PHONE                                  "E1"
	#define FTR_EP3_FIRMWARE                               "R373_G_0E.30.49R"
	#define FTR_EP3_VERSION                                "v1.0 10-Nov-2025"
#endif

/*
 * EXL, 15-Nov-2026:
 *
 * Настройки компилятора и процессора.
 */
#if (0)
	#define FTR_ARM_MODE                                   (0)
	#define FTR_THUMB_MODE                                 (0)
	#define FTR_ARM                                        (0)
	#define FTR_ARM7                                       (0)
	#define FTR_ARM11                                      (0)
	#define FTR_MCORE                                      (0)
	#define FTR_MCORE210                                   (0)
	#define FTR_MCORE340                                   (0)
	#define FTR_NEPTUNE                                    (0)
	#define FTR_NEPTUNE_LT_LCA                             (0)
	#define FTR_NEPTUNE_LTS                                (0)
	#define FTR_NEPTUNE_ULS                                (0)
	#define FTR_NEPTUNE_LTE                                (0)
	#define FTR_NEPTUNE_LTE2                               (0)
	#define FTR_NEPTUNE_LTE2_ROM4                          (0)
	#define FTR_PATRIOT                                    (0)
	#define FTR_RAINBOW                                    (0)
	#define FTR_RAINBOW_POG                                (0)
	#define FTR_ARGON                                      (0)
	#define FTR_ARGON_PLUS                                 (0)
	#define FTR_ARGON_LV                                   (0)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !P2K_SDK_FEATURES_H */
