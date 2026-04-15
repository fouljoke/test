#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct {
    char dname[20];       // User Directory Name
    char fname[10][20];   // Files within this user directory
    int fcnt;             // File count for this user
} dir[10];                // Array of 10 users

void main() {
    int i, j, ch, dcnt = 0;
    char d[20], f[20];

    while (1) {
        printf("\n\n--- SINGLE LEVEL DIRECTORY ---");
        printf("\n1. Create User\n2. Create File\n3. Delete File\n4. Search File\n5. Display All\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: // Create User Directory
                printf("\nEnter name of the user directory: ");
                scanf("%s", dir[dcnt].dname);
                dir[dcnt].fcnt = 0;
                dcnt++;
                printf("User directory created.");
                break;

            case 2: // Create File
                printf("\nEnter user directory name: ");
                scanf("%s", d);
                for (i = 0; i < dcnt; i++) {
                    if (strcmp(d, dir[i].dname) == 0) {
                        printf("Enter name of the file: ");
                        scanf("%s", dir[i].fname[dir[i].fcnt]);
                        dir[i].fcnt++;
                        printf("File created!");
                        goto next1;
                    }
                }
                printf("User directory %s not found.", d);
                next1: break;

            case 3: // Delete File
                printf("\nEnter user directory name: ");
                scanf("%s", d);
                for (i = 0; i < dcnt; i++) {
                    if (strcmp(d, dir[i].dname) == 0) {
                        printf("Enter name of file to delete: ");
                        scanf("%s", f);
                        for (j = 0; j < dir[i].fcnt; j++) {
                            if (strcmp(f, dir[i].fname[j]) == 0) {
                                printf("File %s deleted.", f);
                                strcpy(dir[i].fname[j], dir[i].fname[dir[i].fcnt - 1]);
                                dir[i].fcnt--;
                                goto next2;
                            }
                        }
                        printf("File %s not found.", f);
                        goto next2;
                    }
                }
                printf("User directory %s not found.", d);
                next2: break;

            case 4: // Search File
                printf("\nEnter name of the file to search: ");
                scanf("%s", f);
                for (i = 0; i < dcnt; i++) {
                    for (j = 0; j < dir[i].fcnt; j++) {
                        if (strcmp(f, dir[i].fname[j]) == 0) {
                            printf("File found in User Directory: %s", dir[i].dname);
                            goto next3;
                        }
                    }
                }
                printf("File not found.");
                next3: break;

            case 5: // Display All
                if (dcnt == 0) printf("\nNo directories exist.");
                for (i = 0; i < dcnt; i++) {
                    printf("\nUser: %s", dir[i].dname);
                    for (j = 0; j < dir[i].fcnt; j++) {
                        printf("\n  |-- %s", dir[i].fname[j]);
                    }
                }
                break;

            case 6: exit(0);
            default: printf("Invalid choice!");
        }
    }
}
