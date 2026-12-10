#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

static int is_little_endian(void){
        uint32_t test = 1;
        return *(unsigned char *)&test == 1;
}

static unsigned char *byte_ptr(uint32_t *num, int n){
        unsigned char *p = (unsigned char *)num;
        int index = is_little_endian() ? (n - 1) : (int)(sizeof(uint32_t) - n);
        return p + index;
}

int main(void){
        uint32_t a, b;

        printf("Please enter First number (a): ");
        if (scanf("%" SCNu32, &a) != 1) return 1;
        printf("Please enter Second number (b): ");
        if (scanf("%" SCNu32, &b) != 1) return 1;

        uint32_t original_a = a;

        unsigned char a_byte2 = *byte_ptr(&a, 2);

        unsigned char b_byte3 = *byte_ptr(&b, 3);

        unsigned char sum = (unsigned char)((a_byte2 + b_byte3) & 0xFF);

        *byte_ptr(&a, 4) = sum;

        printf("\nThe system: %s\n", is_little_endian() ? "Little-endian" : "Big-endian");
        printf("2nd byte of a: %u (0x%02X)\n", a_byte2, a_byte2);
        printf("3rd byte of b: %u (0x%02X)\n", b_byte3, b_byte3);
        printf("Sum: %u (0x%02X)\n", sum, sum);
        printf("\nInitial value of a: %" PRIu32 " (0x%08" PRIX32 ")\n", original_a, original_a);
        printf("Changed value of a: %" PRIu32 " (0x%08" PRIX32 ")\n", a, a);

        return 0;
}
