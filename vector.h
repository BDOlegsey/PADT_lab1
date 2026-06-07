#ifndef VECTOR_H
#define VECTOR_H

#include "types.h"

typedef struct {
    void* data;
    size_t size;
    TypeInfo* type_info;
} Vector;


Vector* vector_create(TypeInfo* type_info, const size_t initial_size);
void vector_destroy(Vector* vec);
void* vector_get(const Vector* vec, const size_t index);
Status vector_set(Vector* vec, const void* value, const size_t index);
bool vector_eq(const Vector* a, const Vector* b);
void vector_print(const Vector* vec);
Status vector_add(Vector* res, const Vector* a, const Vector* b);
Status vector_move(Vector* res, const Vector* v);
Status vector_dot_product(const Vector* a, const Vector* b, void* result_scalar);
#endif