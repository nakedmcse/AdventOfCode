// 2026 AoC Day 9
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

enum { N = 1, E = 2, S = 4, W = 8 };

typedef struct piece {
    char value;
    int allowedDirs;
    int traceCost;
} piece;

typedef struct direction {
    int dx, dy, dir, opp;
} direction;

typedef struct grid {
    char data[140][140];
} grid;

typedef struct possible {
    char data[7];
} possible;

static const piece pieces[7] = {
    {'|', N | S, 2},
    {'-', E | W, 3},
    {'F', S | E, 5},
    {'7', S | W, 7},
    {'L', N | E, 11},
    {'J', N | W, 13},
    {'#', 0, 0}
};

static const direction directions[4] = {
    { 0, -1, N, S},
    { 1,  0, E, W},
    { 0,  1, S, N},
    {-1,  0, W, E}
};

int cellCost(const grid *g, const int x, const int y) {
    if (x < 0 || x >= 140 || y < 0 || y >= 140) return 0;
    if (g->data[y][x] == '#' || g->data[y][x] == '.') return 0;
    int base = 0;
    for (int i = 0; i < 7; i++) {
        if (g->data[y][x] == pieces[i].value) {
            base = pieces[i].traceCost;
            break;
        }
    }
    int mult = 1 + y + (x * 1000);
    return base * mult;
}

int getAllowedDirs(const char c) {
    for (int i = 0; i < 7; i++) if (pieces[i].value == c) return pieces[i].allowedDirs;
    return 0;
}

int plen(possible p) {
    int result = 0;
    for (result = 0; result < 7 && p.data[result] != 0; result++) {}
    return result;
}

possible evolve(possible p[140][140], const int x, const int y) {
    possible result = {0};
    int count = 0;

    for (int i = 0; i < plen(p[y][x]); i++) {
        char candidate = p[y][x].data[i];
        int allowed = getAllowedDirs(candidate);
        bool valid = true;

        for (int d = 0; d < 4; d++) {
            direction dir = directions[d];

            int nx = x + dir.dx;
            int ny = y + dir.dy;
            bool connected = (allowed & dir.dir) != 0;

            // Grid boundaries are closed
            if (nx < 0 || nx >= 140 || ny < 0 || ny >= 140) {
                if (connected) {
                    valid = false;
                    break;
                }
                continue;
            }

            // Check for at least one compatible neighbour
            bool compatible = false;
            for (int j = 0; j < plen(p[ny][nx]); j++) {
                int neighbour = getAllowedDirs(p[ny][nx].data[j]);
                bool reciprocal = (neighbour & dir.opp) != 0;

                if (connected == reciprocal) {
                    compatible = true;
                    break;
                }
            }
            if (!compatible) {
                valid = false;
                break;
            }
        }

        if (valid) result.data[count++] = candidate;
    }
    return result;
}

void populatePossibilities(const grid *g, possible p[140][140]) {
    memset(p, 0, sizeof(possible) * 140 * 140);
    for (int y = 0; y < 140; y++) {
        for (int x = 0; x < 140; x++) {
            if (g->data[y][x] == '.') {
                strcpy(p[y][x].data, "|-F7LJ");
            } else {
                p[y][x].data[0] = g->data[y][x];
            }
        }
    }
}

bool propagate(possible p[140][140]) {
    bool changed = true;

    // Evolve grid till no more changes
    while (changed) {
        changed = false;
        for (int y = 0; y < 140; y++) {
            for (int x = 0; x < 140; x++) {
                int origPlen = plen(p[y][x]);
                p[y][x] = evolve(p, x, y);
                int currentPlen = plen(p[y][x]);
                if (currentPlen == 0) return false;
                if (currentPlen < origPlen) changed = true;
            }
        }
    }
    return true;
}

grid reconstruct(grid g) {
    possible p[140][140] = {0};
    populatePossibilities(&g, p);

    if (!propagate(p)) return g;
    // Populate resolved cells
    for (int y = 0; y < 140; y++) {
        for (int x = 0; x < 140; x++) if (plen(p[y][x]) == 1) g.data[y][x] = p[y][x].data[0];
    }

    return g;
}

bool hasPrematureLoop(possible p[140][140]) {
    bool visited[140][140] = {0};
    int total = 0;

    // Count all cells that must form part of the loop
    for (int y = 0; y < 140; y++) {
        for (int x = 0; x < 140; x++) if (p[y][x].data[0] != '#') total++;
    }

    for (int y = 0; y < 140; y++) {
        for (int x = 0; x < 140; x++) {
            if (visited[y][x] || plen(p[y][x]) != 1 || p[y][x].data[0] == '#') continue;

            int qx[140 * 140];
            int qy[140 * 140];
            int head = 0, tail = 0;
            bool closed = true;

            qx[tail] = x;
            qy[tail++] = y;
            visited[y][x] = true;

            while (head < tail) {
                int cx = qx[head];
                int cy = qy[head++];
                int allowed = getAllowedDirs(p[cy][cx].data[0]);

                for (int d = 0; d < 4; d++) {
                    direction dir = directions[d];
                    if (!(allowed & dir.dir)) continue;

                    int nx = cx + dir.dx;
                    int ny = cy + dir.dy;

                    // An unresolved neighbour means the loop is still open
                    if (plen(p[ny][nx]) != 1) {
                        closed = false;
                        continue;
                    }

                    if (visited[ny][nx]) continue;

                    visited[ny][nx] = true;
                    qx[tail] = nx;
                    qy[tail++] = ny;
                }
            }

            // A closed loop must contain every non-blocked cell
            if (closed && tail < total) return true;
        }
    }
    return false;
}

bool solve(possible p[140][140]) {
    if (!propagate(p)) return false;
    if (hasPrematureLoop(p)) return false;

    int bx = -1, by = -1;
    int best = 7;

    // Find the unresolved cell with the fewest possibilities
    for (int y = 0; y < 140; y++) {
        for (int x = 0; x < 140; x++) {
            int count = plen(p[y][x]);
            if (count > 1 && count < best) {
                best = count;
                bx = x;
                by = y;
            }
        }
    }

    // All cells resolved with no premature loops
    if (bx == -1) return true;
    possible (*branch)[140] = malloc(sizeof(possible) * 140 * 140);

    // Try each remaining possibility
    for (int i = 0; i < best; i++) {
        memcpy(branch, p, sizeof(possible) * 140 * 140);
        branch[by][bx].data[0] = p[by][bx].data[i];
        branch[by][bx].data[1] = 0;

        if (solve(branch)) {
            memcpy(p, branch, sizeof(possible) * 140 * 140);
            free(branch);
            return true;
        }
    }

    free(branch);
    return false;
}

grid reconstructFull(grid g) {
    possible p[140][140] = {0};
    populatePossibilities(&g, p);

    if (!solve(p)) {
        printf("No solution found\n");
        return g;
    }
    for (int y = 0; y < 140; y++) {
        for (int x = 0; x < 140; x++) g.data[y][x] = p[y][x].data[0];
    }
    return g;
}

int main(void) {
    int x = 0, y = 0;
    long long part1 = 0, part2 = 0;
    grid board = {0};

    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return EXIT_FAILURE;
    while (y < 140 && fgets(buffer, sizeof(buffer), fp) != NULL) {
        for (x = 0; x < 140; x++) board.data[y][x] = buffer[x];
        y++;
    }
    fclose(fp);

    board = reconstruct(board);

    for (y = 0; y < 140; y++) {
        for (x = 0; x < 140; x++) part1 += cellCost(&board, x, y);
    }

    printf("Part 1 cost: %lld, ", part1);

    board = reconstructFull(board);

    for (y = 0; y < 140; y++) {
        for (x = 0; x < 140; x++) part2 += cellCost(&board, x, y);
    }

    printf("Part 2 cost: %lld\n", part2);
    return 0;
}