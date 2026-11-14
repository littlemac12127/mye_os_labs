#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>

#include <getopt.h>

#include "find_min_max.h"
#include "utils.h"

int pnum;
pid_t* children;

void kill_pids(int sig)
{
  puts("Timed out");
  for (int i = 0; i < pnum; ++i) {
    kill(children[i], SIGKILL);
    waitpid(children[i], NULL, WNOHANG);
  }
  exit(0);
}

int main(int argc, char **argv) {
  int seed = -1;
  int array_size = -1;
  pnum = -1;
  int timeout = -1;
  bool with_files = false;

  while (true) {
    int current_optind = optind ? optind : 1;

    static struct option options[] = {{"seed", required_argument, 0, 0},
                                      {"array_size", required_argument, 0, 0},
                                      {"pnum", required_argument, 0, 0},
                                      {"by_files", no_argument, 0, 'f'},
                                      {"timeout", required_argument, 0, 0},
                                      {0, 0, 0, 0}};

    int option_index = 0;
    int c = getopt_long(argc, argv, "f", options, &option_index);

    if (c == -1) break;

    switch (c) {
      case 0:
        switch (option_index) {
          case 0:
            seed = atoi(optarg);
            if (seed <= 0) {
              puts("Seed must be a positive integer");
              return -1;
            }
            break;
          case 1:
            array_size = atoi(optarg);
            if (array_size <= 0) {
              puts("Array size must be a positive integer");
              return -1;
            }
            break;
          case 2:
            pnum = atoi(optarg);
            if (pnum <= 0) {
              puts("Pipes amount must be a positive integer");
              return -1;
            }
            break;
          case 3:
            with_files = true;
            break;
          case 4:
            timeout = atoi(optarg);
            if (timeout <= 0) {
              puts("Timeout cannot be less than 1");
              return -1;
            }
            break;
          defalut:
            printf("Index %d is out of options\n", option_index);
        }
        break;
      case 'f':
        with_files = true;
        break;

      case '?':
        break;

      default:
        printf("getopt returned character code 0%o?\n", c);
    }
  }

  if (optind < argc) {
    puts("Has at least one no option argument");
    return 1;
  }

  if (seed == -1 || array_size == -1 || pnum == -1) {
    printf("Usage: %s --seed \"num\" --array_size \"num\" --pnum \"num\" \n",
           argv[0]);
    return 1;
  }

  int *array = malloc(sizeof(int) * array_size);
  GenerateArray(array, array_size, seed);
  int active_child_processes = 0;

  struct timeval start_time;
  gettimeofday(&start_time, NULL);
  
  int pipes[pnum][2];
  char files[pnum][30];
  for (int i = 0; i < pnum; ++i)
    sprintf(files[i], "sync%02d.bin", i);

  if (timeout > 0) {
    printf("Timeout set: %d seconds\n", timeout);
    alarm(timeout);
    signal(SIGALRM, kill_pids);
  }

  children = (pid_t*)malloc(sizeof(pid_t) * pnum);

  for (int i = 0; i < pnum; i++) {
    pipe(pipes[i]);
    pid_t child_pid = fork();
    children[i] = child_pid;

    if (child_pid >= 0) {
      // successful fork
      active_child_processes += 1;
      if (child_pid == 0) {
        int begin = i * (array_size / pnum);
        int end = (i == array_size-1) ? array_size : (i + 1) * (array_size / pnum);

        struct MinMax local_res = GetMinMax(array, begin, end);

        if (with_files) {
          FILE* file = fopen(files[i], "wb");
          fwrite(&local_res, sizeof(struct MinMax), 1, file);
          fclose(file);
        } else {
          write(pipes[i][1], &local_res, sizeof(struct MinMax));
          close(pipes[i][1]);
        }
        return 0;
      }

    } else {
      puts("Fork failed!");
      return 1;
    }
  }

  while (active_child_processes > 0) {
    wait(NULL);
    active_child_processes -= 1;
  }

  struct MinMax local_res = {INT_MAX, INT_MIN};
  struct MinMax final_res = {INT_MAX, INT_MIN};

  for (int i = 0; i < pnum; i++) {
    if (with_files) {
      FILE* file = fopen(files[i], "rb");
      fread(&local_res, sizeof(struct MinMax), 1, file);
      fclose(file);
    } else {
      read(pipes[i][0], &local_res, sizeof(struct MinMax));
      close(pipes[i][0]);
    }

    if (local_res.min < final_res.min) final_res.min = local_res.min;
    if (local_res.max > final_res.max) final_res.max = local_res.max;
  }

  struct timeval finish_time;
  gettimeofday(&finish_time, NULL);

  double elapsed_time = (finish_time.tv_sec - start_time.tv_sec) * 1000.0;
  elapsed_time += (finish_time.tv_usec - start_time.tv_usec) / 1000.0;

  free(array);
  if (with_files)
    for (int i = 0; i < pnum; ++i)
      remove(files[i]);

  printf("Min: %d\n", final_res.min);
  printf("Max: %d\n", final_res.max);
  printf("Elapsed time: %fms\n", elapsed_time);
  fflush(NULL);
  return 0;
}