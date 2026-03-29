#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {
    size_t size = 1024 * 1024 * 1024; // 1g
    void *buf = malloc(size);
    if (buf == NULL) {
        perror("can't allocate memory");
        return EXIT_FAILURE;
    }
    // explicit_bzero(buf, size);

    pause();

    free(buf);

    return EXIT_SUCCESS;
}