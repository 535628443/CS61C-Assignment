/* Include the system headers we need */
#include <stdlib.h>
#include <stdio.h>

/* Include our header */
#include "vector.h"

/* Define what our struct is */
struct vector_t {
    size_t size;
    int *data;
};

/* Utility function to handle allocation failures. In this
   case we print a message and exit. */
static void allocation_failed() {
    fprintf(stderr, "Out of memory.\n");
    exit(1);
}

/* Bad example of how to create a new vector */
vector_t *bad_vector_new() {
    /* Create the vector and a pointer to it */
    vector_t *retval, v;
    retval = &v;

    /* Initialize attributes */
    retval->size = 1;
    retval->data = malloc(sizeof(int));
    if (retval->data == NULL) {
        allocation_failed();
    }

    retval->data[0] = 0;
    return retval;
}

/* Another suboptimal way of creating a vector */
vector_t also_bad_vector_new() {
    /* Create the vector */
    vector_t v;

    /* Initialize attributes */
    v.size = 1;
    v.data = malloc(sizeof(int));
    if (v.data == NULL) {
        allocation_failed();
    }
    v.data[0] = 0;
    return v;
}

/* Create a new vector with a size (length) of 1
   and set its single component to zero... the
   RIGHT WAY */
vector_t *vector_new() {
    /* Declare what this function will return */
    vector_t *retval;

    /* 在 heap 上分配内存 */
    retval = malloc(sizeof(vector_t));

    /* 检查内存是否分配成功 */
    if (retval == NULL) {
        allocation_failed();
    }

    /* Initialize attributes */
    retval->size = 1;
    retval->data = malloc(sizeof(int));

    /* 检查 data 的内存是否分配成功 */
    if (retval->data == NULL) {
        free(retval); // 结构体已经占了内存，如果 data 分配内存失败了，必须把结构体退还，避免泄漏
        allocation_failed();
    }

    /* 第一个元素初始化为 0 */
    retval->data[0] = 0; // 相当于 *(retval->data + 0)

    /* and return... */
    return retval;
}

/* Return the value at the specified location/component "loc" of the vector */
int vector_get(vector_t *v, size_t loc) {

    /* If we are passed a NULL pointer for our vector, complain about it and exit. */
    if(v == NULL) {
        fprintf(stderr, "vector_get: passed a NULL vector.\n");
        abort();
    }

    /* If the requested location is higher than we have allocated, return 0.
     * Otherwise, return what is in the passed location.
     */
    if (loc < v->size) {
        return v->data[loc];
    } else {
        return 0;
    }
}

/* Free up the memory allocated for the passed vector.
   Remember, you need to free up ALL the memory that was allocated. */
void vector_delete(vector_t *v) {
    if (v != NULL) {
        free(v->data); // 1. 先释放内部的动态 int 数组
        free(v);       // 2. 再释放 vector_t 结构体本身
    }
}

/* Set a value in the vector. If the extra memory allocation fails, call
   allocation_failed(). */
void vector_set(vector_t *v, size_t loc, int value) {
    /* What do you need to do if the location is greater than the size we have
     * allocated?  Remember that unset locations should contain a value of 0.
     */
    if (v == NULL) {
        allocation_failed();
    }

    if (loc >= v->size) {
        size_t new_size = loc + 1; // 至少要能装下下标为 loc 的元素
        int * new_data = realloc(v->data, new_size * sizeof(int));

        if(new_data == NULL) {
            allocation_failed();
        }
        v->data = new_data;

        /* 把分配的内存的随机值重置为 0 */
        for (size_t i = v->size; i < new_size; i++) {
            v->data[i] = 0;
        }
        v->size = new_size;
    }
    v->data[loc] = value;
}
