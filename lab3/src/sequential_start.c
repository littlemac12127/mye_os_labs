#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int, char* argv[])
{
    pid_t child = fork();
    if (child == 0)
        execv("./sequential_min_max", argv);
    else
        wait(NULL);
    return 0;
}


