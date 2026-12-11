// 2026 AoC Day 10
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct point {
    int x,y;
} point;

typedef struct state {
    point p;
    long steps;
} state;

typedef struct area {
    char data[120][120];
    int width, height;
} area;

void findChar(area *a, char c, point *p, int maxPoints) {
    int points = 0;
    for (int y = 0; y < a->height; y++) {
        for (int x = 0; x < a->width; x++) {
            if (a->data[y][x] == c) {
                p[points].x = x; p[points].y = y;
                points++;
                if (points >= maxPoints) break;
            }
        }
        if (points >= maxPoints) break;
    }
}

long bfs(area *a, point start) {
    const point dirs[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    bool visited[120][120] = {false};
    state queue[120*120] = {0};
    int head = 0, tail = 0;

    queue[tail++].p = start;
    visited[start.y][start.x] = true;
    while (head < tail) {
        const state current = queue[head++];
        if (a->data[current.p.y][current.p.x] == 'S') return current.steps;

        for (int d = 0; d < 4; d++) {
            const int dx = current.p.x + dirs[d].x;
            const int dy = current.p.y + dirs[d].y;
            if (a->data[dy][dx] == '#' || visited[dy][dx]) continue;
            visited[dy][dx] = true;
            queue[tail].p.x = dx; queue[tail].p.y = dy; queue[tail++].steps = current.steps+1;
        }
    }

    return -1;
}

long part1solve(area a[5], int areaCount) {
    long product = 1;
    for (int c = 0; c < areaCount; c++) {
        point starts[20] = {0};
        findChar(&a[c], '@', starts, 20);
        long areaSum = 0;
        for (int s = 0; s < 20; s++) {
            if (starts[s].x == 0 && starts[s].y == 0) break;
            areaSum += bfs(&a[c], starts[s]);
        }
        product *= areaSum;
    }
    return product;
}

int main(void) {
    int x = 0, y = 0, areaCount = 0;
    long part1 = 0, part2 = 0;
    area areas[5] = {0};

    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return EXIT_FAILURE;
    while (areaCount < 5 && fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (buffer[0] == '\n' || buffer[0] == 0) {
            areas[areaCount].height = y;
            areaCount++;
            continue;
        }
        if (areas[areaCount].width == 0) {
            size_t bufLen = strlen(buffer);
            if (bufLen > 0 && buffer[bufLen - 1] == '\n') areas[areaCount].width = (int)bufLen - 1;
            else areas[areaCount].width = (int)bufLen;
            y = 0;
        }
        strncpy(areas[areaCount].data[y], buffer, areas[areaCount].width);
        y++;
    }
    areas[areaCount++].height = y;
    fclose(fp);

    part1 = part1solve(areas, areaCount);

    printf("Part 1 Product: %lu, Part 2 Product: %lu\n", part1, part2);
    return 0;
}
