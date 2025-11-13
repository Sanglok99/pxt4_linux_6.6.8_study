#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(void)
{
    int fd;

    fd = open("/mnt/usb/syslab/a.txt", O_RDONLY);

    if (fd == -1) {
        perror("open failed");
        return EXIT_FAILURE;
    }

    printf("File opened successfully in read-only mode.\n");
    close(fd);

    return 0;
}
