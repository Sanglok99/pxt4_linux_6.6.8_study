#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(void)
{
    int fd;

    fd = open("/mnt/usb/test_dir/sanglok_test3.txt", O_RDWR | O_CREAT);

    if (fd == -1) {
        perror("failed\n");
        return EXIT_FAILURE;
    }

    printf("success\n");
    close(fd);
    return 0;
}
