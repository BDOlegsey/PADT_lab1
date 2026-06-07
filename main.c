#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "vector.h"
#include "tests.c"

Vector *vecA = NULL, *vecB = NULL;

static void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void make_vector(const int type) {
    Vector *temp = (type == 0 ? vecA : vecB);
    if (temp) vector_destroy(temp);
    printf("Type %c: 1-int, 2-double: ", (type == 0 ? 'A' : 'B'));

    int t;
    scanf("%d", &t);
    clear_input();
    temp = vector_create((t == 1) ? get_int_type_info() : get_double_type_info(), 4);
    if (!temp) {
        printf("Error\n");
        return;
    }

    printf("A has maked (%s)\n", temp->type_info->name);
    return;
}

static void check_error(const int type, const Status status, const void *res) {
    switch (status) {
        case ERR_NULL_PTR:
            printf("You need to make both vectors\n");
            break;

        case ERR_TYPE_MISMATCH:
            printf("Error: diff types (%s vs %s)\n", vecA->type_info->name, vecB->type_info->name);
            break;

        case ERR_SIZE_MISMATCH:
            printf("Error: diff size (%llu vs %llu)\n", vecA->size, vecB->size);
            break;

        case ERR_MEMORY:
            printf("Memory error\n");
            break;

        default:
            printf("Result: ");
            if (type == 1)
                vecA->type_info->print(res);
            else
                vector_print(res);
    }
}

int main(void) {
    printf("--------------\n");

    int choice;

    while (1) {
        printf("\n1. Tests\n2. Make A\n3. Make B\n4. Fill\n5. Show\n6. Add\n7. Scalar\n8. Move\n0. Exit\n> ");
        
        if (scanf("%d", &choice) != 1) {
            clear_input();
            continue;
        }
        clear_input();
        
        switch (choice) {
            case 1:
                run_all_tests();
                break;

            case 2:
                make_vector(0);
                break;
                
            case 3:
                make_vector(1);
                break;

            case 4: {
                Vector* target = NULL;
                printf("Vector (1-A, 2-B): ");

                int v;
                scanf("%d", &v);
                clear_input();
                target = (v == 1) ? vecA : vecB;
                if (!target) {
                    printf("You need to make a vector\n");
                    break;
                }
                
                printf("Size: ");
                size_t n;
                scanf("%zu", &n);
                clear_input();

                target->size = 0;
                for (size_t i = 0; i < n; i++) {
                    if (target->type_info == get_int_type_info()) {
                        int val;
                        scanf("%d", &val);
                        vector_set(target, &val, i);
                    } else {
                        double val;
                        scanf("%lf", &val);
                        vector_set(target, &val, i);
                    }
                    clear_input();
                }
                
                printf("Filled\n");
                break;
            }
            
            case 5:
                printf("A: "); vector_print(vecA);
                printf("B: "); vector_print(vecB);
                break;
                
            case 6:
                Vector* res = vector_create(vecA->type_info, vecA->size);
                Status status_add = vector_add(res, vecA, vecB);
                check_error(0, status_add, res);
                vector_destroy(res);
                break;
                
            case 7:
                void* scalar = malloc(vecA->type_info->element_size);
                vecA->type_info->zero(scalar);
                Status status_product = vector_dot_product(vecA, vecB, scalar);
                check_error(1, status_product, scalar);
                free(scalar);
                break;
            case 8:
                Status status_move = vector_move(vecA, vecB);
                check_error(2, status_move, vecA);
                vector_destroy(res);
                break;
            case 0:
                vector_destroy(vecA);
                vector_destroy(vecB);
                printf("Exit\n");
                return 0;
                
            default:
                printf("Wrong chose\n");
        }
    }
}