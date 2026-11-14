#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>

int main()
{
    while (true) {
        pid_t zombie_process = fork();
        if (zombie_process == 0) {
            puts("Zombies");
            exit(0);
        }
        else if (zombie_process == -1) {
            puts("No zombies");
            exit(0);
        }
    }
}