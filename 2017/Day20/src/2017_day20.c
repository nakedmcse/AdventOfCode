// 2017 AoC Day 20
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

typedef struct vec3 {
    float x, y, z;
} vec3;

typedef struct particle {
    vec3 pos, vel, acc;
    float distance;
    bool active;
} particle;

float distanceFromOrigin(particle p) {
    return fabsf(p.pos.x) + fabsf(p.pos.y) + fabsf(p.pos.z);
}

void tickParticle(particle *p) {
    p->vel.x += p->acc.x; p->vel.y += p->acc.y; p->vel.z += p->acc.z;
    p->pos.x += p->vel.x; p->pos.y += p->vel.y; p->pos.z += p->vel.z;
}

void collides(particle *p) {
    for (int i = 0; i < 1000; i++) {
        if (!p[i].active) continue;
        for (int j = i+1; j < 1000; j++) {
            if (p[i].pos.x == p[j].pos.x && p[i].pos.y == p[j].pos.y
                && p[i].pos.z == p[j].pos.z && p[j].active) {
                p[i].active = false; p[j].active = false;
                }
        }
    }
}

void loadParticles(particle *plist) {
    int i = 0;
    memset(plist, 0, sizeof(particle) * 1000);
    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        sscanf(buffer,
            "p=<%f,%f,%f>, v=<%f,%f,%f>, a=<%f,%f,%f>",
            &plist[i].pos.x, &plist[i].pos.y, &plist[i].pos.z,
            &plist[i].vel.x, &plist[i].vel.y, &plist[i].vel.z,
            &plist[i].acc.x, &plist[i].acc.y, &plist[i].acc.z);
        plist[i].active = true;
        i++;
    }
}

int closestOverTime(particle *p) {
    int currentClosest = -1, lastClosest = -1, run = 0;
    while(true) {
        float minDist = 1000000000000.0f;
        for (int i = 0; i < 1000; i++) {
            tickParticle(&p[i]);
            p[i].distance = distanceFromOrigin(p[i]);
            if (p[i].distance < minDist) {
                minDist = p[i].distance;
                currentClosest = i;
            }
        }
        if (currentClosest == lastClosest) run++;
        if (run >= 1000) break;
        lastClosest = currentClosest;
    }
    return currentClosest;
}

int leftAfterCollisions(particle *plist) {
    int currentCount = -1, lastCount = -1, run = 0;
    while(true) {
        for (int i = 0; i < 1000; i++) {
            tickParticle(&plist[i]);
            plist[i].distance = distanceFromOrigin(plist[i]);
        }
        collides(plist);
        currentCount = 0;
        for (int i = 0; i < 1000; i++) currentCount += plist[i].active;
        if (currentCount == lastCount) run++;
        if (run >= 1000) break;
        lastCount = currentCount;
    }
    return currentCount;
}

int main(void) {
    int part1 = 0, part2 = 0;
    particle plist[1000];
    loadParticles(plist);
    part1 = closestOverTime(plist);
    loadParticles(plist);
    part2 = leftAfterCollisions(plist);
    printf("Part 1 particle: %d, Part 2 left: %d\n", part1, part2);
    return 0;
}
