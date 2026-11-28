// 2017 AoC Day 13
#include <stdio.h>
#include <stdlib.h>

typedef struct layer {
    int id, depth;
} layer;

typedef struct hitscan {
    int hits, severity;
} hitscan;

hitscan hitsAtOffset(layer *layers, int count, int offset) {
    hitscan hits = {.hits = 0, .severity = 0};
    for (int i = 0; i < count; i++) {
        if ((offset + layers[i].id) % (2 * (layers[i].depth - 1)) == 0) {
            hits.hits++;
            hits.severity += layers[i].id * layers[i].depth;
        }
    }
    return hits;
}

int main(void) {
    char line[1024];
    layer layers[100];
    int layersCount = 0, part1hits = 0, part2delay = 0;

    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return EXIT_FAILURE;
    while (fgets(line, 1023, fp) != NULL) {
        sscanf(line,"%d: %d", &layers[layersCount].id, &layers[layersCount].depth);
        layersCount++;
    }
    fclose(fp);

    part1hits = hitsAtOffset(layers, layersCount, 0).severity;
    for (part2delay = 0; hitsAtOffset(layers, layersCount, part2delay).hits != 0; part2delay++) {}
    printf("Part 1 severity: %d, Part 2 delay: %d\n", part1hits, part2delay);
    return 0;
}
