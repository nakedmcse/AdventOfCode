// 2026 AoC Day 5
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct mstate {
    char value[6];
    int presses;
} mstate;

void pressButton(mstate* state, const char* b) {
    const size_t blen = strlen(b);
    bool mult = false;
    int val = atoi(state->value);
    char temp[32];
    if (blen == 0) return;
    state->presses++;
    switch (blen) {
        case 1:
            if (strlen(state->value) < 4) strcat(state->value, b);
            break;
        case 2:
            mult = b[0] == '*';
            val = mult ? val * (b[1] - '0') : val / (b[1] - '0');
            sprintf(temp, "%d", val);
            if (strlen(temp) <= 4) strcpy(state->value, temp);
            break;
        case 3:
            sprintf(temp, "%o", (unsigned int)val);
            if (strlen(temp) <= 4) strcpy(state->value, temp);
            break;
        case 4:
            if (b[1] == '-') {
                for (int i = 0; i < 6; i++) if (state->value[i] == b[0]) state->value[i] = b[3];
            }
            else {
                for (int i = 1; i < 6; i++) {
                    if (state->value[i] == 0) { state->value[i-1] = 0; break; }
                }
                if (state->value[0] == 0) state->value[0] = '0';
            }
            break;
        default:
            state->presses--;
            break;
    }
}

int bfsButtons(char **buttons, int buttonsSize, bool isPart1) {
    mstate queue[100000];
    memset(queue, 0, sizeof(mstate) * 100000);
    bool seenNumbers[10000];
    memset(seenNumbers, 0, sizeof(bool) * 10000);
    int i = 0, sum = 0;
    queue[i++].value[0] = '0';

    while (i != 0) {
        mstate current = queue[0];
        i--;
        if (i != 0) memcpy(&queue[0], &queue[1], sizeof(mstate)*i);
        int currentNumber = atoi(current.value);

        bool alreadySeen = seenNumbers[currentNumber];
        if (!alreadySeen) seenNumbers[currentNumber] = true;
        else continue;

        if (isPart1 && current.presses == 3) continue; // Part 1 3 presses only
        if (current.value[4] != 0) continue;  // Part 2 4 digits only

        for (int j = 0; j < buttonsSize; j++) {
            mstate next;
            strncpy(next.value, current.value, 6);
            next.presses = current.presses;
            pressButton(&next, buttons[j]);
            queue[i++] = next;
        }
    }
    for (int j = 0; j < 10000; j++) sum += seenNumbers[j] ? j : 0;
    return sum;
}

int main(void) {
    const char *buttons[] = {"*9","0->3","/3","*5","5","oct","1->9","9","bksp"};
    int part1 = bfsButtons(buttons, 9, true);
    int part2 = bfsButtons(buttons, 9, false);
    printf("Part 1 numbers: %d, Part 2 numbers: %d\n", part1, part2);
    return 0;
}
