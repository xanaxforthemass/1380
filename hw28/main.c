#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "secure.h"


int main(void) {
    char birthday[50] = "Happy Birthday";
    char more_birthday[] = " to you! Happy birthday to you!";

    char buffer1[20];
    char buffer2[10];
    char buffer3[50];

    safe_copy(buffer1, sizeof(buffer1), birthday);



    safe_copy(buffer3, sizeof(buffer3), birthday);

    int truncated_example = safe_copy(buffer2, sizeof(buffer2), birthday);

    printf("Copying \"Happy Birthday\" to buffer1 (size 20): %s\n", buffer1);
    printf("Copying \"Happy Birthday\" to buffer2 (size 10): %s\n", buffer2);

    printf("return value of truncated copy: %d\n", truncated_example);

    printf("Null test: %d\n", safe_copy(buffer2, sizeof(buffer2), NULL));
    printf("Zero-size test: %d\n", safe_copy(buffer2, 0, birthday));

    printf("Program did not crash!\n");

    printf("Original string: %s\n", birthday);
    printf("String to concatenate: %s\n", more_birthday);

    safe_concat(birthday, sizeof(birthday), more_birthday);
    printf("Concatenated string: %s\n", birthday);

    printf("concatenation null test: %d\n", safe_concat(buffer2, sizeof(buffer2), NULL));
    printf("Program did not crash!\n");

    if (demonstrate_ownership() != 0) {
        return 1;
    }

    test_safe_copy();
    test_safe_concat();
    
    printf("All tests passed!\n");

    return 0;
}