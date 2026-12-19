// 2026 AoC Day 12
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum readstate {
    NAME, RECURSIVE, MUNDANE, SPACER
} readstate;

typedef struct roomdef {
    char name[10];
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

// Min Heap implementation
void swap(queueitem *a, queueitem *b) {
    queueitem temp = *a;
    *a = *b; *b = temp;
}

void heapify(queueitem arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].cost < arr[smallest].cost) smallest = left;
    if (right < n && arr[right].cost < arr[smallest].cost) smallest = right;

    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapify(arr, n, smallest);
    }
}

void heapPush(queueitem **arr, int *n, queueitem a) {
    *n += 1;
    *arr = realloc(*arr, *n * sizeof(queueitem));
    int i = *n - 1;
    (*arr)[i] = a;

    while (i != 0 && (*arr)[(i - 1) / 2].cost > (*arr)[i].cost) {
        swap(&(*arr)[i], &(*arr)[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

queueitem heapPop(queueitem **arr, int *n) {
    if (*n <= 0) return (queueitem){.node = 0, .steps = 0};

    queueitem root = (*arr)[0];
    (*arr)[0] = (*arr)[*n - 1];
    *n -= 1;
    *arr = realloc(*arr, *n * sizeof(queueitem));

    heapify(*arr, *n, 0);
    return root;
}

roomdef *appendRoomdef(roomdef *head, roomdef newRoom) {
    roomdef *newRoomPtr = (roomdef *)malloc(sizeof(roomdef));
    if (newRoomPtr == NULL) return head;
    *newRoomPtr = newRoom;
    newRoomPtr->next = NULL;
    if (head == NULL) return newRoomPtr;
    roomdef *ptr = head;
    while (ptr->next != NULL) ptr = ptr->next;
    ptr->next = newRoomPtr;
    return head;
}

int readRooms(roomdef **roomlist) {
    int count = 0, ri = 0, mi = 0;
    readstate state = NAME;
    roomdef currentRoom;
    memset(currentRoom.name, 0, sizeof(currentRoom.name));
    memset(currentRoom.recursive, 0, sizeof(currentRoom.recursive));
    memset(currentRoom.mundane, 0, sizeof(currentRoom.mundane));
    currentRoom.next = NULL;
    char buffer[1024];
    FILE *fp = fopen("../input.txt", "r");
    if (fp == NULL) return 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (state == NAME && buffer[0] == '\n') {
            state = RECURSIVE;
            ri = 0;
            continue;
        }
        if (state == RECURSIVE && buffer[0] == '\n') {
            state = MUNDANE;
            mi = 0;
            continue;
        }
        if (state == MUNDANE && buffer[0] == '\n') {
            state = SPACER;
            *roomlist = appendRoomdef(*roomlist, currentRoom);
            memset(currentRoom.name, 0, sizeof(currentRoom.name));
            memset(currentRoom.recursive, 0, sizeof(currentRoom.recursive));
            memset(currentRoom.mundane, 0, sizeof(currentRoom.mundane));
            count++;
            continue;
        }
        if (state == SPACER && buffer[0] == '\n') {
            state = NAME;
            continue;
        }

        if (state == NAME) {
            sscanf(buffer, "Room \"%9[^\"]\":", currentRoom.name);
            continue;
        }
        if (state == RECURSIVE) {
            strncpy(currentRoom.recursive[ri], buffer, 118);
            currentRoom.recursive[ri++][119] = '\0';
            continue;
        }
        if (state == MUNDANE) {
            strncpy(currentRoom.mundane[mi], buffer, 118);
            currentRoom.mundane[mi++][119] = '\0';
        }
    }
    if (strlen(currentRoom.name) != 0) {
        appendRoomdef(*roomlist, currentRoom);
        count++;
    }
    fclose(fp);
    return count;
}

int main(void) {
    int roomcount = 0;
    roomdef *rooms = NULL;
    roomcount = readRooms(&rooms);
    roomdef *currentRoom = rooms;
    while (currentRoom != NULL) {
        printf("%s, ", currentRoom->name);
        currentRoom = currentRoom->next;
    }
    printf("\n");
    return 0;
}
