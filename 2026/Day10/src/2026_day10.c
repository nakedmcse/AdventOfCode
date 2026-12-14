// 2026 AoC Day 10
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define HASH_SIZE 1048576

typedef struct point {
    int x,y;
} point;

typedef struct state {
    point p;
    long steps;
} state;

typedef struct broadcastState {
    point p[20];
    long steps;
    int priority;
} broadcastState;

typedef struct visitedState {
    point p[20];
    long steps;
    struct visitedState *next;
} visitedState;

typedef struct area {
    char data[120][120];
    point moves[120][120][4];
    int distances[120][120];
    int width, height;
} area;

// Min Heap implementation
void swap(broadcastState *a, broadcastState *b) {
    broadcastState temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(broadcastState arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].priority < arr[smallest].priority)
        smallest = left;

    if (right < n && arr[right].priority < arr[smallest].priority)
        smallest = right;

    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapify(arr, n, smallest);
    }
}

void heapPush(broadcastState **arr, int *n, broadcastState a) {
    *n += 1;
    *arr = realloc(*arr, *n * sizeof(broadcastState));
    int i = *n - 1;
    (*arr)[i] = a;

    while (i != 0 && (*arr)[(i - 1) / 2].priority > (*arr)[i].priority) {
        swap(&(*arr)[i], &(*arr)[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

broadcastState heapPop(broadcastState **arr, int *n) {
    if (*n <= 0) return (broadcastState){.priority = 0, .steps = 0};

    broadcastState root = (*arr)[0];
    (*arr)[0] = (*arr)[*n - 1];
    *n -= 1;
    *arr = realloc(*arr, *n * sizeof(broadcastState));

    heapify(*arr, *n, 0);
    return root;
}

// Hash table implementation
unsigned int hashState(broadcastState *s, int count) {
    uint64_t hash = 14695981039346656037ULL;
    for (int i = 0; i < count; i++) {
        hash ^= s->p[i].y * 120 + s->p[i].x;
        hash *= 1099511628211ULL;
    }
    return hash % HASH_SIZE;
}

bool visitState(visitedState **visited, broadcastState *s, int count) {
    const unsigned int hash = hashState(s, count);
    visitedState *current = visited[hash];

    while (current != NULL) {
        if (memcmp(current->p, s->p, count * sizeof(point)) == 0) {
            if (current->steps <= s->steps) return false;
            current->steps = s->steps;
            return true;
        }
        current = current->next;
    }

    visitedState *new = malloc(sizeof(visitedState));
    memcpy(new->p, s->p, count * sizeof(point));
    new->steps = s->steps;
    new->next = visited[hash];
    visited[hash] = new;
    return true;
}

void freeVisited(visitedState **visited) {
    for (int i = 0; i < HASH_SIZE; i++) {
        visitedState *current = visited[i];
        while (current != NULL) {
            visitedState *next = current->next;
            free(current);
            current = next;
        }
    }
    free(visited);
}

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

void buildMoves(area *a) {
    const point dirs[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int y = 0; y < a->height; y++) {
        for (int x = 0; x < a->width; x++) {
            if (a->data[y][x] == '#') continue;
            for (int d = 0; d < 4; d++) {
                const int dx = x + dirs[d].x;
                const int dy = y + dirs[d].y;
                a->moves[y][x][d] = (point){x, y};
                if (dx < 0 || dx >= a->width || dy < 0 || dy >= a->height) continue;
                if (a->data[dy][dx] == '#') continue;
                a->moves[y][x][d] = (point){dx, dy};
            }
        }
    }
}

void buildDistances(area *a) {
    for (int y = 0; y < a->height; y++) {
        for (int x = 0; x < a->width; x++) a->distances[y][x] = 999999;
    }

    point ends[20] = {0};
    point queue[120 * 120] = {0};
    int head = 0, tail = 0;

    findChar(a, 'S', ends, 20);
    for (int s = 0; s < 20; s++) {
        if (ends[s].x == 0 && ends[s].y == 0) break;
        a->distances[ends[s].y][ends[s].x] = 0;
        queue[tail++] = ends[s];
    }

    while (head < tail) {
        point current = queue[head++];
        for (int d = 0; d < 4; d++) {
            point next = a->moves[current.y][current.x][d];
            if (a->distances[next.y][next.x] != 999999) continue;
            a->distances[next.y][next.x] = a->distances[current.y][current.x] + 1;
            queue[tail++] = next;
        }
    }
}

int heuristic(area *a, broadcastState *s, int count) {
    int max = 0;
    for (int i = 0; i < count; i++) {
        const int distance = a->distances[s->p[i].y][s->p[i].x];
        if (distance > max) max = distance;
    }
    return max;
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

long astar(area *a, point *starts, int count) {
    broadcastState *heap = NULL;
    int heapSize = 0;
    visitedState **visited = calloc(HASH_SIZE, sizeof(visitedState *));
    long result = -1;
    broadcastState initial = {0};
    memcpy(initial.p, starts, count * sizeof(point));
    initial.priority = heuristic(a, &initial, count);

    visitState(visited, &initial, count);
    heapPush(&heap, &heapSize, initial);

    while (heapSize > 0) {
        broadcastState current = heapPop(&heap, &heapSize);

        if (heuristic(a, &current, count) == 0) {
            result = current.steps;
            break;
        }

        for (int d = 0; d < 4; d++) {
            broadcastState next = {0};
            next.steps = current.steps + 1;

            for (int i = 0; i < count; i++) {
                const point p = current.p[i];
                next.p[i] = a->moves[p.y][p.x][d];
            }

            if (!visitState(visited, &next, count)) continue;
            next.priority = (int)next.steps + heuristic(a, &next, count);
            heapPush(&heap, &heapSize, next);
        }
    }

    free(heap);
    freeVisited(visited);
    return result;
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

long part2solve(area a[5], int areaCount) {
    long product = 1;
    for (int c = 0; c < areaCount; c++) {
        point starts[20] = {0};
        findChar(&a[c], '@', starts, 20);
        int count = 0;
        while (count < 20 && (starts[count].x != 0 || starts[count].y != 0)) count++;

        product *= astar(&a[c], starts, count);
    }
    return product;
}

int main(void) {
    int y = 0, areaCount = 0;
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

    for (int c = 0; c < areaCount; c++) {
        buildMoves(&areas[c]);
        buildDistances(&areas[c]);
    }

    part1 = part1solve(areas, areaCount);
    part2 = part2solve(areas, areaCount);

    printf("Part 1 Product: %lu, Part 2 Product: %lu\n", part1, part2);
    return 0;
}
