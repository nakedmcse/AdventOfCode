//2017 AoC Day 15
#include <stdio.h>

unsigned long generateNext(unsigned long current, unsigned long mult, unsigned long factorOf) {
    const unsigned long factor = 2147483647;
    while (1) {
        current = (current * mult) % factor;
        if (current % factorOf == 0) break;
    }
    return current;
}

int part1() {
    int sum = 0;
    unsigned long gen1 = 722, mult1 = 16807;
    unsigned long gen2 = 354, mult2 = 48271;
    const unsigned long mask = 65535;
    for (long i = 0; i < 40000000; i++) {
        gen1 = generateNext(gen1, mult1, 1);
        gen2 = generateNext(gen2, mult2, 1);
        if ((gen1 & mask) == (gen2 & mask)) sum++;
    }
    return sum;
}

int part2() {
    int sum = 0;
    unsigned long gen1 = 722, mult1 = 16807;
    unsigned long gen2 = 354, mult2 = 48271;
    const unsigned long mask = 65535;
    for (long i = 0; i < 5000000; i++) {
        gen1 = generateNext(gen1, mult1, 4);
        gen2 = generateNext(gen2, mult2, 8);
        if ((gen1 & mask) == (gen2 & mask)) sum++;
    }
    return sum;
}

int main(void) {
    printf("Part 1 Match:%d, Part 2 Match:%d\n", part1(), part2());
    return 0;
}
