#ifndef SECURE_H
#define SECURE_H


int safe_copy(char *dst, size_t dst_sz, const char *src);
int safe_concat(char *dst, size_t dst_sz, const char *src);
void free_pointer(int **ptr);
int demonstrate_ownership(void);
void test_safe_copy(void);
void test_safe_concat(void);

#endif 