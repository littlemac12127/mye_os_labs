#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Общее значение для обоих потоков
int common = 0;
pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;

void do_one_thing(int *pnum_times) {
  int work;

  for (int i = 0; i < 50; ++i) {
    // pthread_mutex_lock(&mut);

    printf("one: ");
    work = *pnum_times;
    printf("counter = %d\n", work);

    // Увеличиваем, но не записываем обратно
    work++;
    // Длинный цикл
    for (int k = 0; k < 500000; ++k);
    // Записываем обратно увеличенное значение
    *pnum_times = work;

    // pthread_mutex_unlock(&mut);
  }
}

void do_another_thing(int *pnum_times) {
  int work;
  
  for (int i = 0; i < 50; ++i) {
    // pthread_mutex_lock(&mut);

    printf("two: ");
    work = *pnum_times;
    printf("counter = %d\n", work);

    // Увеличиваем, но не записываем обратно
    work++;
    // Длинный цикл
    for (int k = 0; k < 500000; ++k);
    // Записываем обратно увеличенное значение
    *pnum_times = work;

	  // pthread_mutex_unlock(&mut);
  }
}

void do_wrap_up(int counter) {
  printf("All done, counter = %d\n", counter);
}

int main() {
  pthread_t thread1, thread2;

  if (pthread_create(&thread1, NULL, (void *)do_one_thing, (void *)&common) != 0) {
    perror("pthread_create");
    exit(1);
  }

  if (pthread_create(&thread2, NULL, (void *)do_another_thing, (void *)&common) != 0) {
    perror("pthread_create");
    exit(1);
  }

  if (pthread_join(thread1, NULL) != 0) {
    perror("pthread_join");
    exit(1);
  }

  if (pthread_join(thread2, NULL) != 0) {
    perror("pthread_join");
    exit(1);
  }

  do_wrap_up(common);

  return 0;
}
