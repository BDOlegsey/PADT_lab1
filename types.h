#ifndef TYPES_H
#define TYPES_H

#include <stddef.h>
#include <stdbool.h>


typedef enum {
    STATUS_OK = 0,
    ERR_MEMORY = 1,
    ERR_TYPE_MISMATCH = 2,
    ERR_SIZE_MISMATCH = 3,
    ERR_NULL_PTR = 4,
    ERR_INDEX_OUT_OF_BOUNDS = 5
} Status;

typedef struct TypeInfo {
    const char* name;
    size_t element_size;
    void (*print)(const void* val);
    void (*copy)(void* dest, const void* src);
    void (*add)(void* res, const void* a, const void* b);
    void (*mul)(void* res, const void* a, const void* b);
    void (*zero)(void* val);
    int  (*compare)(const void* a, const void* b);
} TypeInfo;

TypeInfo* get_int_type_info(void);
TypeInfo* get_double_type_info(void);

#endif