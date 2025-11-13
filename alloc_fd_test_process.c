#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/resource.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    int fd;
    printf("[user process index 0] has PID: %d\n", getpid());
    pid_t p = fork();

    if(p < 0) {
        perror("fork fail");
        exit(1);
    }
    
    printf("[user process index 1] has PID: %d\n", getpid());

    fd = open("/mnt/usb/alloc_fd_test1.txt", O_RDWR | O_CREAT, 0644);

    if (fd == -1) {
        perror("failed\n");
        return EXIT_FAILURE;
    }

    printf("success\n");
    close(fd);
    
    return 0;
}

