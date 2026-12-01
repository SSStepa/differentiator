#ifndef MODES_H
#define MODES_H

#include "basic.h"
#include "binTree.h"
#include "diff.h"
#include "calc.h"

enum gameMode_e {
    CALCULATE       = 1,
    FIND_DERIVATIVE = 2,
    SERIES          = 3,
};

errorStatus_e GetDataAndChooseGameMode(const char *inFileName);
errorStatus_e ModeDiff(binTree_t *inTree, bool *varsExistList, FILE *latexFile);

errorStatus_e GetGameMode(int *inChar);

#endif