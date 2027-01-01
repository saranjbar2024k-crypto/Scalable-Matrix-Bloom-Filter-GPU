#include "Hash.h"
#include <cstdio>

unsigned long djb2Hash(unsigned char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = (int)*str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

unsigned long sdbmHash(unsigned char* str) {
    unsigned long hash = 0;
    int c = 0;
    while ((c = (int)*str++)) {
        hash = c + (hash << 6) + (hash << 16) - hash;
    }
    return hash;
}

unsigned long djb2HashOffset(char* str, int start) {
    unsigned long hash = 5381;
    int c;
    for (; str[start] != ',' && str[start] != '\0'; start++) {
        c = (int)str[start];
        hash = ((hash << 5) + hash) + c;
    }
    return hash;
}

unsigned long sdbmHashOffset(char* str, int start) {
    unsigned long hash = 0;
    int c = 0;
    for (; str[start] != ',' && str[start] != '\0'; start++) {
        c = (unsigned char)str[start];
        hash = c + (hash << 6) + (hash << 16) - hash;
    }
    return hash;
}
