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

struct seriesData_t {
    int         membersAmount;
    double     *dotToSeries;
    vars_e      varToDiff;

    binTree_t **treesList;
    double     *coeffList;
};

const int MAX_TAILOR_LEN = 15;

errorStatus_e GetDataAndChooseGameMode(const char *inFileName);

errorStatus_e ModeDiff(binTree_t *inTree, bool *varsExistList, FILE *latexFile);

errorStatus_e ModeSeries(binTree_t *inTree, bool *varsExistList, FILE *latexFile);
errorStatus_e CtorSeriesData (seriesData_t *data, binTree_t *inNode, bool *varsExistList);
errorStatus_e SeriesDoMath   (seriesData_t *data, FILE *latexFile);
errorStatus_e SeriesOutResult(seriesData_t *data, FILE *latexFile);
errorStatus_e DtorSeriesData (seriesData_t *data);

errorStatus_e GetGameMode(int *inChar);

errorStatus_e BuildGnuplotOut(seriesData_t *data);
errorStatus_e CalcDotsFile(seriesData_t *data);

#endif
