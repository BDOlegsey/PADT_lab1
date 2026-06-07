#include "types.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// int
static TypeInfo* INT_TYPE_INFO = NULL;

static void int_print(const void* val) {
    printf("%d", *(int*)val);
}
static void int_copy(void* dest, const void* src) {
    *(int*)dest = *(int*)src;
}
static void int_add(void* res, const void* a, const void* b) {
    *(int*)res = *(int*)a + *(int*)b;
}
static void int_mul(void* res, const void* a, const void* b) {
    *(int*)res = *(int*)a * *(int*)b;
}
static void int_zero(void* val) {
    *(int*)val = 0;
}
static int int_compare(const void* a, const void* b) {
    return *(int*)a - *(int*)b;
}

TypeInfo* get_int_type_info(void) {
    if (INT_TYPE_INFO == NULL) {
        INT_TYPE_INFO = (TypeInfo*)malloc(sizeof(TypeInfo));
        if (INT_TYPE_INFO) {
            INT_TYPE_INFO->name = "int";
            INT_TYPE_INFO->element_size = sizeof(int);
            INT_TYPE_INFO->print = int_print;
            INT_TYPE_INFO->copy = int_copy;
            INT_TYPE_INFO->add = int_add;
            INT_TYPE_INFO->mul = int_mul;
            INT_TYPE_INFO->zero = int_zero;
            INT_TYPE_INFO->compare = int_compare;
        }
    }
    return INT_TYPE_INFO;
}

// double
static TypeInfo* DOUBLE_TYPE_INFO = NULL;

static void double_print(const void* val) {
    printf("%g", *(double*)val); 
}
static void double_copy(void* dest, const void* src) {
    *(double*)dest = *(double*)src; 
}
static void double_add(void* res, const void* a, const void* b) {
    *(double*)res = *(double*)a + *(double*)b; 
}
static void double_mul(void* res, const void* a, const void* b) {
    *(double*)res = *(double*)a * *(double*)b;
}
static void double_zero(void* val) {
    *(double*)val = 0.0;
}
static int double_compare(const void* a, const void* b) {
    double diff = *(double*)a - *(double*)b;
    if (fabs(diff) < 1e-9) return 0;
    return (diff > 0) ? 1 : -1;
}

TypeInfo* get_double_type_info(void) {
    if (DOUBLE_TYPE_INFO == NULL) {
        DOUBLE_TYPE_INFO = (TypeInfo*)malloc(sizeof(TypeInfo));
        if (DOUBLE_TYPE_INFO) {
            DOUBLE_TYPE_INFO->name = "double";
            DOUBLE_TYPE_INFO->element_size = sizeof(double);
            DOUBLE_TYPE_INFO->print = double_print;
            DOUBLE_TYPE_INFO->copy = double_copy;
            DOUBLE_TYPE_INFO->add = double_add;
            DOUBLE_TYPE_INFO->mul = double_mul;
            DOUBLE_TYPE_INFO->zero = double_zero;
            DOUBLE_TYPE_INFO->compare = double_compare;
        }
    }
    return DOUBLE_TYPE_INFO;
}