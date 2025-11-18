#include <stdio.h>
#include "archead.h"

int main() {
    printf("sizeof(struct archive_header) = %zu\n", sizeof(struct archive_header));
    printf("sizeof(long) = %zu\n", sizeof(long));
    printf("sizeof(unsigned long) = %zu\n", sizeof(unsigned long));
    printf("sizeof(uint32_t) = %zu\n", sizeof(uint32_t));
    printf("sizeof(int16_t) = %zu\n", sizeof(int16_t));
    printf("sizeof(uint16_t) = %zu\n", sizeof(uint16_t));
    printf("Read size should be: %zu\n", sizeof(struct archive_header) - sizeof(long));
    return 0;
}
