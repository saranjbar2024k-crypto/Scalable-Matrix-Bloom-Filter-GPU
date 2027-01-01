#include "Bloom.h"
#include <stdio.h>

int* allocateAndCopyIntegers(int* array, int length) {
    int* dev_int;
    cudaError_t result = cudaMalloc((void**)&dev_int, length * sizeof(int));
    if (result != cudaSuccess) {
        printf("Could not allocate memory for the integers\n");
        return 0;
    }
    result = cudaMemcpy(dev_int, array, sizeof(int) * length, cudaMemcpyHostToDevice);
    if (result != cudaSuccess) {
        printf("Could not copy the integers to the device\n");
        return 0;
    }
    return dev_int;
}

cudaError_t freeIntegers(int* dev_array) {
    return cudaFree(dev_array);
}

char* allocateAndCopyChar(char* array, int length) {
    char* dev_array;
    cudaError_t result = cudaMalloc((void**)&dev_array, length * sizeof(char));
    if (result != cudaSuccess) {
        printf("Could not allocate the char array\n");
        return 0;
    }
    result = cudaMemcpy(dev_array, array, sizeof(char) * length, cudaMemcpyHostToDevice);
    if (result != cudaSuccess) {
        printf("Could not copy the char array to the device\n");
        return 0;
    }
    return dev_array;
}

cudaError_t freeChars(char* dev_array) {
    return cudaFree(dev_array);
}

cudaError_t copyCharsToHost(char* array, char* dev_array, int length) {
    return cudaMemcpy(array, dev_array, sizeof(char) * length, cudaMemcpyDeviceToHost);
}

cudaError_t copyIntegersToHost(int* array, int* dev_array, int length) {
    return cudaMemcpy(array, dev_array, sizeof(int) * length, cudaMemcpyDeviceToHost);
}

__device__ unsigned long djb2Hash(unsigned char* str, int start) {
    unsigned long hash = 5381;
    int c;
    while (str[start] != ',' && str[start] != '\0') {
        c = (int)str[start];
        hash = ((hash << 5) + hash) + c;
        start++;
    }
    return hash;
}

__device__ unsigned long sdbmHash(unsigned char* str, int start) {
    unsigned long hash = 0;
    int c = 0;
    while (str[start] != ',' && str[start] != '\0') {
        c = (int)str[start];
        hash = c + (hash << 6) + (hash << 16) - hash;
        start++;
    }
    return hash;
}

__global__ void insertWordsGpuSimple(char* dev_bloom, int size, char* dev_words,
                                     int* dev_positions, int numWords, int numHashes) {
    int wordIdx = blockIdx.x * blockDim.x + threadIdx.x;
    if (wordIdx >= numWords) return;

    int startPos = dev_positions[wordIdx];
    unsigned long firstValue = djb2Hash((unsigned char*)dev_words, startPos) % size;
    unsigned long secondValue = sdbmHash((unsigned char*)dev_words, startPos) % size;

    for (int y = 0; y < numHashes; y++) {
        int setIdx = (firstValue + ((y * y) * secondValue) % size) % size;
        dev_bloom[setIdx] = 1;
    }
}

__global__ void queryWordsGpuSimple(char* dev_bloom, int size, char* dev_words,
                                    int* dev_positions, char* dev_results, int numWords, int numHashes) {
    int wordIdx = blockIdx.x * blockDim.x + threadIdx.x;
    if (wordIdx >= numWords) return;

    int startPos = dev_positions[wordIdx];
    unsigned long firstValue = djb2Hash((unsigned char*)dev_words, startPos) % size;
    unsigned long secondValue = sdbmHash((unsigned char*)dev_words, startPos) % size;

    char isTrue = 1;
    for (int y = 0; y < numHashes; y++) {
        int getIdx = (firstValue + ((y * y) * secondValue) % size) % size;
        if (dev_bloom[getIdx] == 0) {
            isTrue = 0;
            break;
        }
    }
    dev_results[wordIdx] = isTrue;
}

cudaError_t insertWords(char* dev_bloom, int size, char* words,
                        int* offsets, int numWords, int numBytes, int numHashes, int device) {
    cudaSetDevice(device);
    int* dev_offsets = allocateAndCopyIntegers(offsets, numWords);
    if (!dev_offsets) return cudaGetLastError();

    char* dev_words = allocateAndCopyChar(words, numBytes);
    if (!dev_words) { freeIntegers(dev_offsets); return cudaGetLastError(); }

    int threadsPerBlock = 256;
    int blocksPerGrid = (numWords + threadsPerBlock - 1) / threadsPerBlock;

    insertWordsGpuSimple<<<blocksPerGrid, threadsPerBlock>>>(
        dev_bloom, size, dev_words, dev_offsets, numWords, numHashes);
    cudaDeviceSynchronize();

    cudaError_t error = cudaGetLastError();
    freeChars(dev_words);
    freeIntegers(dev_offsets);
    return error;
}

cudaError_t queryWords(char* dev_bloom, int size, char* words,
                       int* offsets, int numWords, int numBytes, int numHashes, int device,
                       char* results) {
    cudaSetDevice(device);
    int* dev_offsets = allocateAndCopyIntegers(offsets, numWords);
    if (!dev_offsets) return cudaGetLastError();

    char* dev_words = allocateAndCopyChar(words, numBytes);
    if (!dev_words) { freeIntegers(dev_offsets); return cudaGetLastError(); }

    char* dev_results = allocateAndCopyChar(results, numWords);
    if (!dev_results) { freeChars(dev_words); freeIntegers(dev_offsets); return cudaGetLastError(); }

    int threadsPerBlock = 256;
    int blocksPerGrid = (numWords + threadsPerBlock - 1) / threadsPerBlock;

    queryWordsGpuSimple<<<blocksPerGrid, threadsPerBlock>>>(
        dev_bloom, size, dev_words, dev_offsets, dev_results, numWords, numHashes);
    cudaDeviceSynchronize();

    cudaError_t error = cudaGetLastError();
    copyCharsToHost(results, dev_results, numWords);
    freeChars(dev_words);
    freeChars(dev_results);
    freeIntegers(dev_offsets);
    return error;
}

cudaError_t insertWordsPBF(char* dev_bloom, int size, char* words,
                           int* offsets, int numWords, int numBytes, int numHashes, int device,
                           float prob, int randOffset) {
    return insertWords(dev_bloom, size, words, offsets, numWords, numBytes, numHashes, device);
}

cudaError_t queryWordsPBF(char* dev_bloom, int size, char* words,
                          int* offsets, int numWords, int numBytes, int numHashes, int device,
                          int* results) {
    return cudaSuccess;
}
