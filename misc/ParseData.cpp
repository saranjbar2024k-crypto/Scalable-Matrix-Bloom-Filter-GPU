#include "../ParseData.h"

char* toCSV(char** words, int numWords) {
    if (numWords <= 0) return 0;
    int firstWordLength = strlen(words[numWords - 1]);
    char* singleArray = (char*)malloc(sizeof(char) * (firstWordLength + 2));
    memset(singleArray, 0, firstWordLength + 2);
    memcpy(singleArray, words[numWords - 1], firstWordLength);
    singleArray[firstWordLength] = ',';
    numWords -= 2;
    while (numWords >= 0) {
        int wordLength = strlen(words[numWords]);
        singleArray = (char*)realloc(singleArray, strlen(singleArray) + wordLength + 2);
        strcat(singleArray, words[numWords]);
        strcat(singleArray, ",");
        numWords--;
    }
    return singleArray;
}

int* cleanAndGetPositions(Positions* firstPosition, int numWords) {
    int* positions = (int*)malloc(sizeof(int) * numWords);
    Positions* currentPosition = firstPosition;
    for (int currentIdx = 0; currentIdx < numWords; currentIdx++) {
        positions[currentIdx] = currentPosition->currentStartPosition;
        Positions* oldPosition = currentPosition;
        currentPosition = currentPosition->nextPosition;
        free(oldPosition);
    }
    return positions;
}

WordAttributes* parseWordAttributes(char* fileData, int fileSize) {
    char* fileDataDeepCopy = (char*)malloc(sizeof(char) * fileSize);
    memset(fileDataDeepCopy, 0, fileSize);
    memcpy(fileDataDeepCopy, fileData, sizeof(char) * fileSize);

    WordAttributes* wordAttributes = (WordAttributes*)malloc(sizeof(WordAttributes));
    int words = 0;
    char* newWord = strtok(fileData, ",");
    int currentStartPosition = 0;
    int currentEndPosition = newWord ? strlen(newWord) : 0;

    Positions* currentPosition = (Positions*)malloc(sizeof(Positions));
    Positions* firstPosition = currentPosition;
    currentPosition->currentStartPosition = currentStartPosition;
    currentPosition->currentEndPosition = currentEndPosition;
    currentPosition->nextPosition = 0;

    while (newWord != 0) {
        words++;
        newWord = strtok(0, ",");
        if (newWord == 0) break;
        currentStartPosition = currentEndPosition + 1;
        currentEndPosition = currentStartPosition + strlen(newWord);
        Positions* nextPosition = (Positions*)malloc(sizeof(Positions));
        nextPosition->currentStartPosition = currentStartPosition;
        nextPosition->currentEndPosition = currentEndPosition;
        currentPosition->nextPosition = nextPosition;
        currentPosition = nextPosition;
        currentPosition->nextPosition = 0;
    }

    wordAttributes->currentWords = fileDataDeepCopy;
    wordAttributes->numWords = words;
    wordAttributes->positions = cleanAndGetPositions(firstPosition, words);
    wordAttributes->numBytes = fileSize;
    free(fileData);
    return wordAttributes;
}

WordAttributes* loadFileByName(char* newFile) {
    FILE* currentFile = fopen(newFile, "r");
    if (!currentFile) { free(newFile); return 0; }
    fseek(currentFile, 0L, SEEK_END);
    int fileSize = (int)ftell(currentFile);
    fseek(currentFile, 0L, SEEK_SET);
    fileSize += 1;
    char* fileData = (char*)malloc(sizeof(char) * fileSize);
    memset(fileData, 0, fileSize);
    fread(fileData, sizeof(char), fileSize - 1, currentFile);
    free(newFile);
    fclose(currentFile);
    return parseWordAttributes(fileData, fileSize);
}

WordAttributes* loadFile(int index) {
    char* newFile = (char*)malloc(sizeof(char) * FILENAME_MAX);
    sprintf(newFile, "%i", index);
    strcat(newFile, ".txt");
    return loadFileByName(newFile);
}

WordAttributes* loadFileByPrefix(int index, char* prefix) {
    char* newFile = (char*)malloc(sizeof(char) * FILENAME_MAX);
    sprintf(newFile, "%s%i", prefix, index);
    strcat(newFile, ".txt");
    return loadFileByName(newFile);
}

void freeWordAttributes(WordAttributes* wordAttributes) {
    free(wordAttributes->positions);
    free(wordAttributes->currentWords);
    free(wordAttributes);
}

WordAttributes* splitWordAttributes(WordAttributes* original) { return 0; }
