// 2026 AoC Day 2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int distance(const char current, const char next, const char *order) {
    int cidx, nidx = 0;
    const int orderlen = (int)strlen(order);
    for (cidx = 0; cidx < orderlen; cidx++) { if (current == order[cidx]) break; }
    for (nidx = 0; nidx < orderlen; nidx++) { if (next == order[nidx]) break; }
    return nidx - cidx > 0 ? nidx - cidx : 6 + (nidx - cidx);
}

int compare(const void* a, const void* b) {
    const char *order = "rvbgyo";
    const char c1 = *(const char*)a;
    const char c2 = *(const char*)b;
    int c1idx = 0, c2idx = 0;
    const int orderlen = (int)strlen(order);
    for (c1idx = 0; c1idx < orderlen; c1idx++) { if (c1 == order[c1idx]) break; }
    for (c2idx = 0; c2idx < orderlen; c2idx++) { if (c2 == order[c2idx]) break; }
    return c1idx - c2idx;
}

int main(void) {
    const char *order = "roygbv";
    char buffer[20000];
    FILE *fp = fopen("../input.txt", "r");
    if (!fp) return EXIT_FAILURE;
    fgets(buffer, 20000, fp);
    fclose(fp);

    int part1 =0, part2 = 0;
    char current = 'r';
    for (int i = 0; i < strlen(buffer); i++) {
        part1 += distance(current, buffer[i], order);
        current = buffer[i];
    }
    qsort(buffer, strlen(buffer), sizeof(char), compare);
    current = 'r';
    for (int i = 0; i < strlen(buffer); i++) {
        part2 += distance(current, buffer[i], order);
        current = buffer[i];
    }
    printf("Part 1 Distance: %d, Part 2 Distance: %d\n", part1, part2);
    return 0;
}
