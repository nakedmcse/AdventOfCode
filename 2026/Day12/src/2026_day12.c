// 2026 AoC Day 12
#include <stdio.h>
#include <stdlib.h>

typedef enum readstate {
    NAME, RECURSIVE, MUNDANE, SPACER
} readstate;

typedef struct roomdef {
    char recursive[120][120];
    char mundane[120][120];
    struct roomdef *next;
} roomdef;

typedef struct port {
    int x, y;
} port;

typedef struct edge {
    int to, cost;
} edge;

typedef struct compressedroom {
    long size;
    port ports[10];
    edge edges[10][10];
} compressedroom;

typedef struct queueitem {
    int node, cost;
} queueitem;

void appendRoomdef(roomdef *head, roomdef newRoom) {
    roomdef *newRoomPtr = (roomdef *)malloc(sizeof(roomdef));
    if (newRoomPtr == NULL) return;
    *newRoomPtr = newRoom;
    newRoomPtr->next = NULL;
    if (head == NULL) {
        head = newRoomPtr;
        return;
    }
    roomdef *ptr = head;
    while (ptr->next != NULL) ptr = ptr->next;
    ptr->next = newRoomPtr;
}

int readRooms(roomdef *roomlist) {
    int count = 0;
    readstate state = NAME;
    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Implement parser
    }
    fclose(fp);
    return count;
}

int main(void) {
    roomdef *rooms = NULL;
    readRooms(rooms);
    return 0;
}
