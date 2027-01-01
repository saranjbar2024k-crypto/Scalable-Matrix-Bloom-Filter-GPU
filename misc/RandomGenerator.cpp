#include "../RandomGenerator.h"

char* generateRandomString(int numBytes) {
    char* randomString = (char*)malloc(numBytes);
    for (int i = 0; i < numBytes - 1; i++) {
        randomString[i] = (char)(rand() % 57 + 65);
    }
    randomString[numBytes - 1] = ',';
    return randomString;
}

int generateFile(char* fileName, int numBytes) {
    int totalBytesAdded = 0;
    int numWords = 0;
    char* fileBuffer = (char*)malloc(sizeof(char) * numBytes);
    while (1) {
        int numBytesString = rand() % 50 + 2;
        char* randomString = generateRandomString(numBytesString);
        if (totalBytesAdded + numBytesString >= numBytes) {
            free(randomString);
            break;
        }
        memcpy(fileBuffer + totalBytesAdded, randomString, numBytesString);
        free(randomString);
        totalBytesAdded += numBytesString;
        numWords++;
    }
    FILE* generatedFile = fopen(fileName, "w");
    fwrite(fileBuffer, sizeof(char), totalBytesAdded, generatedFile);
    fclose(generatedFile);
    free(fileBuffer);
    return numWords;
}

void generateFiles(int numFiles, int batchSize) {
    srand((unsigned int)time(0));
    for (int i = 0; i < numFiles; i++) {
        char* newFile = (char*)malloc(sizeof(char) * FILENAME_MAX);
        sprintf(newFile, "%i.txt", i);
        generateFile(newFile, batchSize);
        free(newFile);
    }
}

void generateFilesPrefix(int numFiles, int batchSize, char* prefix) {
    srand((unsigned int)time(0) + 1);
    for (int i = 0; i < numFiles; i++) {
        char* newFile = (char*)malloc(sizeof(char) * FILENAME_MAX);
        sprintf(newFile, "%s%i.txt", prefix, i);
        generateFile(newFile, batchSize);
        free(newFile);
    }
}
