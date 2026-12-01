#include <stdio.h>
#include "secure.h"
#include <string.h>
#include <stdlib.h>
#include <assert.h>

int safe_copy(char *dst, size_t dst_sz, const char *src) {
    if (dst == NULL || dst_sz == 0) {
        return 1;
    }

    if (src == NULL) {
        dst[0] = '\0';
        return 2;
    }

    size_t last_index = dst_sz - 1;

    strncpy(dst, src, last_index);

    // Termination needs to come before truncation, which is precisely the scenario we would need a terminator.
    dst[last_index] = '\0';

    //Truncation check
    if (strlen(src) >= dst_sz) {
        return 3;
    }



    return 0;
}
int safe_concat(char *dst, size_t dst_sz, const char *src) {
    if  (dst == NULL || dst_sz == 0 || src == NULL) {
        return 1;
    }

    char *terminator = memchr(dst, '\0', dst_sz);


    if (terminator == NULL) {
        dst[dst_sz - 1] = '\0';
        return 1;
    }

    size_t dest_len = terminator - dst;

    size_t remaining_space = dst_sz - dest_len - 1;
    strncat(dst, src, remaining_space);

    //Truncation check
    if (strlen(src) > remaining_space) {
        return 3;
    }

    return 0;
}

void free_pointer(int **ptr) {
    if (ptr == NULL || *ptr == NULL) {
        return;
    }

    free(*ptr);
    *ptr = NULL;
}

int demonstrate_ownership(void) {
    int *dynamic_array = malloc(10 * sizeof(int));

    if (dynamic_array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    for(int i = 0; i < 10; i++) {
        dynamic_array[i] = i * 10;
        printf("dynamic_array[%d]: %d\n", i, dynamic_array[i]);
    }

    free(dynamic_array);
    // Demonstration of using a pointer that was previously freed
    // dynamic_array[1] = 5;

    dynamic_array = NULL;

    int *zero_array = calloc(10, sizeof(int));

    if (zero_array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    printf("Before freeing: zero_array[1] = %d\n", zero_array[1]);

    free_pointer(&zero_array);

    if (zero_array == NULL) {
        printf("Array was freed successfully.\n");
    }

    return 0;

}

void test_safe_copy(void) {
    char dst[10];

    int result = safe_copy(dst, sizeof(dst), "Hello");

    assert(result == 0);
    assert(strcmp(dst, "Hello") == 0);

    result = safe_copy(dst, sizeof(dst), "Hello World");

    assert(result == 3);
    assert(strcmp(dst, "Hello Wor") == 0);
}

void test_safe_concat(void) {

    char dst[20] = "Hello";

    int result = safe_concat(dst, sizeof(dst), " World");

    assert(result == 0);
    assert(strcmp(dst, "Hello World") == 0);

    char small_dst[10] = "Hello";

    result = safe_concat(small_dst, sizeof(small_dst), " World");

    assert(result == 3);
    assert(small_dst[9] == '\0');
    assert(strcmp(small_dst, "Hello Wor") == 0);

}