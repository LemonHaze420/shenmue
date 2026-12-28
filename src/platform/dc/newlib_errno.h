#include <errno.h>

#undef errno
extern int _errno;
#define errno _errno
