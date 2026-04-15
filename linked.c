#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 16

struct Block {
    int data;         // 0: Empty, -1: Busy, FileID: Occupied
    int next_addr;    // Stores index only if the next block is NOT side-by-side
};

int main() {
    struct Block disk[SIZE];
    int fileID, fileLen, i, count = 0, allocated[SIZE];

    // Initialize disk: all blocks empty (0) and no jumps (-1)
    for (i = 0; i < SIZE; i++) {
        disk[i].data = 0;
        disk[i].next_addr = -1;
    }

    // Pre-fill some "Obstacle" blocks (Busy)
    srand(time(0));
    disk[2].data = -1; 
    disk[6].data = -1;
    disk[11].data = -1;

    // Display initial state
    printf("\nInitial Disk (XX = Busy):\n");
    for (i = 0; i < SIZE; i++) {
        if (disk[i].data == -1) printf("[Busy| XX] ");
        else printf("[Free| --] ");
        if ((i + 1) % 4 == 0) printf("\n");
    }

    printf("\nEnter File ID and Number of blocks: ");
    scanf("%d %d", &fileID, &fileLen);

    // Find free blocks and store their indices
    for (i = 0; i < SIZE && count < fileLen; i++) {
        if (disk[i].data == 0) {
            allocated[count++] = i;
        }
    }

    if (count < fileLen) {
        printf("Not enough space!\n");
        return 0;
    }

    // Assign data and check for jumps
    for (i = 0; i < fileLen; i++) {
        int current = allocated[i];
        disk[current].data = fileID;

        // If next block is NOT current + 1, it's a jump
        if (i < fileLen - 1) {
            int next = allocated[i + 1];
            if (next != current + 1) {
                disk[current].next_addr = next;
            }
        }
    }

    // Final Visual Output
    printf("\nFinal Disk State [Data | Next Addr]:\n");
    printf("--------------------------------------------\n");
    for (i = 0; i < SIZE; i++) {
        if (disk[i].data == 0) printf("[Free| --] ");
        else if (disk[i].data == -1) printf("[Busy| XX] ");
        else {
            if (disk[i].next_addr != -1) printf("[%4d|%3d] ", disk[i].data, disk[i].next_addr);
            else printf("[%4d| --] ", disk[i].data);
        }
        if ((i + 1) % 4 == 0) printf("\n");
    }
    printf("--------------------------------------------\n");

    return 0;
}
