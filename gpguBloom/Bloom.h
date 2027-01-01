#ifndef BLOOM_H
#define BLOOM_H

#include <cuda.h>
#include <cuda_runtime.h>
#include <curand_kernel.h>
#include <time.h>

extern int* allocateAndCopyIntegers(int* array, int length);
extern cudaError_t freeIntegers(int* dev_array);
extern char* allocateAndCopyChar(char* array, int length);
extern cudaError_t freeChars(char* dev_array);
extern cudaError_t copyCharsToHost(char* array, char* dev_array, int length);
extern cudaError_t copyIntegersToHost(int* array, int* dev_array, int length);

extern cudaError_t insertWords(char* dev_bloom, int size, char* words,
                               int* offsets, int numWords, int numBytes, int numHashes, int device);

extern cudaError_t insertWordsPBF(char* dev_bloom, int size, char* words,
                                  int* offsets, int numWords, int numBytes, int numHashes, int device,
                                  float prob, int randOffset);

extern cudaError_t queryWords(char* dev_bloom, int size, char* words,
                              int* offsets, int numWords, int numBytes, int numHashes, int device,
                              char* results);

extern cudaError_t queryWordsPBF(char* dev_bloom, int size, char* words,
                                 int* offsets, int numWords, int numBytes, int numHashes, int device,
                                 int* results);

#endif
