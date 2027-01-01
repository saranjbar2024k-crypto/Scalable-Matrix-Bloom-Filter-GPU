#include "../RandomGenerator.h"
#include "../ParseData.h"
#include "../ParseArgs.h"
#include "Bloom.h"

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

    char* dev_bloom = allocateAndCopyChar(bloom, bloomOptions_t.size);
    if (dev_bloom == 0) {
        printf("Could not allocate the bloom filter\n");
        return -1;
    }

    for (int i = 0; i < bloomOptions_t.numBatches; i++) {
        WordAttributes* wordAttributes = loadFile(i);
        if (wordAttributes) {
            insertWords(dev_bloom, bloomOptions_t.size, wordAttributes->currentWords,
                        wordAttributes->positions, wordAttributes->numWords,
                        wordAttributes->numBytes, bloomOptions_t.numHashes, bloomOptions_t.device);
            freeWordAttributes(wordAttributes);
        }
    }

    int numTrue = 0, numCalcTrue = 0, numFalse = 0, numCalcFalse = 0;
    for (int i = 0; i < bloomOptions_t.trueBatches; i++) {
        WordAttributes* wordAttributes = loadFile(i);
        if (!wordAttributes) continue;
        numTrue += wordAttributes->numWords;
        char* resultVector = (char*)malloc(sizeof(char) * wordAttributes->numWords);
        memset(resultVector, 1, wordAttributes->numWords);
        queryWords(dev_bloom, bloomOptions_t.size, wordAttributes->currentWords,
                   wordAttributes->positions, wordAttributes->numWords,
                   wordAttributes->numBytes, bloomOptions_t.numHashes, bloomOptions_t.device, resultVector);
        for (int x = 0; x < wordAttributes->numWords; x++) {
            if (resultVector[x] == 1) numCalcTrue += 1;
            else numCalcFalse += 1;
        }
        free(resultVector);
        freeWordAttributes(wordAttributes);
    }

    for (int i = 0; i < bloomOptions_t.falseBatches; i++) {
        WordAttributes* wordAttributes = loadFileByPrefix(i, (char*)"q");
        if (!wordAttributes) continue;
        numFalse += wordAttributes->numWords;
        char* resultVector = (char*)malloc(sizeof(char) * wordAttributes->numWords);
        memset(resultVector, 1, wordAttributes->numWords);
        queryWords(dev_bloom, bloomOptions_t.size, wordAttributes->currentWords,
                   wordAttributes->positions, wordAttributes->numWords,
                   wordAttributes->numBytes, bloomOptions_t.numHashes, bloomOptions_t.device, resultVector);
        for (int x = 0; x < wordAttributes->numWords; x++) {
            if (resultVector[x] == 0) numCalcFalse += 1;
            else numCalcTrue += 1;
        }
        free(resultVector);
        freeWordAttributes(wordAttributes);
    }

    printf("calcTrue: %i KnownTrue: %i \ncalcFalse: %i KnownFalse: %i\n",
           numCalcTrue, numTrue, numCalcFalse, numFalse);

    copyCharsToHost(bloom, dev_bloom, bloomOptions_t.size);
    freeChars(dev_bloom);

    if (bloomOptions_t.fileName != 0) writeBloomFilterToFile(&bloomOptions_t, bloom);
    free(bloom);
    return 0;
}
