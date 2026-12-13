// 2026 AoC Day 11
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <stdbool.h>

typedef struct op {
    char left[20], right[20];
    char operand;
} op;

typedef struct command {
    op cmd;
    op condition;
} command;

typedef struct range {
    long hi, lo;
    struct range *next;
    struct range *prev;
} range;

typedef struct rangeList {
    struct range *head;
    struct range *tail;
    long length;
} rangeList;

void appendRange(rangeList *list, range newRange) {
    range *new = (range *)malloc(sizeof(range));
    if (new == NULL) return;
    new->hi = newRange.hi; new->lo = newRange.lo;
    new->next = NULL;
    if (list->head == NULL) list->head = new;
    if (list->tail == NULL) {
        list->tail = new;
        new->prev = NULL;
    }
    else {
        list->tail->next = new;
        new->prev = list->tail;
        list->tail = new;
    }
    list->length++;
}

void removeRange(rangeList *list, range *element) {
    if (list->head == element) {
        list->head = list->head->next;
        if (list->head == NULL) list->tail = NULL;
        else list->head->prev = NULL;
        free(element);
        list->length--;
        return;
    }

    if (list->tail == element) {
        list->tail = list->tail->prev;
        if (list->tail == NULL) list->head = NULL;
        else list->tail->next = NULL;
        free(element);
        list->length--;
        return;
    }

    if (element->next != NULL && element->prev != NULL) {
        element->next->prev = element->prev;
        element->prev->next = element->next;
        free(element);
        list->length--;
    }
}

void mergeRanges(rangeList *list) {
    range *current = list->head;
    while (current != NULL) {
        range *other = current->next;
        while (other != NULL) {
            if (current->lo-1 <= other->hi && current->hi+1 >= other->lo) {
                if (other->lo < current->lo) current->lo = other->lo;
                if (other->hi > current->hi) current->hi = other->hi;
                removeRange(list, other);
                other = current->next;
            }
            else other = other->next;
        }
        current = current->next;
    }
}

long sumRanges(rangeList *list) {
    range *current = list->head;
    long sum = 0;
    while (current != NULL) {
        sum += current->hi - current->lo + 1;
        current = current->next;
    }
    return sum;
}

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

range restrictRange(range r, op *condition, bool executed) {
    long n = atol(condition->right);
    if (condition->operand == '<') {
        if (executed) r.hi = r.hi < n ? r.hi : n - 1;
        else r.lo = r.lo >= n ? r.lo : n;
    } else {
        if (executed) r.lo = r.lo > n ? r.lo : n + 1;
        else r.hi = r.hi <= n ? r.hi : n;
    }
    return r;
}

void reverseCommand(rangeList *list, command *cmd) {
    rangeList prev = {0};
    range *current = list->head;
    while (current != NULL) {
        range candidate = {0};
        long n = 0;
        if (strncmp(cmd->cmd.left, "acc", 3) == 0) {
            n = atol(cmd->cmd.right);
            if (cmd->cmd.operand == '-') n = -n;
            candidate.lo = current->lo - n;
            candidate.hi = current->hi - n;
        } else {
            n = atol(cmd->cmd.left);
            if (cmd->cmd.operand == '+') {
                candidate.lo = current->lo - n;
                candidate.hi = current->hi - n;
            } else {
                candidate.lo = n - current->hi;
                candidate.hi = n - current->lo;
            }
        }

        if (cmd->condition.operand == 0) {
            appendRange(&prev, candidate);
            current = current->next;
            continue;
        }

        const range executed = restrictRange(candidate, &cmd->condition, true);
        const range skipped = restrictRange(*current, &cmd->condition, false);
        if (executed.lo <= executed.hi) appendRange(&prev, executed);
        if (skipped.lo <= skipped.hi) appendRange(&prev, skipped);

        current = current->next;
    }

    while (list->head != NULL) removeRange(list, list->head);
    *list = prev;
    mergeRanges(list);
}

long solvePart1(command *cmds, int count) {
    long acc = 2026;
    for (int i = 0; i < count; i++) {
        acc = evalCmd(cmds[i], acc);
    }
    return acc;
}

long solvePart2(command *cmds, int count) {
    rangeList list = {0};
    range initial = {2026,2026, NULL, NULL};
    appendRange(&list, initial);
    for (int i = count-1; i >= 0; i--) {
        reverseCommand(&list, &cmds[i]);
    }
    return sumRanges(&list);
}

int main(void) {
    int cmdCount = 0;
    command commands[200] = {0};

    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return EXIT_FAILURE;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char cmdLeft[20] = {0}, cmdRight[20] = {0}, cmdOperand[20] = {0};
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
    long part2 = solvePart2(commands, cmdCount);
    printf("Part 1 acc: %lu, Part 2 count: %lu\n", part1, part2);
    return 0;
}