// 2026 AoC Day 3
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int countSquares(char g[141][141], int x, int y, bool rotated) {
    int count = 0;
    if (x > 140 || y > 140 || x < 0 || y < 0) return 0;
    if (g[y][x] != '#') return 0;

    for (int dx = 1; dx < 141-x; dx++) {
        for (int dy = 0; dy < 141-y-dx; dy++) {
            if (
                y + dy < 141 && x + dx < 141 &&
                y + dx < 141 && x - dy < 141 && x - dy >= 0 &&
                y + dy + dx < 141 && x + dx -dy < 141 && x + dx - dy >= 0 &&
                g[y + dy][x + dx] == '#' &&
                g[y + dx][x - dy] == '#' &&
                g[y + dy + dx][x + dx - dy] == '#'
            ) {
                count++;
            }
            if (!rotated) break;
        }
    }
    return count;
}

int main(void) {
    int x = 0, y = 0, part1 = 0, part2 = 0;
    char grid[141][141];
    char buffer[142];
    memset(grid, 0, sizeof(grid));
    memset(buffer, 0, sizeof(buffer));

    FILE *fp = fopen("../input.txt", "r");
    if (!fp) return EXIT_FAILURE;
    while (fgets(buffer, 143, fp)) {
        strncpy(grid[y++], buffer, 141);
    }
    fclose(fp);

    for (x = 0; x < 141; x++) {
        for (y = 0; y < 141; y++) {
            part1 += countSquares(grid, x, y, false);
            part2 += countSquares(grid, x, y, true);
        }
    }
    printf("Part 1 count: %d, Part 2 count: %d\n", part1, part2);
    return 0;
}
