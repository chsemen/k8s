#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <inttypes.h>

int main(void) {
    printf("pid: %" PRIiMAX "\n", (intmax_t)getpid());

    long sum;
    while (true) {
        sum++;
    }
    

    return EXIT_SUCCESS;
}