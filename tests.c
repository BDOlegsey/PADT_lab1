#include "types.h"
#include "vector.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


static int t_passed = 0, t_failed = 0, t_total = 0;

#define T_ASSERT(name, cond) do {                     \
    t_total++;                                        \
    if (cond) {                                       \
        printf("  [+] %s\n", name);                   \
        t_passed++;                                   \
    } else {                                          \
        printf("  [-] %s\n", name);                   \
        t_failed++;                                   \
    }                                                 \
} while(0)

#define T_ASSERT_EQ(name, a, b)    T_ASSERT(name, (a) == (b))
#define T_ASSERT_NE(name, a, b)    T_ASSERT(name, (a) != (b))
#define T_ASSERT_NEAR(name, a, b, eps) T_ASSERT(name, fabs((a)-(b)) < (eps))
#define T_ASSERT_NULL(name, p)     T_ASSERT(name, (p) == NULL)
#define T_ASSERT_NOT_NULL(name, p) T_ASSERT(name, (p) != NULL)


static Vector* make_int_vec(size_t n, const int* vals) {
    Vector* v = vector_create(get_int_type_info(), n);
    for (size_t i = 0; i < n; i++) vector_set(v, (void*)&vals[i], i);
    return v;
}

static Vector* make_double_vec(size_t n, const double* vals) {
    Vector* v = vector_create(get_double_type_info(), n);
    for (size_t i = 0; i < n; i++) vector_set(v, (void*)&vals[i], i);
    return v;
}

static int int_vec_eq(Vector* v, const int* expected, size_t n) {
    if (!v || v->size != n) return 0;
    for (size_t i = 0; i < n; i++) {
        int* val = (int*)vector_get(v, i);
        if (!val || *val != expected[i]) return 0;
    }
    return 1;
}

static int double_vec_eq(Vector* v, const double* expected, size_t n) {
    if (!v || v->size != n) return 0;
    for (size_t i = 0; i < n; i++) {
        double* val = (double*)vector_get(v, i);
        if (!val || fabs(*val - expected[i]) >= 1e-9) return 0;
    }
    return 1;
}

/* ТЕСТЫ TypeInfo */

static void test_typeinfo_factories(void) {
    printf("\n[1] Factories TypeInfo:\n");
    
    TypeInfo* int1 = get_int_type_info();
    TypeInfo* int2 = get_int_type_info();
    T_ASSERT_NOT_NULL("getIntTypeInfo is not NULL", int1);
    T_ASSERT_EQ("getIntTypeInfo singleton", int1, int2);
    T_ASSERT_EQ("int name", strcmp(int1->name, "int"), 0);
    T_ASSERT_EQ("int size", int1->element_size, sizeof(int));
    
    TypeInfo* dbl1 = get_double_type_info();
    TypeInfo* dbl2 = get_double_type_info();
    T_ASSERT_NOT_NULL("getDoubleTypeInfo is not NULL", dbl1);
    T_ASSERT_EQ("getDoubleTypeInfo singleton", dbl1, dbl2);
    T_ASSERT_EQ("double name", strcmp(dbl1->name, "double"), 0);
    T_ASSERT_EQ("double size", dbl1->element_size, sizeof(double));
    
    T_ASSERT_NE("int != double type_info", int1, dbl1);
}

static void test_ring_int_operations(void) {
    printf("\n[2] Ring int:\n");
    
    TypeInfo* ti = get_int_type_info();
    int a = 10, b = -3, res, zero_val = 0;
    
    /* copy */
    ti->copy(&res, &a);
    T_ASSERT_EQ("int copy(10)", res, 10);
    
    /* add */
    ti->add(&res, &a, &b);
    T_ASSERT_EQ("int add(10, -3)", res, 7);
    ti->add(&res, &zero_val, &a);
    T_ASSERT_EQ("int add(0, 10)", res, 10);
    
    /* mul */
    ti->mul(&res, &a, &b);
    T_ASSERT_EQ("int mul(10, -3)", res, -30);
    ti->mul(&res, &zero_val, &a);
    T_ASSERT_EQ("int mul(0, 10)", res, 0);
    
    /* zero */
    res = 42;
    ti->zero(&res);
    T_ASSERT_EQ("int zero(42)", res, 0);
    
    /* compare */
    T_ASSERT_EQ("int compare(5,5)", ti->compare(&(int){5}, &(int){5}), 0);
    T_ASSERT("int compare(3,7) < 0", ti->compare(&(int){3}, &(int){7}) < 0);
    T_ASSERT("int compare(9,2) > 0", ti->compare(&(int){9}, &(int){2}) > 0);
}

static void test_ring_double_operations(void) {
    printf("\n[3] Ring double:\n");
    
    TypeInfo* td = get_double_type_info();
    double a = 2.5, b = -1.5, res, zero_val = 0.0;
    
    /* copy */
    td->copy(&res, &a);
    T_ASSERT_NEAR("double copy(2.5)", res, 2.5, 1e-9);
    
    /* add */
    td->add(&res, &a, &b);
    T_ASSERT_NEAR("double add(2.5, -1.5)", res, 1.0, 1e-9);
    td->add(&res, &zero_val, &a);
    T_ASSERT_NEAR("double add(0, 2.5)", res, 2.5, 1e-9);
    
    /* mul */
    td->mul(&res, &a, &b);
    T_ASSERT_NEAR("double mul(2.5, -1.5)", res, -3.75, 1e-9);
    td->mul(&res, &zero_val, &a);
    T_ASSERT_NEAR("double mul(0, 2.5)", res, 0.0, 1e-9);
    
    /* zero */
    res = 3.14;
    td->zero(&res);
    T_ASSERT_NEAR("double zero(3.14)", res, 0.0, 1e-9);
    
    /* compare */
    T_ASSERT_EQ("double compare(eq)", td->compare(&(double){1.0}, &(double){1.0}), 0);
    T_ASSERT("double compare(1.0, 2.0) < 0", td->compare(&(double){1.0}, &(double){2.0}) < 0);
    T_ASSERT("double compare(3.0, 1.0) > 0", td->compare(&(double){3.0}, &(double){1.0}) > 0);
    T_ASSERT_EQ("double compare(near-equal)", 
                td->compare(&(double){1.0}, &(double){1.0 + 1e-10}), 0);
}

static void test_vector_create_destroy(void) {
    printf("\n[4] Create / Destroy vector:\n");
    
    T_ASSERT_NULL("create(NULL, 10)", vector_create(NULL, 10));
    
    Vector* v = vector_create(get_int_type_info(), 5);
    T_ASSERT_NOT_NULL("create(int, 5)", v);
    T_ASSERT_EQ("initial size", v->size, 5);
    T_ASSERT_EQ("type_info match", v->type_info, get_int_type_info());
    
    vector_destroy(v);
    vector_destroy(NULL);
    T_ASSERT("destroy(NULL) safety", 1);
    
    Vector* vd = vector_create(get_double_type_info(), 3);
    T_ASSERT_NOT_NULL("create(double, 3)", vd);
    vector_destroy(vd);
}

static void test_vector_set_get(void) {
    printf("\n[5] Set/Get elements:\n");
    
    TypeInfo* ti = get_int_type_info();
    Vector* v = vector_create(ti, 3);
    
    /* Push NULL */
    T_ASSERT_EQ("push(NULL)", vector_set(v, NULL, 0), ERR_NULL_PTR);
    
    /* Check Set */
    int v1 = 100, v2 = 200, v3 = 300;
    T_ASSERT_EQ("push(100)", vector_set(v, &v1, 0), STATUS_OK);
    T_ASSERT_EQ("push(200)", vector_set(v, &v2, 1), STATUS_OK);
    T_ASSERT_EQ("push(300)", vector_set(v, &v3, 2), STATUS_OK);
    T_ASSERT_EQ("size=3", v->size, 3);
    
    /* Get */
    T_ASSERT_EQ("get(0)", *(int*)vector_get(v, 0), 100);
    T_ASSERT_EQ("get(1)", *(int*)vector_get(v, 1), 200);
    T_ASSERT_EQ("get(2)", *(int*)vector_get(v, 2), 300);
    
    /* Get out of bounds */
    T_ASSERT_NULL("get(10) OOB", vector_get(v, 10));
    T_ASSERT_NULL("get(NULL)", vector_get(NULL, 0));
    
    vector_destroy(v);
}

static void test_vector_make_double(void) {
    printf("\n[6] Make/Get double:\n");
    
    Vector* v = make_double_vec(3, (double[]){1.1, 2.2, 3.3});
    T_ASSERT_EQ("double size", v->size, 3);
    T_ASSERT_NEAR("double get(0)", *(double*)vector_get(v, 0), 1.1, 1e-9);
    T_ASSERT_NEAR("double get(1)", *(double*)vector_get(v, 1), 2.2, 1e-9);
    T_ASSERT_NEAR("double get(2)", *(double*)vector_get(v, 2), 3.3, 1e-9);
    vector_destroy(v);
}

static void test_vector_print(void) {
    printf("\n[7] Print vector:\n");
    
    /* NULL vector */
    printf("  vector_print(NULL): ");
    vector_print(NULL);
    T_ASSERT("print(NULL) not fall", 1);
    
    /* Empty vector */
    Vector* empty = vector_create(get_int_type_info(), 0);
    printf("  vector_print(empty): ");
    vector_print(empty);
    vector_destroy(empty);
    T_ASSERT("print(empty) not fall", 1);
    
    /* Normal vector */
    Vector* v = make_int_vec(3, (int[]){1, 2, 3});
    printf("  vector_print([1,2,3]): ");
    vector_print(v);
    vector_destroy(v);
    T_ASSERT("print([1,2,3]) not fall", 1);
}

static void test_vector_add_int(void) {
    printf("\n[8] Add vectors int:\n");
    
    Vector* a = make_int_vec(4, (int[]){1, 2, 3, 4});
    Vector* b = make_int_vec(4, (int[]){10, 20, 30, 40});
    Vector* res = vector_create(get_int_type_info(), 4);
    
    /* NULL checks */
    T_ASSERT_EQ("add(NULL,a,b)", vector_add(NULL, a, b), ERR_NULL_PTR);
    T_ASSERT_EQ("add(res,NULL,b)", vector_add(res, NULL, b), ERR_NULL_PTR);
    T_ASSERT_EQ("add(res,a,NULL)", vector_add(res, a, NULL), ERR_NULL_PTR);
    
    /* Normal add */
    Status s = vector_add(res, a, b);
    T_ASSERT_EQ("add status", s, STATUS_OK);
    T_ASSERT_EQ("add size", res->size, 4);
    
    int expected[] = {11, 22, 33, 44};
    T_ASSERT("add result[0]=1+10", int_vec_eq(res, expected, 4));
    
    Vector* res2 = vector_create(get_int_type_info(), 4);
    vector_add(res2, b, a);
    T_ASSERT("add commutative", vector_eq(res, res2));
    vector_destroy(res2);
    
    vector_destroy(a); vector_destroy(b); vector_destroy(res);
}

static void test_vector_add_double(void) {
    printf("\n[9] Add vectors double:\n");
    
    Vector* a = make_double_vec(3, (double[]){0.5, 1.5, 2.5});
    Vector* b = make_double_vec(3, (double[]){0.1, 0.2, 0.3});
    Vector* res = vector_create(get_double_type_info(), 3);
    
    Status s = vector_add(res, a, b);
    T_ASSERT_EQ("add double status", s, STATUS_OK);
    
    double expected[] = {0.6, 1.7, 2.8};
    T_ASSERT("add double result", double_vec_eq(res, expected, 3));
    
    vector_destroy(a); vector_destroy(b); vector_destroy(res);
}

static void test_vector_add_errors(void) {
    printf("\n[10] Add Errors:\n");
    
    TypeInfo* ti = get_int_type_info();
    
    Vector* a_int = make_int_vec(3, (int[]){1,2,3});
    Vector* b_int = make_int_vec(3, (int[]){4,5,6});
    Vector* a_dbl = make_double_vec(3, (double[]){1,2,3});
    Vector* res = vector_create(ti, 3);
    
    /* Type mismatch */
    T_ASSERT_EQ("add type mismatch", vector_add(res, a_int, a_dbl), ERR_TYPE_MISMATCH);
    
    /* Size mismatch */
    Vector* b_small = make_int_vec(2, (int[]){1,2});
    T_ASSERT_EQ("add size mismatch", vector_add(res, a_int, b_small), ERR_SIZE_MISMATCH);
    
    vector_destroy(a_int); vector_destroy(b_int);
    vector_destroy(a_dbl); vector_destroy(b_small); vector_destroy(res);
}

static void test_vector_move_int(void) {
    printf("\n[11] Move (res += v) int:\n");
    
    Vector* res = make_int_vec(3, (int[]){1, 2, 3});
    Vector* v = make_int_vec(3, (int[]){10, 20, 30});
    
    Status s = vector_move(res, v);
    T_ASSERT_EQ("move status", s, STATUS_OK);
    
    int expected[] = {11, 22, 33};
    T_ASSERT("move result", int_vec_eq(res, expected, 3));
    
    vector_destroy(res); vector_destroy(v);
}

static void test_vector_move_double(void) {
    printf("\n[12] Move (res += v) double:\n");
    
    Vector* res = make_double_vec(3, (double[]){0.1, 0.2, 0.3});
    Vector* v = make_double_vec(3, (double[]){1.0, 2.0, 3.0});
    
    Status s = vector_move(res, v);
    T_ASSERT_EQ("move double status", s, STATUS_OK);
    
    double expected[] = {1.1, 2.2, 3.3};
    T_ASSERT("move double result", double_vec_eq(res, expected, 3));
    
    vector_destroy(res); vector_destroy(v);
}

static void test_vector_move_errors(void) {
    printf("\n[13] Errors move:\n");
    
    Vector* a = make_int_vec(3, (int[]){1,2,3});
    Vector* b = make_double_vec(3, (double[]){1,2,3});
    
    T_ASSERT_EQ("move NULL", vector_move(NULL, a), ERR_NULL_PTR);
    T_ASSERT_EQ("move type mismatch", vector_move(a, b), ERR_TYPE_MISMATCH);
    
    Vector* c = make_int_vec(2, (int[]){1,2});
    T_ASSERT_EQ("move size mismatch", vector_move(a, c), ERR_SIZE_MISMATCH);
    
    vector_destroy(a); vector_destroy(b); vector_destroy(c);
}

static void test_vector_dot_product_int(void) {
    printf("\n[14] Dot product int:\n");
    
    Vector* a = make_int_vec(3, (int[]){1, 2, 3});
    Vector* b = make_int_vec(3, (int[]){4, 5, 6});
    int result = 0;
    
    T_ASSERT_EQ("dot(NULL,b,&r)", vector_dot_product(NULL, b, &result), ERR_NULL_PTR);
    T_ASSERT_EQ("dot(a,NULL,&r)", vector_dot_product(a, NULL, &result), ERR_NULL_PTR);
    T_ASSERT_EQ("dot(a,b,NULL)", vector_dot_product(a, b, NULL), ERR_NULL_PTR);
    
    Status s = vector_dot_product(a, b, &result);
    T_ASSERT_EQ("dot status", s, STATUS_OK);
    T_ASSERT_EQ("dot result (1*4+2*5+3*6)", result, 32);
    
    int result2 = 0;
    vector_dot_product(b, a, &result2);
    T_ASSERT_EQ("dot commutative", result, result2);
    
    Vector* zero = make_int_vec(3, (int[]){0,0,0});
    int dot_zero = -1;
    vector_dot_product(a, zero, &dot_zero);
    T_ASSERT_EQ("dot with zero vector", dot_zero, 0);
    
    vector_destroy(a); vector_destroy(b); vector_destroy(zero);
}

static void test_vector_dot_product_double(void) {
    printf("\n[15] Dot product double:\n");
    
    Vector* a = make_double_vec(3, (double[]){1.0, 2.0, 3.0});
    Vector* b = make_double_vec(3, (double[]){1.0, 1.0, 1.0});
    double result = 0.0;
    
    Status s = vector_dot_product(a, b, &result);
    T_ASSERT_EQ("dot double status", s, STATUS_OK);
    T_ASSERT_NEAR("dot double result", result, 6.0, 1e-9);
    
    double result2 = 0.0;
    vector_dot_product(b, a, &result2);
    T_ASSERT_NEAR("dot double commutative", result, result2, 1e-9);
    
    vector_destroy(a); vector_destroy(b);
}

static void test_vector_dot_product_errors(void) {
    printf("\n[16] Dot product errors:\n");
    
    Vector* a_int = make_int_vec(3, (int[]){1,2,3});
    Vector* a_dbl = make_double_vec(3, (double[]){1,2,3});
    int res = 0;
    
    T_ASSERT_EQ("dot type mismatch", vector_dot_product(a_int, a_dbl, &res), ERR_TYPE_MISMATCH);
    
    Vector* b_small = make_int_vec(2, (int[]){1,2});
    T_ASSERT_EQ("dot size mismatch", vector_dot_product(a_int, b_small, &res), ERR_SIZE_MISMATCH);
    
    vector_destroy(a_int); vector_destroy(a_dbl); vector_destroy(b_small);
}

static void test_edge_cases(void) {
    printf("\n[17] Edge cases:\n");
    
    TypeInfo* ti = get_int_type_info();
    
    Vector* empty = vector_create(ti, 0);
    T_ASSERT_NOT_NULL("empty vector created", empty);
    T_ASSERT_EQ("empty size", empty->size, 0);
    
    int val = 42;
    T_ASSERT_EQ("set empty", vector_set(empty, &val, 0), ERR_INDEX_OUT_OF_BOUNDS);
    vector_destroy(empty);
    
    Vector* single = make_int_vec(1, (int[]){-5});
    T_ASSERT_EQ("single size", single->size, 1);
    T_ASSERT_EQ("single value", *(int*)vector_get(single, 0), -5);
    
    Vector* dup = make_int_vec(2, (int[]){7, -3});
    Vector* sum = vector_create(ti, 2);
    vector_add(sum, dup, dup);
    int expected[] = {14, -6};
    T_ASSERT("add same vector", int_vec_eq(sum, expected, 2));
    vector_destroy(dup); vector_destroy(sum);
    
    Vector* v1 = make_int_vec(1, (int[]){6});
    Vector* v2 = make_int_vec(1, (int[]){7});
    int dot = 0;
    vector_dot_product(v1, v2, &dot);
    T_ASSERT_EQ("dot single element", dot, 42);
    vector_destroy(v1); vector_destroy(v2);
    
    Vector* neg = make_int_vec(3, (int[]){-1, -2, -3});
    Vector* pos = make_int_vec(3, (int[]){1, 2, 3});
    Vector* sum2 = vector_create(ti, 3);
    vector_add(sum2, neg, pos);
    int zeros[] = {0, 0, 0};
    T_ASSERT("neg+pos=zero", int_vec_eq(sum2, zeros, 3));
    vector_destroy(neg); vector_destroy(pos); vector_destroy(sum2);
}


void run_all_tests(void) {    
    t_passed = t_failed = t_total = 0;
    
    /* 1. Кольцо (TypeInfo) */
    test_typeinfo_factories();
    test_ring_int_operations();
    test_ring_double_operations();
    
    /* 2. Базовые операции вектора */
    test_vector_create_destroy();
    test_vector_set_get();
    test_vector_make_double();
    test_vector_print();
    
    /* 3. Векторные операции с проверкой кольца */
    test_vector_add_int();
    test_vector_add_double();
    test_vector_add_errors();
    test_vector_move_int();
    test_vector_move_double();
    test_vector_move_errors();
    test_vector_dot_product_int();
    test_vector_dot_product_double();
    test_vector_dot_product_errors();
    
    /* 4. Граничные случаи */
    test_edge_cases();
    
    printf("All:  %3d\n", t_total);
    printf("Done: %3d\n", t_passed);
    printf("Fall: %3d\n", t_failed);
    printf("Coverage: %3d%%\n", t_total ? (t_passed * 100 / t_total) : 0);
}