#ifndef PARSE_DATA_H
#define PARSE_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Positions {
    int currentStartPosition;
    int currentEndPosition;
    struct Positions* nextPosition;
} Positions;

typedef struct {
    char* currentWords;
    int numWords;
    int* positions;
    int numBytes;
} WordAttributes;

char* toCSV(char** words, int numWords);
WordAttributes* parseWordAttributes(char* fileData, int fileSize);
WordAttributes* loadFileByName(char* newFile);
WordAttributes* loadFile(int index);
WordAttributes* loadFileByPrefix(int index, char* prefix);
int* cleanAndGetPositions(Positions* firstPosition, int numWords);
void freeWordAttributes(WordAttributes* wordAttributes);
WordAttributes* splitWordAttributes(WordAttributes* original);

#endif
