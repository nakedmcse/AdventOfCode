// 2026 AoC Day 6
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct point {
    int x, y;
} point;

typedef struct light {
    int links[4];
    point coords;
} light;

void fullyLink(light *l, const int count) {
    for (int i = 1; i <= count; i++) {
        for (int j = 0; j < 4; j++) {
            const int outboundLink = l[i].links[j];
            if (outboundLink == 0) continue;
            for (int k = 0; k < 4; k++) {
                if (l[outboundLink].links[k] == i) break;
                if (l[outboundLink].links[k] == 0) {
                    l[outboundLink].links[k] = i;
                    break;
                }
            }
        }
    }
}

void findCorners(const light *l, const int count, int *corners) {
    int corner = 0;
    for (int i = 1; i <= count; i++) {
        int links = 0;
        for (links = 0; links < 4; links++) if (l[i].links[links] == 0) break;
        if (links == 2) corners[corner++] = i;
        if (corner == 4) break;
    }
}

void distanceFrom(const light *l, int *distances, int start) {
    int queue[10000];
    int index = 0;
    memset(queue, 0, sizeof(queue));
    queue[index++] = start;
    distances[start] = 0;
    while (index > 0) {
        const int link = queue[0];
        memmove(&queue[0], &queue[1], (index - 1) * sizeof(int));
        index--;
        for (int i = 0; i < 4; i++) {
            const int outboundLink = l[link].links[i];
            if (outboundLink == 0) break;
            if (distances[outboundLink] != -1) continue;
            distances[outboundLink] = distances[link] + 1;
            queue[index++] = outboundLink;
        }
    }
}

int findCenterId(const light *l, const int count, const int *corners) {
    int centerId = 0;
    int distanceFromCorners[4][10000];

    memset(distanceFromCorners, -1, sizeof(distanceFromCorners));
    for (int i = 0; i < 4; i++) distanceFrom(l, distanceFromCorners[i], corners[i]);

    for (int i = 1; i <= count; i++) {
        if (distanceFromCorners[0][i] == -1 || distanceFromCorners[1][i] == -1 ||
            distanceFromCorners[2][i] == -1 || distanceFromCorners[3][i] == -1) continue;
        if (distanceFromCorners[0][i] == distanceFromCorners[1][i] &&
            distanceFromCorners[1][i] == distanceFromCorners[2][i] &&
            distanceFromCorners[2][i] == distanceFromCorners[3][i]
            ) {
            centerId = i;
            break;
        }
    }
    return centerId;
}

point findLocation(const light *l, const int *corners, const int target) {
    int distances[4][10000];
    memset(distances, -1, sizeof(distances));

    int a = 0, b = 0;
    int dx = l[2].coords.x - l[1].coords.x;
    int dy = l[2].coords.y - l[1].coords.y;

    for (int i = 0; i < 4; i++) {
        distanceFrom(l, distances[i], corners[i]);
        int diff = distances[i][2] - distances[i][1];
        if (diff == dy + dx) a = distances[i][target] - distances[i][1];
        if (diff == dy - dx) b = distances[i][target] - distances[i][1];
    }

    return (point){.x = l[1].coords.x + (a - b) / 2, .y = l[1].coords.y + (a + b) / 2};
}

int main(void) {
    int lightCount = 0, part1id = 0;
    point part2loc = {.x=-1, .y=-1};
    light lights[10000];
    int corners[4];
    char buffer[1024];
    memset(lights, 0, sizeof(lights));
    memset(corners, 0, sizeof(corners));

    FILE* fp = fopen("../input.txt", "r");
    while (fgets(buffer, 1024, fp) != NULL) {
        int id = -1, l1 = 0, l2 = 0, l3 = 0, l4 = 0;
        sscanf(buffer, "%d-%d,%d,%d,%d", &id, &l1, &l2, &l3, &l4);
        if (id != -1) {
            lights[id].links[0] = l1;
            lights[id].links[1] = l2;
            lights[id].links[2] = l3;
            lights[id].links[3] = l4;
            if (id > lightCount) lightCount = id;
            for (int i = 0; i < 4; i++) if (lights[id].links[i] > lightCount) lightCount = lights[id].links[i];
        }
    }
    fclose(fp);

    fullyLink(lights, lightCount);
    findCorners(lights, lightCount, corners);
    lights[1].coords.x = 47; lights[1].coords.y = 30;
    lights[2].coords.x = 29; lights[2].coords.y = 59;
    lights[3].coords.x = 56; lights[3].coords.y = 35;

    part1id = findCenterId(lights, lightCount, corners);
    part2loc = findLocation(lights, corners, 2026);

    printf("Part 1 center: %d, Part 2 location:%d,%d\n", part1id, part2loc.x, part2loc.y);
    return 0;
}
