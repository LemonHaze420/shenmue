#include <stddef.h>

void *
memmove(dst_void, src_void, length)
	void *dst_void;
	const void *src_void;
	size_t length;
{
	char *dst = dst_void;
	const char *src = src_void;

	if (dst >= src) {
		while (length-- > 0)
			((char *)dst_void)[length] = ((const char *)src_void)[length];
	} else {
		while (length-- > 0)
			*dst++ = *src++;
	}
	return dst_void;
}
