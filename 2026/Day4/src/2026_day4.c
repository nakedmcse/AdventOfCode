// 2026 AoC Day 4
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char *join(char *s[], int count) {
    size_t len = 0;
    for (int i = 0; i < count; i++) len += strlen(s[i]);
    char *t = (char *) malloc(len+1);
    if (t == NULL) return NULL;

    size_t pos = 0;
    for (int i = 0; i < count; i++) {
        size_t slen = strlen(s[i]);
        memcpy(t+pos, s[i], slen);
        pos += slen;
    }
    t[pos] = '\0';
    return t;
}

int codeCost(const char *s) {
    for (int cost = 1; cost <= strlen(s); cost++) {
        char pattern[cost];
        memset(pattern, '?', cost);
        bool valid = true;
        for (int i = 0; i < strlen(s); i++) {
            if (s[i] == '?') continue;
            int pos = i % cost;
            if (pattern[pos] != '?' && pattern[pos] != s[i]) {
                valid = false;
                break;
            }
            pattern[pos] = s[i];
        }
        if (valid) return cost;
    }
    return 1;
}

int main(void) {
    char *codes[4000];
    memset(codes, 0, sizeof(codes));
    char *part2code = NULL;
    int codesCount = 0, part1 = 0, part2 = 0;
    char buffer[1024];

    FILE* fp = fopen("../input.txt", "r");
    while (fgets(buffer, 1024, fp) != NULL) {
        char *target = calloc(strlen(buffer), sizeof(char));
        if (target == NULL) return EXIT_FAILURE;
        strncpy(target, buffer, strlen(buffer)-1);
        codes[codesCount++] = target;
    }
    fclose(fp);

    for (int i = 0; i < codesCount; i++) {
        part1 += codeCost(codes[i]);
    }
    part2code = join(codes, codesCount);
    part2 = codeCost(part2code);

    printf("Part 1 cost: %d Part 2 cost: %d\n", part1, part2);
    return 0;
}