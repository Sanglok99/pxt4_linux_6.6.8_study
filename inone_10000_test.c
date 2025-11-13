#include <stdio.h>      // for printf, sprintf, perror
#include <stdlib.h>     // for EXIT_SUCCESS, EXIT_FAILURE
#include <fcntl.h>      // for creat()
#include <unistd.h>     // for close()

#define NUM_FILES 10000
#define TARGET_DIR "/mnt/usb/syslab"

int main() {
    char filename[256];
    int fd; // file descriptor
    int i;

    printf("Starting to create %d files to allocate %d inodes...\n", NUM_FILES, NUM_FILES);

    for (i = 0; i < NUM_FILES; ++i) {
        sprintf(filename, "%s/testfile_%d", TARGET_DIR, i);

        fd = creat(filename, 0644);

        if (fd == -1) {
            perror("Error creating file");
            fprintf(stderr, "Failed on file number %d with name %s\n", i, filename);
			fprintf(stderr, "Please check if the directory '%s' exists and you have write permissions.\n", TARGET_DIR);
            return EXIT_FAILURE;
        }

        close(fd);

        if ((i + 1) % 1000 == 0) {
            printf("... %d files created.\n", i + 1);
        }
    }

    printf("\nSuccessfully created %d files. %d inodes have been allocated.\n", NUM_FILES, NUM_FILES);

    return EXIT_SUCCESS;
}
