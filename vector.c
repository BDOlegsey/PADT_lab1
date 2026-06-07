#include "vector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Vector* vector_create(TypeInfo* type_info, size_t size) {
    if (type_info == NULL) return NULL;
    Vector* vec = (Vector*)malloc(sizeof(Vector));
    if (!vec) return NULL;
    vec->data = malloc(size * type_info->element_size);
    if (!vec->data) { free(vec); return NULL; }
    vec->size = size;
    vec->type_info = type_info;
    return vec;
}

void vector_destroy(Vector* vec) {
    if (vec) { free(vec->data); free(vec); }
}

void* vector_get(const Vector* vec, const size_t index) {
    if (!vec || index >= vec->size)
        return NULL;

    return (char*)vec->data + (index * vec->type_info->element_size);
}

Status vector_set(Vector* vec, const void* value, const size_t index) {
    if (!vec || !value)
        return ERR_NULL_PTR;
    if (index >= vec->size)
        return ERR_INDEX_OUT_OF_BOUNDS;
    
    memcpy((char*)vec->data + index * vec->type_info->element_size, value, vec->type_info->element_size);
    return STATUS_OK;
}

bool vector_eq(const Vector* a, const Vector* b) {
    if (!a || !b || a->size != b->size) {
        return false;
    }
    for (size_t i = 0; i < a->size; ++i) {
        if (*((char*)a->data + (i * a->type_info->element_size)) != *((char*)b->data + (i * b->type_info->element_size))) {
            return false;
        }
    }
    return true;
}

void vector_print(const Vector* vec) {
    if (!vec) { printf("NULL\n"); return; }
    printf("Vector<%s>[%zu]: { ", vec->type_info->name, vec->size);
    for (size_t i = 0; i < vec->size; i++) {
        void* elem = (char*)vec->data + (i * vec->type_info->element_size);
        vec->type_info->print(elem);
        if (i < vec->size - 1) printf(", ");
    }
    printf(" }\n");
}

Status vector_add(Vector* res, const Vector* a, const Vector* b) {
    if (!res || !a || !b)
        return ERR_NULL_PTR;

    if (a->type_info != b->type_info || a->type_info != res->type_info)
        return ERR_TYPE_MISMATCH;

    if (a->size != b->size)
        return ERR_SIZE_MISMATCH;

    res->size = 0;
    for (size_t i = 0; i < a->size; i++) {
        void* ea = (char*)a->data + i * a->type_info->element_size;
        void* eb = (char*)b->data + i * b->type_info->element_size;
        void* er = (char*)res->data + i * res->type_info->element_size;
        res->type_info->add(er, ea, eb);
        res->size++;
    }
    return STATUS_OK;
}

Status vector_move(Vector* res, const Vector* v) {
    if (!res || !v)
        return ERR_NULL_PTR;

    if (v->type_info != res->type_info)
        return ERR_TYPE_MISMATCH;

    if (res->size != v->size)
        return ERR_SIZE_MISMATCH;

    for (size_t i = 0; i < res->size; i++) {
        void* ev = (char*)v->data + i * v->type_info->element_size;
        void* er = (char*)res->data + i * res->type_info->element_size;
        res->type_info->add(er, er, ev);
    }
    return STATUS_OK;
}

Status vector_dot_product(const Vector* a, const Vector* b, void* result_scalar) {
    if (!a || !b || !result_scalar) {
        return ERR_NULL_PTR;
    }
    if (a->type_info != b->type_info) 
        return ERR_TYPE_MISMATCH;

    if (a->size != b->size)
        return ERR_SIZE_MISMATCH;

    a->type_info->zero(result_scalar);
    void* temp = malloc(a->type_info->element_size);
    if (!temp) return ERR_MEMORY;

    for (size_t i = 0; i < a->size; i++) {
        void* ea = (char*)a->data + i * a->type_info->element_size;
        void* eb = (char*)b->data + i * b->type_info->element_size;
        a->type_info->mul(temp, ea, eb);
        a->type_info->add(result_scalar, result_scalar, temp);
    }
    free(temp);
    return STATUS_OK;
}