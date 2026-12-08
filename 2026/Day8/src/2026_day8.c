// 2026 AoC Day 8
#include <stdio.h>
#include <string.h>
#include <math.h>

char getChar(const char *seed, size_t index) {
    const size_t len = strlen(seed);
    while (index >= len) {
        const size_t n = (size_t)ceil((sqrt(1 + 8 * (double)(index - len + 1)) - 1) / 2);
        const size_t prevLen = len + (n * (n - 1)) / 2;
        const size_t offset = index - prevLen;
        index = 2 * n - 2 - offset;
    }
    return seed[index];
}

int main(void) {
    const size_t targetStart = 1392-1;  // bullshit 1 indexing
    const int targetLength = 16;
    const char *seed = "bvkfpthd";

    char part1[17], part2[17];
    memset(part1, 0, 17);
    memset(part2, 0, 17);

    for (int i = 0; i < targetLength; i++) {
        part1[i] = getChar(seed, targetStart + i);
        part2[i] = getChar(seed, targetStart + i + 100000000000000);
    }

    printf("Part 1 pass: %s, Part 2 pass:%s\n", part1, part2);
    return 0;
}