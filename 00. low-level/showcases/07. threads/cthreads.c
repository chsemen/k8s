#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <threads.h>

int run(void *arg) {
  // not safe, just for demo
  fprintf(stdout, "process pid: %d, thread pid: %d\n", getpid(), gettid());
  pause();
  return EXIT_SUCCESS;
}

int main() {
  fprintf(stdout, "main pid: %d\n", getpid());

  thrd_t thrd;
  thrd_create(&thrd, run, NULL);

  int result;
  thrd_join(thrd, &result);

  return EXIT_SUCCESS;
}
