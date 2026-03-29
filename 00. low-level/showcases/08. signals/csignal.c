#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void sig_handler(int signum) {
  // not secure
  fprintf(stdout, "signal catched: %d\n", signum);
}

int main() {
  fprintf(stdout, "pid: %d\n", getpid());
  signal(SIGTERM, sig_handler);

  while (1) {
    fprintf(stdout, "wait\n");
    sleep(5);
  }

  return EXIT_SUCCESS;
}
