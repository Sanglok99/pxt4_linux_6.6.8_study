#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(void)
{
	int fd;
	
	fd = open("/mnt/usb/syslab/a.txt", O_RDWR | O_CREAT, 0644);

	if (fd == -1) {
		perror("failed\n");
		return EXIT_FAILURE;
	}		

	printf("success\n");
	close(fd);
	
    if (unlink("/mnt/usb/syslab/a.txt") == -1) {
        perror("unlink failed");
        return EXIT_FAILURE;
    }

    printf("file deleted\n");

    return 0;
}
