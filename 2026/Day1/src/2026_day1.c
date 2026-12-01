// 2026 AoC Day 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct counter {
    int value, count;
} counter;

void setValue(counter* c, int value) {
    c[value].value = value;
    c[value].count++;
}

int compare_asc(const void* a, const void* b) {
    const counter* c1 = (const counter*)a;
    const counter* c2 = (const counter*)b;
    return c1->count - c2->count;
}

int compare_desc(const void* a, const void* b) {
    const counter* c1 = (const counter*)a;
    const counter* c2 = (const counter*)b;
    return c2->count - c1->count;
}

int main(void) {
    counter counters[1000];
    memset(counters, 0, sizeof(counters));

    char buffer[32];
    FILE* fp = fopen("../input.txt", "r");
    if (fp == NULL) return EXIT_FAILURE;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        int readVal = 0;
        sscanf(buffer, "%d", &readVal);
        setValue(counters, readVal);
    }
    fclose(fp);

    qsort(counters, 1000, sizeof(counter), compare_desc);
    int part1val = counters[0].value * counters[1].value * counters[2].value;
    int offset = 0;
    for (offset=0; offset < 1000 && counters[offset].value != 0; offset++) {};
    int part2val = counters[offset-1].value * counters[offset-2].value * counters[offset-3].value;
    printf("Part 1: %d, Part 2: %d\n", part1val, part2val);
    return 0;
}
