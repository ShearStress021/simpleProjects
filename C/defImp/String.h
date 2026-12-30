#ifndef STRING_H
#define STRING_H

#include <stdint.h>

#ifdef STRING_IMP
typedef struct {
	int64_t count;
	const char* data;
} String;
#endif

#endif
