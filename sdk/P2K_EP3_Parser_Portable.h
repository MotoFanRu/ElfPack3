#ifndef P2K_EP3_PARSER_PORTABLE_H
#define P2K_EP3_PARSER_PORTABLE_H

#include "P2K_SDK_Base.h"
#include "P2K_UIS_Ustring_Portable.h"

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

EP3_INLINE void PORTABLE_Split_Path(WCHAR *fname, WCHAR *dpath, const WCHAR *fpath) {
	const INT32 len = PORTABLE_u_strlen(fpath);

	INT32 sep_idx = -1;
	for (INT32 i = len - 1; i >= 0; --i) {
		if (fpath[i] == L'/') {
			sep_idx = i;
			break;
		}
	}

	INT32 fname_len;
	INT32 dpath_len;
	const WCHAR *fname_src;

	if (sep_idx < 0) {
		fname_src = fpath;
		fname_len = len;
		dpath_len = 0;
	} else if (sep_idx == 0) {
		fname_src = &fpath[1];
		fname_len = len - 1;
		dpath_len = 1;
	} else {
		fname_src = &fpath[sep_idx + 1];
		fname_len = len - sep_idx - 1;
		dpath_len = sep_idx;
	}

	if (fname_len > 0) {
		PORTABLE_u_strncat(fname, fname_src, fname_len);
	}
	fname[fname_len] = UNICODE_NULL;

	if (dpath_len > 0) {
		PORTABLE_u_strncat(dpath, fpath, dpath_len);
	}
	dpath[dpath_len] = UNICODE_NULL;
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* P2K_EP3_PARSER_PORTABLE_H */
