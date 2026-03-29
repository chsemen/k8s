#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <inttypes.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char** argv, char**envp) {
  pid_t pid = fork();
  if (pid == -1) {
    return EXIT_FAILURE;
  }

  if (pid == 0) {
    fprintf(stdout, "child pid: %" PRIiMAX "\n", (intmax_t)getpid());
    execve("./pause.bin", argv, envp);
    exit(EXIT_SUCCESS);
  }

  fprintf(stdout, "parent: %" PRIiMAX "\n", (intmax_t)getpid());
  int exit_status;
  wait(&exit_status);

  return EXIT_SUCCESS;
}
