#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct {
    char dname[20];
    char fname[20][20];
    int fcnt;
} dir;

int main() {
    int i, ch;
    char f[20];
    dir.fcnt = 0;

    printf("Enter name of directory: ");
    scanf("%s", dir.dname);

    while (1) {
        printf("\n\n1. Create File\t2. Delete File\t3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter name of the file: ");
                scanf("%s", f);
                
                // Check if file already exists
                int exists = 0;
                for (i = 0; i < dir.fcnt; i++) {
                    if (strcmp(f, dir.fname[i]) == 0) {
                        exists = 1;
                        break;
                    }
                }

                if (exists) {
                    printf("Error: File already exists!\n");
                } else {
                    strcpy(dir.fname[dir.fcnt++], f);
                    printf("File created.\n");
                }
                break;

            case 2:
                printf("Enter name of the file to delete: ");
                scanf("%s", f);
                int found = 0;
                for (i = 0; i < dir.fcnt; i++) {
                    if (strcmp(f, dir.fname[i]) == 0) {
                        printf("File %s deleted.\n", f);
                        // Move last file to this position to fill the gap
                        strcpy(dir.fname[i], dir.fname[dir.fcnt - 1]);
                        dir.fcnt--;
                        found = 1;
                        break;
                    }
                }
                if (!found) printf("File not found.\n");
                break;

            case 3:
                exit(0);
        }

        // Simple Visual Structure
        printf("\nDIRECTORY: %s", dir.dname);
        printf("\n-----------------------");
        if (dir.fcnt == 0) {
            printf("\n  (Empty)");
        } else {
            for (i = 0; i < dir.fcnt; i++) {
                printf("\n  |-- %s", dir.fname[i]);
            }
        }
        printf("\n-----------------------");
    }
    return 0;
}
