#define _GNU_SOURCE
#include <unistd.h>
#include <sched.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mount.h>
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

int container(void *arg) {
    if (mount(NULL, "/", NULL, MS_REC | MS_PRIVATE, NULL) == -1) {
        perror("mount MS_PRIVATE");
        return EXIT_FAILURE;
    }

    // TODO: chroot

    if (mount("proc", "/proc", "proc", MS_NOSUID | MS_NODEV | MS_NOEXEC, NULL) == -1) {
        perror("mount /proc");
        return EXIT_FAILURE;
    }

    printf("child pid: %" PRIiMAX "\n", (intmax_t)getpid());

    pause();

    return EXIT_SUCCESS;
}

int main(void) {
    int flags = CLONE_NEWPID | CLONE_NEWNS;

    size_t stack_size = 1024 * 1024;

	char *stack = 0;
	if (NULL == (stack = malloc(stack_size))) {
        perror("can't allocate memory");
		return EXIT_FAILURE;
	}

    pid_t containerized_pid;

    if (-1 == (containerized_pid = clone(container, stack + stack_size, flags | SIGCHLD, NULL))) {
        perror("can't clone");
		return EXIT_FAILURE;
	}

    printf("%d\n", containerized_pid);

    int status;
    if (-1 == wait(&status)) {
        perror("can't wait");
        return EXIT_FAILURE;
    }

    if (WIFEXITED(status)) {
        status = WEXITSTATUS(status);
        printf("status: %d\n", status);
    }

    return EXIT_SUCCESS;
}