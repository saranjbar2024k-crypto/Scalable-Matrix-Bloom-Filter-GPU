#ifndef PARSE_ARGS_H
#define PARSE_ARGS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int size;
    int numHashes;
    int batchSize;
    int numBatches;
    int trueBatches;
    int falseBatches;
    int numTrueBatchInsertions;
    int device;
    float prob;
    char* fileName;
    char* pbfOutput;
} BloomOptions_t;

void setDefault(BloomOptions_t* opt);
void getConfiguration(BloomOptions_t* opt, char** argv, int argc);
int wasArgSpecified(const char* arg, char** argv, int argc);
void showDetails(BloomOptions_t* opt);
void printHelp();
void writeBloomFilterToFile(BloomOptions_t* opt, char* bloom);

#endif
