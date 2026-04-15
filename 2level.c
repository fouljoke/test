#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure for User File Directory (The inner level)
struct UFD {
    char dname[20];       // User name (Directory name)
    char fname[10][20];   // Files inside this user's directory
    int fcnt;             // Number of files in this UFD
};

void main() {
    struct UFD mfd[10];   // Master File Directory (The outer level - array of UFDs)
    int i, j, ch, ucnt = 0;
    char d[20], f[20];

    while (1) {
        printf("\n\n*** TWO-LEVEL DIRECTORY STRUCTURE ***");
        printf("\n1. Create User (UFD)\n2. Create File\n3. Delete File\n4. Search File\n5. Display Hierarchy\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: // Create the "Inner Directory"
                printf("\nEnter name of User Directory: ");
                scanf("%s", mfd[ucnt].dname);
                mfd[ucnt].fcnt = 0;
                ucnt++;
                printf("User directory added to MFD.");
                break;

            case 2: // Create File inside a specific User Directory
                printf("\nEnter User Directory name: ");
                scanf("%s", d);
                for (i = 0; i < ucnt; i++) {
                    if (strcmp(d, mfd[i].dname) == 0) {
                        printf("Enter file name: ");
                        scanf("%s", mfd[i].fname[mfd[i].fcnt]);
                        mfd[i].fcnt++;
                        printf("File created inside %s", d);
                        goto end;
                    }
                }
                printf("User not found!");
                end: break;

            case 3: // Delete file from a specific User Directory
                printf("\nEnter User Directory name: ");
                scanf("%s", d);
                for (i = 0; i < ucnt; i++) {
                    if (strcmp(d, mfd[i].dname) == 0) {
                        printf("Enter file to delete: ");
                        scanf("%s", f);
                        for (j = 0; j < mfd[i].fcnt; j++) {
                            if (strcmp(f, mfd[i].fname[j]) == 0) {
                                strcpy(mfd[i].fname[j], mfd[i].fname[mfd[i].fcnt - 1]);
                                mfd[i].fcnt--;
                                printf("File deleted.");
                                goto end2;
                            }
                        }
                        printf("File not found!");
                        goto end2;
                    }
                }
                printf("User not found!");
                end2: break;

            case 4: // Search for a file across all directories
                printf("\nEnter file name to search: ");
                scanf("%s", f);
                for (i = 0; i < ucnt; i++) {
                    for (j = 0; j < mfd[i].fcnt; j++) {
                        if (strcmp(f, mfd[i].fname[j]) == 0) {
                            printf("File found! Path: MFD/%s/%s", mfd[i].dname, f);
                            goto end3;
                        }
                    }
                }
                printf("File not found in any directory.");
                end3: break;

            case 5: // Visual representation
                printf("\n--- ROOT (MFD) ---");
                for (i = 0; i < ucnt; i++) {
                    printf("\n  |-- [DIR] %s", mfd[i].dname);
                    for (j = 0; j < mfd[i].fcnt; j++) {
                        printf("\n  |     |-- %s", mfd[i].fname[j]);
                    }
                }
                break;

            case 6: exit(0);
        }
    }
}
