#ifndef HASH_H
#define HASH_H

unsigned long djb2Hash(unsigned char* str);
unsigned long sdbmHash(unsigned char* str);
unsigned long djb2HashOffset(char* str, int start);
unsigned long sdbmHashOffset(char* str, int start);

#endif
