#include <stdio.h>
#include <stdlib.h>

#define BITS 32

unsigned int *arr;
int n;

void set(int i) {
    if (i < 0 || i >= n) return;
    arr[i / BITS] |= (1u << (i % BITS));
}

void reset(int i) {
    if (i < 0 || i >= n) return;
    arr[i / BITS] &= ~(1u << (i % BITS));
}

int get(int i) {
    if (i < 0 || i >= n) return 0;
    return (arr[i / BITS] >> (i % BITS)) & 1;
}

int main(void) {
    printf("Քանի՞ լամպ: ");
    scanf("%d", &n);

    int rows = (n + BITS - 1) / BITS;
    arr = calloc(rows, sizeof(unsigned int));
    if (arr == NULL) {
        printf("Հիշողություն չկա\n");
        return 1;
    }
    printf("%d լամպի համար ստեղծվեց %d շարք\n", n, rows);

    set(39);
    set(42);
    reset(42);
    set(0);
    set(6);
    reset(6);
    printf("%d %d %d %d\n", get(39), get(42), get(0), get(6));

    free(arr);
    return 0;
}
