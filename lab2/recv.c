#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include "link_emulator/lib.h"
#include "include/utils.h"

#define HOST "0.0.0.0"
#define PORT 10001

#include "common.h"

static int ID = 123131;

int recv_frame(char *buf, int size)
{
    /* TODO 1.1: Call recv_byte() until we receive the frame start delimitator. */
    char c1, c2;
    c1 = recv_byte();
    c2 = recv_byte();

    while (!(c1 == DLE && c2 == STX)) {
        c1 = c2;
        c2 = recv_byte();
    }

    struct Frame f;
    f.frame_delim_start[0] = c1;
    f.frame_delim_start[1] = c2;

    /* TODO 1.2: Read bytes and copy them to buff until we receive the end of the frame */
    char *ptr = (char *)&f + 2;
    for (int i = 0; i < sizeof(struct Frame) - 2; i++) {
        ptr[i] = recv_byte();
    }

    /* TODO 2.1: The first two 2 * sizeof(int) bytes represent sender and receiver ID */
    /* TODO 2.2: Check that the frame was sent to me */
    if (f.dest != ID) {
        return -1;
    }

    memcpy(buf, f.payload, 100);

    /* If everything went well return the number of bytes received */
    return 100;
}

int main(int argc,char** argv){
    /* Don't modify this */
    init(HOST,PORT);

    char buffer[100];
    
    /* TODO 1.0: Allocate a buffer and call recv_frame pentru text */
    if (recv_frame(buffer, 100) > 0) {
        printf("[RECEIVER] Mesaj text primit: %s\n", buffer);
    }

    /* TODO 3: Measure latency in a while loop for any frame that contains a timestamp we receive, print frame_size and latency */
    while (1) {
        int res = recv_frame(buffer, 100);
        if (res > 0) {
            struct timespec start_time, end_time;
            clock_gettime(CLOCK_MONOTONIC, &end_time);
            
            memcpy(&start_time, buffer, sizeof(struct timespec));
            
            long latency_us = (end_time.tv_sec - start_time.tv_sec) * 1000000L +
                              (end_time.tv_nsec - start_time.tv_nsec) / 1000L;
            
            printf("[RECEIVER] Frame size: %ld bytes, Latency: %ld us\n", sizeof(struct Frame), latency_us);
            break;
        }
    }

    printf("[RECEIVER] Finished transmission\n");
    return 0;
}