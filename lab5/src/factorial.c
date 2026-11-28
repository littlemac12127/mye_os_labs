#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <stdbool.h>
#include <pthread.h>

#include <sys/time.h>

static u_int64_t result = 1;
static u_int64_t mod = 0;

pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;

struct mod_factorial_args {
    u_int64_t start;
    u_int64_t end;
};

void* calculate_mod_factorial(void *args)
{
    struct mod_factorial_args *fact_args = (struct mod_factorial_args *)args;
    u_int64_t local_result = 1;
    for (int i = fact_args->start; i < fact_args->end; ++i) {
        local_result = (local_result * i) % mod;
        if (local_result == 0)
            break;
    }

    pthread_mutex_lock(&mut);
    result = (result * local_result) % mod;
    pthread_mutex_unlock(&mut);
}

int main(int argc, char* argv[])
{  
    u_int64_t k = 0;
    u_int32_t pnum = 0;

    while (true) {
        static struct option options[] = {
        {"k", required_argument, 0, 0},
        {"pnum", required_argument, 0, 0},
        {"mod", required_argument, 0, 0},
        {0, 0, 0, 0}
        };

        int option_index = 0;
        int c = getopt_long(argc, argv, "f", options, &option_index);

        if (c == -1) break;

        switch (c) {
        case 0:
            switch (option_index) {
            case 0:
                k = atoi(optarg);
                if (k <= 0) {
                    puts("k size must be a positive integer");
                    return -1;
                }
                break;
            case 1:
                pnum = atoi(optarg);
                if (pnum <= 0) {
                    puts("Threads number must be a positive integer");
                    return -1;
                }
                break;
            case 2:
                mod = atoi(optarg);
                if (mod <= 0) {
                    puts("Modulo must be a positive integer");
                    return -1;
                }
                break;
            defalut:
                printf("Index %d is out of options\n", option_index);
            }
            break;

        case '?':
            break;

        default:
            printf("getopt returned character code 0%o?\n", c);
            break;
        }
    }

    if (k == 0 || pnum == -0 || mod == 0) {
        printf("Usage: %s --k \"num\" --pnum \"num\" --mod \"num\" \n", argv[0]);
        return 1;
    }
    
    if (k <= 1) {
        printf("Result: %lu\n(by k < 1)\n", k % mod);
        return 0;
    }

    if (k > mod) {
        puts("Result: 0\n(by k > mod)");
        return 0;
    }

    pthread_t threads[pnum];

    struct timeval start_time;
    gettimeofday(&start_time, NULL);
    
    struct mod_factorial_args args[pnum];

    for (int i = 0; i < pnum; ++i) {
        args[i].start = i * (k / pnum) + 1;
        args[i].end = (i == pnum - 1 ? k + 1 : (i + 1) * (k / pnum)) + 1;

        if (pthread_create(&threads[i], NULL, calculate_mod_factorial, (void *)&args[i])) {
            printf("Error: pthread_create failed!\n");
            return 1;
        }
    }

    for (int i = 0; i < pnum; ++i)
        pthread_join(threads[i], NULL);

    struct timeval finish_time;
    gettimeofday(&finish_time, NULL);

    double elapsed_time = (finish_time.tv_sec - start_time.tv_sec) * 1000.0;
    elapsed_time += (finish_time.tv_usec - start_time.tv_usec) / 1000.0;
    
    printf("Result: %lu\n", result);
    printf("Elapsed time: %f ms\n", elapsed_time);
}