#include <stdio.h>
#include <unistd.h>

int global = 10;

int main() {
    int local = 20;
    pid_t pid = fork();

    if (pid == 0) {
        global++;
        local++;
        printf("Child:  global=%d  local=%d\n", global, local);
    } else {
        sleep(1);
        printf("Parent: global=%d  local=%d\n", global, local);
    }
    return 0;
}
