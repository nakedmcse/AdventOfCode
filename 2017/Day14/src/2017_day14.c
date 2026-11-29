// 2017 AoC Day 14
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct vec2 {
    int x, y;
} vec2;

int process(int n[], int nlen, int pos, int len, int skip) {
    for (int i = 0; i < len / 2; i++) {
        const int a = (pos + i) % nlen;
        const int b = (pos + len - 1 - i) % nlen;
        const int t = n[a];
        n[a] = n[b];
        n[b] = t;
    }
    return pos + len + skip;
}

void denseHash(const int sparseHash[256], int denseHash[16]) {
    for (int i = 0; i < 16; i++) {
        int base = sparseHash[i*16];
        for (int j = (i*16)+1; j < (i*16)+16; j++) base ^= sparseHash[j];
        denseHash[i] = base;
    }
}

char *knotHash(const char *input) {
    int len = strlen(input);

    // Initialize - chars to int list + 17, 31, 73, 47, 23
    int *n = (int *) malloc((len+5) * sizeof(int));
    int i;
    for (i = 0; i < len; i++) n[i] = (int)input[i];
    n[i++] = 17; n[i++] = 31; n[i++] = 73; n[i++] = 47; n[i++] = 23;

    int numberList[256] = {0};
    for (int l = 0; l < 256; l++) numberList[l] = l;

    // Run 64 rounds on it
    int currentPos = 0;
    int skip = 0;
    for (int j = 0; j < 64; j++) {
        for (int k = 0; k < len+5; k++) {
            currentPos = process(numberList, 256, currentPos,n[k], skip);
            skip++;
        }
    }

    // Convert to dense hash
    int dHash[16] = {0};
    denseHash(numberList, dHash);

    // Return hex of dense hash
    char *result = (char *) malloc(33 * sizeof(char));
    for (int j = 0; j < 16; j++) {
        sprintf(result + (j*2), "%02x", dHash[j]);
    }
    result[32] = '\0';
    return result;
}

void floodfill(int grid[128][128], int x, int y, int replacement) {
    if (x < 0 || x >= 128 || y < 0 || y >= 128) return;
    const int target = grid[y][x];
    if (target == replacement || target != 1) return;

    vec2 *stack = calloc(128 * 128, sizeof(vec2));
    if (stack == NULL) return;

    int stackPos = 0;
    stack[stackPos].x = x; stack[stackPos].y = y;
    stackPos++;
    while (stackPos > 0) {
        int cx = stack[--stackPos].x, cy = stack[stackPos].y;
        if (cx < 0 || cx >= 128 || cy < 0 || cy >= 128) continue;
        if (grid[cy][cx] != target) continue;

        grid[cy][cx] = replacement;

        stack[stackPos].x = cx+1; stack[stackPos++].y = cy;
        stack[stackPos].x = cx-1; stack[stackPos++].y = cy;
        stack[stackPos].x = cx; stack[stackPos++].y = cy+1;
        stack[stackPos].x = cx; stack[stackPos++].y = cy-1;
    }
    free(stack);
}

int hexToInt(const char input) {
    if (input >= '0' && input <= '9') return (input - '0');
    if (input >= 'a' && input <= 'f') return (input - 'a' + 10);
}

int part1(char **rows) {
    int sum = 0;
    for (int i = 0; i < 128; i++) {
        for (int j = 0; j < strlen(rows[i]); j++) {
            int c = hexToInt(rows[i][j]);
            for (int k = 7; k >= 0; k--) sum += (c >> k) & 1;
        }
    }
    return sum;
}

int part2(char **rows) {
    int sum = 0;
    int map[128][128];
    for (int i = 0; i < 128; i++) {
        for (int j = 0; j < strlen(rows[i]); j++) {
            int c = hexToInt(rows[i][j]);
            for (int k = 3; k >= 0; k--) map[i][(j*4)+(3-k)] = (c >> k) & 1;
        }
    }
    for (int i = 0; i < 128; i++) {
        for (int j = 0; j < 128; j++) {
            const int island = sum + 128;
            floodfill(map, j, i, island);
            if (map[i][j] == island) sum++;
        }
    }
    return sum;
}

int main(void) {
    const char *base = "jxqlasbh";
    char *rows[128];
    for (int i = 0; i < 128; i++) {
        char buffer[256];
        sprintf(buffer, "%s-%d", base, i);
        rows[i] = knotHash(buffer);
    }
    printf("Part 1 Used: %d, Part 2 Islands: %d\n", part1(rows), part2(rows));
    return 0;
}
