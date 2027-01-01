#include "../ParseArgs.h"

void setDefault(BloomOptions_t* opt) {
    opt->size = 1000000;
    opt->numHashes = 6;
    opt->batchSize = 10000;
    opt->numBatches = 1;
    opt->trueBatches = 1;
    opt->falseBatches = 1;
    opt->numTrueBatchInsertions = 1;
    opt->device = 0;
    opt->prob = 0.5f;
    opt->fileName = 0;
    opt->pbfOutput = 0;
}

int wasArgSpecified(const char* arg, char** argv, int argc) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], arg) == 0) return 1;
    }
    return 0;
}

void getConfiguration(BloomOptions_t* opt, char** argv, int argc) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--size") == 0 && i + 1 < argc) opt->size = atoi(argv[++i]);
        else if (strcmp(argv[i], "--hashes") == 0 && i + 1 < argc) opt->numHashes = atoi(argv[++i]);
        else if (strcmp(argv[i], "--batchSize") == 0 && i + 1 < argc) opt->batchSize = atoi(argv[++i]);
        else if (strcmp(argv[i], "--numBatches") == 0 && i + 1 < argc) opt->numBatches = atoi(argv[++i]);
        else if (strcmp(argv[i], "--trueBatches") == 0 && i + 1 < argc) opt->trueBatches = atoi(argv[++i]);
        else if (strcmp(argv[i], "--falseBatches") == 0 && i + 1 < argc) opt->falseBatches = atoi(argv[++i]);
        else if (strcmp(argv[i], "--device") == 0 && i + 1 < argc) opt->device = atoi(argv[++i]);
        else if (strcmp(argv[i], "--prob") == 0 && i + 1 < argc) opt->prob = (float)atof(argv[++i]);
        else if (strcmp(argv[i], "--file") == 0 && i + 1 < argc) opt->fileName = argv[++i];
        else if (strcmp(argv[i], "--pbfOutput") == 0 && i + 1 < argc) opt->pbfOutput = argv[++i];
    }
}

void showDetails(BloomOptions_t* opt) {
    printf("Size: %d, Hashes: %d, BatchSize: %d, NumBatches: %d\n",
           opt->size, opt->numHashes, opt->batchSize, opt->numBatches);
}

void printHelp() {
    printf("Options: --size <n> --hashes <n> --batchSize <n> --numBatches <n> --trueBatches <n> --falseBatches <n> --generate --silent --file <path>\n");
}

void writeBloomFilterToFile(BloomOptions_t* opt, char* bloom) {
    if (!opt->fileName) return;
    FILE* f = fopen(opt->fileName, "w");
    if (!f) return;
    for (int i = 0; i < opt->size; i++) {
        fprintf(f, "%d", bloom[i] ? 1 : 0);
    }
    fprintf(f, "\n");
    fclose(f);
}
