#include "../ParseArgs.h"
#include "../RandomGenerator.h"
#include "../ParseData.h"
#include "Hash.h"

void insertWords(char* bloom, BloomOptions_t* bloomOptions_t, WordAttributes* wordAttributes) {
    for (int numWordsProcessed = 0; numWordsProcessed < wordAttributes->numWords; numWordsProcessed++) {
        for (int y = 0; y < bloomOptions_t->numHashes; y++) {
            unsigned long firstValue = djb2HashOffset(wordAttributes->currentWords, wordAttributes->positions[numWordsProcessed]) % bloomOptions_t->size;
            unsigned long secondValue = sdbmHashOffset(wordAttributes->currentWords, wordAttributes->positions[numWordsProcessed]) % bloomOptions_t->size;
            int value = (firstValue + ((y * y) * secondValue) % bloomOptions_t->size) % bloomOptions_t->size;
            bloom[value] = 1;
        }
    }
}

void queryWords(char* bloom, BloomOptions_t* bloomOptions_t, WordAttributes* wordAttributes, char* resultVector) {
    for (int numWordsProcessed = 0; numWordsProcessed < wordAttributes->numWords; numWordsProcessed++) {
        int isTrue = 1;
        for (int y = 0; y < bloomOptions_t->numHashes; y++) {
            unsigned long firstValue = djb2HashOffset(wordAttributes->currentWords, wordAttributes->positions[numWordsProcessed]) % bloomOptions_t->size;
            unsigned long secondValue = sdbmHashOffset(wordAttributes->currentWords, wordAttributes->positions[numWordsProcessed]) % bloomOptions_t->size;
            int value = (firstValue + ((y * y) * secondValue) % bloomOptions_t->size) % bloomOptions_t->size;
            if (bloom[value] != 1) {
                isTrue = 0;
                break;
            }
        }
        resultVector[numWordsProcessed] = isTrue ? 1 : 0;
    }
}

int main(int argc, char** argv) {
    if (wasArgSpecified("--help", argv, argc) != 0) {
        printHelp();
        return 0;
    }
    BloomOptions_t bloomOptions_t;
    setDefault(&bloomOptions_t);
    getConfiguration(&bloomOptions_t, argv, argc);
    if (!wasArgSpecified("--silent", argv, argc)) showDetails(&bloomOptions_t);

    if (wasArgSpecified("--generate", argv, argc) != 0) {
        generateFiles(bloomOptions_t.numBatches, bloomOptions_t.batchSize);
        generateFilesPrefix(bloomOptions_t.falseBatches, bloomOptions_t.batchSize, (char*)"q");
        return 0;
    }

    char* bloom = (char*)malloc(sizeof(char) * bloomOptions_t.size);
    memset(bloom, 0, bloomOptions_t.size);

    for (int i = 0; i < bloomOptions_t.numBatches; i++) {
        WordAttributes* wordAttributes = loadFile(i);
        if (wordAttributes) {
            insertWords(bloom, &bloomOptions_t, wordAttributes);
            freeWordAttributes(wordAttributes);
        }
    }

    int numTrue = 0, numCalcTrue = 0, numFalse = 0, numCalcFalse = 0;
    for (int i = 0; i < bloomOptions_t.trueBatches; i++) {
        WordAttributes* wordAttributes = loadFile(i);
        if (!wordAttributes) continue;
        numTrue += wordAttributes->numWords;
        char* resultVector = (char*)calloc(wordAttributes->numWords, sizeof(char));
        queryWords(bloom, &bloomOptions_t, wordAttributes, resultVector);
        for (int x = 0; x < wordAttributes->numWords; x++) {
            if (resultVector[x] == 0) numCalcFalse += 1;
            else numCalcTrue += 1;
        }
        freeWordAttributes(wordAttributes);
        free(resultVector);
    }

    for (int i = 0; i < bloomOptions_t.falseBatches; i++) {
        WordAttributes* wordAttributes = loadFileByPrefix(i, (char*)"q");
        if (!wordAttributes) continue;
        numFalse += wordAttributes->numWords;
        char* resultVector = (char*)calloc(wordAttributes->numWords, sizeof(char));
        queryWords(bloom, &bloomOptions_t, wordAttributes, resultVector);
        for (int x = 0; x < wordAttributes->numWords; x++) {
            if (resultVector[x] == 0) numCalcFalse += 1;
            else numCalcTrue += 1;
        }
        freeWordAttributes(wordAttributes);
        free(resultVector);
    }

    printf("calcTrue: %i KnownTrue: %i \ncalcFalse: %i KnownFalse: %i\n",
           numCalcTrue, numTrue, numCalcFalse, numFalse);

    if (bloomOptions_t.fileName != 0) writeBloomFilterToFile(&bloomOptions_t, bloom);
    free(bloom);
    return 0;
}
