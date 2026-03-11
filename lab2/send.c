#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include "link_emulator/lib.h"
#include "include/utils.h"

#define HOST "172.20.10.2"
#define PORT 10000

#include "common.h"

int send_frame(char *buf, int size)
{
    /* TODO 1.1: Create a new frame. */
    struct Frame f;

    f.frame_delim_start[0] = DLE;
    f.frame_delim_start[1] = STX;

    /* TODO 2.1: Set the destination and source */
    f.source = 123131;
    f.dest = 123131;

    /* TODO 1.2: Copy the data from buffer to our frame structure */
    memset(f.payload, 0, 100);
    memcpy(f.payload, buf, size > 100 ? 100 : size);

    f.frame_delim_end[0] = DLE;
    f.frame_delim_end[1] = ETX;

    /* TODO 1.3: We can cast the frame to a char *, and iterate through sizeof(struct Frame) bytes calling send_bytes. */
    char *ptr = (char *)&f;
    for (int i = 0; i < sizeof(struct Frame); i++) {
        send_byte(ptr[i]);
    }

    return 0;
}

int main(int argc,char** argv){
    // Don't touch this
    init(HOST,PORT);

    /* TODO 1.0: Get some input in a buffer and call send_frame with it */
    char input_buffer[100];
    printf("[SENDER] Introduceti mesajul: ");
    
    if (fgets(input_buffer, sizeof(input_buffer), stdin)) {
        input_buffer[strcspn(input_buffer, "\n")] = 0;
        send_frame(input_buffer, strlen(input_buffer));
        printf("[SENDER] Am trimis mesajul text.\n");
    }

    /* TODO 3.1: Get a timestamp of the current time copy it in the the payload */
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    
    /* TODO 3.0: Update the maximum size of the payload in Frame to 100 (in common.h), send the frame */
    send_frame((char *)&ts, sizeof(struct timespec));
    printf("[SENDER] Am trimis timestamp-ul pentru latenta.\n");

    return 0;
}