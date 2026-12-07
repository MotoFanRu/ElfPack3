#ifndef P2K_EP3_PARSER_PORTABLE_H
#define P2K_EP3_PARSER_PORTABLE_H

#include "P2K_SDK_Base.h"

#include "P2K_EP3_Base.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

EP3_INLINE UINT32 PORTABLE_HEX_To_UINT32(const char *text) {
	UINT32 value = 0;
	while (*text) {
		const char c = *(text++);
		if (c >= '0' && c <= '9') {
			value = (value << 4) | (c - '0');
		} else if (c >= 'a' && c <= 'f') {
			value = (value << 4) | (c - 'a' + 10);
		} else if (c >= 'A' && c <= 'F') {
			value = (value << 4) | (c - 'A' + 10);
		} else {
			break;
		}
	}
	return value;
}

EP3_INLINE UINT32 PORTABLE_DEC_To_UINT32(const char *text) {
	UINT32 value = 0;
	for (UINT32 i = 0; (text[i] >= '0') && (text[i] <= '9'); ++i) {
		value = (value * 10) + (UINT32) (text[i] - '0');
	}
	return value;
}

EP3_INLINE INT32 PORTABLE_Line_Length(const char *src) {
	INT32 cnt = 0;
	if (src != NULL) {
		while (*src && *src != '\r' && *src != '\n') {
			cnt++;
			src++;
		}
	}
	return cnt;
}

EP3_INLINE void PORTABLE_Line_Next(const char **text) {
	while (**text && (**text != '\n') && (**text != '\r')) {
		(*text)++;
	}
	while ((**text == '\n') || (**text == '\r')) {
		(*text)++;
	}
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* P2K_EP3_PARSER_PORTABLE_H */
