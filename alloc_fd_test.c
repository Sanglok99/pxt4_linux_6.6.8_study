#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/resource.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

#define NUM_THREADS 8
#define FILES_PER_THREAD 150

pid_t gettid() {
    return syscall(SYS_gettid);
}

void* thread_worker(void* arg) {
    int thread_id = *(int*)arg;
    int fds[FILES_PER_THREAD];

    int index = *(int*)arg;
    pid_t tid = gettid();
    printf("[user thread index %d] has TID: %d\n", index, tid);

    printf("Thread %d starting\n", thread_id);
    
    // Open files sequentially
    for (int i = 0; i < FILES_PER_THREAD; i++) {
        char filename[64];
        snprintf(filename, sizeof(filename), "/mnt/usb/tmp/test_%d_%d.txt", thread_id, i);
        
        int fd = open(filename, O_CREAT | O_RDWR, 0644);
        if (fd >= 0) {
            fds[i] = fd;
            printf("Thread %d: opened file %d, fd = %d\n", thread_id, i, fd);
            unlink(filename);  // Remove file immediately
        } else {
            printf("Thread %d: failed to open file %d\n", thread_id, i);
            fds[i] = -1;
        }
        
        usleep(1000);  // 1ms delay
    }
    
    // Close all files
    for (int i = 0; i < FILES_PER_THREAD; i++) {
        if (fds[i] >= 0) {
            close(fds[i]);
            printf("Thread %d: closed fd %d\n", thread_id, fds[i]);
        }
    }
    
    printf("Thread %d completed\n", thread_id);
    return NULL;
}

int main() {
    struct rlimit rl;
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    
    getrlimit(RLIMIT_NOFILE, &rl);
    printf("Before: soft = %ld, hard = %ld\n", rl.rlim_cur, rl.rlim_max);

    rl.rlim_cur = rl.rlim_max;
    setrlimit(RLIMIT_NOFILE, &rl);

    getrlimit(RLIMIT_NOFILE, &rl);
    printf("After : soft = %ld, hard = %ld\n", rl.rlim_cur, rl.rlim_max);

    printf("Starting %d threads, each opening %d files\n", NUM_THREADS, FILES_PER_THREAD);
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_worker, &thread_ids[i]);
    }
    
    // Wait for all threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("All threads completed\n");
    printf("Check kernel messages: dmesg | grep my_alloc_fd\n");
    
    return 0;
}

