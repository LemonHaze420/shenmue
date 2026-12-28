
#include <stdarg.h>

#if defined(SHENMUE_EVENT_BOUNDED_PRINTF)
int vsnprintf();
#else
int vsprintf();
#endif

int
sprintf(char *s, const char *fmt, ...)
{
	va_list ap;
	int ret;

	va_start(ap, fmt);
#if defined(SHENMUE_EVENT_BOUNDED_PRINTF)
	ret = vsnprintf(s, -1, fmt, ap);
#else
	ret = vsprintf(s, fmt, ap);
#endif
	va_end(ap);
	return ret;
}
