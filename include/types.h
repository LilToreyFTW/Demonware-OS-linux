/* Demonware-OS Basic Types */
#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;

// Memory allocation functions (to be implemented)
void* malloc(size_t size);
void free(void* ptr);

#endif // TYPES_H
