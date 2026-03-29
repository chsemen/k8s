#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <inttypes.h>

int main() {
  fprintf(stdout, "process pid: %" PRIiMAX "\n", (intmax_t)getpid());
  pause();
  return EXIT_SUCCESS;
}
