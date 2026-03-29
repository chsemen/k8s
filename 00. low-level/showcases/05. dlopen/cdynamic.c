#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <inttypes.h>
#include <dlfcn.h>

int main() {
  fprintf(stdout, "process pid: %" PRIiMAX "\n", (intmax_t)getpid());

  fprintf(stdout, "press any key to continue\n");
  getchar();

  void *handle = dlopen("libsum.so", RTLD_LAZY);
  if (!handle) {
    fprintf(stderr, "%s\n", dlerror());
    exit(EXIT_FAILURE);
  }

  dlerror();

  typeof(int (int, int)) *sumfn = (typeof(int (int, int)) *)dlsym(handle, "sum");

  char* error = dlerror();
  if (error != NULL) {
    fprintf(stderr, "%s\n", error);
    exit(EXIT_FAILURE);
  }

  int result = (*sumfn)(1, 2);
  fprintf(stdout, "result: %d\n", result);

  pause();
  return EXIT_SUCCESS;
}
