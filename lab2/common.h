#ifndef COMMON_H
#define COMMON_H

#define DLE (char)0
#define STX (char)2
#define ETX (char)3

/* Atributul este folosit pentru a anunta compilatorul sa nu alinieze structura */
/* DELIM | SOURCE | DEST | PAYLOAD | DELIM */
struct __attribute__((packed)) Frame {
    char frame_delim_start[2];

    /* TODO 2: Add source and destination */
    int source;
    int dest;
    char payload[100];
    char frame_delim_end[2];
};

#endif