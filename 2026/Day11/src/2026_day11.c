// 2026 AoC Day 11
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

typedef struct op {
    char left[20], right[20];
    char operand;
} op;

typedef struct command {
    op cmd;
    op condition;
} command;

long evalCmd(command c, long acc) {
    long cmdLhs = 0, cmdRhs = 0, condLhs = 0, condRhs = 0;
    if (strncmp(c.condition.left, "acc", 3) == 0) condLhs = acc;
    else condLhs = atol(c.condition.left);
    if (strncmp(c.condition.right, "acc", 3) == 0) condRhs = acc;
    else condRhs = atol(c.condition.right);
    if (c.condition.operand == 0
        || (c.condition.operand == '<' && condLhs < condRhs)
        || (c.condition.operand == '>' && condLhs > condRhs)) {
        if (strncmp(c.cmd.left, "acc", 3) == 0) cmdLhs = acc;
        else cmdLhs = atol(c.cmd.left);
        if (strncmp(c.cmd.right, "acc", 3) == 0) cmdRhs = acc;
        else cmdRhs = atol(c.cmd.right);
    } else {
        cmdLhs = acc;
    }
    return c.cmd.operand == '+' ? cmdLhs + cmdRhs : cmdLhs - cmdRhs;
}

long solvePart1(command *cmds, int count) {
    long acc = 2026;
    for (int i = 0; i < count; i++) {
        acc = evalCmd(cmds[i], acc);
    }
    return acc;
}

int main(void) {
    int cmdCount = 0;
    command commands[200] = {0};

    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return EXIT_FAILURE;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char cmdLeft[20] = {0}, cmdRight[20] = {20}, cmdOperand[20] = {0};
        char condLeft[20] = {0}, condRight[20] = {0}, condOperand[20] = {0};
        sscanf(buffer, "acc = %s %s %s if %s %s %s", cmdLeft, cmdOperand, cmdRight, condLeft, condOperand, condRight);
        strncpy(commands[cmdCount].cmd.left, cmdLeft, sizeof(commands[cmdCount].cmd.left));
        strncpy(commands[cmdCount].cmd.right, cmdRight, sizeof(commands[cmdCount].cmd.right));
        commands[cmdCount].cmd.operand = cmdOperand[0];
        strncpy(commands[cmdCount].condition.left, condLeft, sizeof(commands[cmdCount].condition.left));
        strncpy(commands[cmdCount].condition.right, condRight, sizeof(commands[cmdCount].condition.right));
        commands[cmdCount++].condition.operand = condOperand[0];
    }

    long part1 = solvePart1(commands, cmdCount);
    printf("Part 1 acc: %lu\n", part1);
    return 0;
}