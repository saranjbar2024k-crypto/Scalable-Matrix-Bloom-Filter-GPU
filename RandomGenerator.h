#ifndef RANDOM_GENERATOR_H
#define RANDOM_GENERATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char* generateRandomString(int numBytes);
int generateFile(char* fileName, int numBytes);
void generateFiles(int numFiles, int batchSize);
void generateFilesPrefix(int numFiles, int batchSize, char* prefix);

#endif
