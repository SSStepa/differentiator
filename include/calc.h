#ifndef CALC_H
#define CALC_H

#include "basic.h"
#include "binTree.h"
#include "dumpTex.h"

errorStatus_e Calc(binTree_t *tree, bool *varsExistList, FILE *latexFile);
errorStatus_e DoCalcOperations(binTreeNode_t *node, double *outVal, double* varList);
errorStatus_e AddVarValue(double *varsList, bool *varsExistList);

#endif