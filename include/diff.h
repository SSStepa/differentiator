#ifndef DIFF_H
#define DIFF_H

#include "basic.h"
#include "binTree.h"
#include "dumpTex.h"

errorStatus_e FindDerivative(binTree_t *inTree, binTree_t **outTree, vars_e varToDiff, FILE *latexFile);
errorStatus_e Diff(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e OptimizeTree(binTree_t *tree);

errorStatus_e CopyTreeNode(binTreeNode_t *inNode, binTreeNode_t **outNodePtr);
errorStatus_e GetVarToDiff(bool *varsExistList, vars_e *resVar);

errorStatus_e DiffConst(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, FILE *latexFile);
errorStatus_e DiffVar(vars_e var, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOp(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);

errorStatus_e DiffOpSum           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpMult          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpSub           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpDiv           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpDeg           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpDegFuncInC    (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpDegCInFunc    (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpDegFuncInFunc (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpLog           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpLogBaseC      (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpLogBaseFunc   (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpSin           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpCos           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpTan           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpCot           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAsin          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAcos          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAtan          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAcot          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpSh            (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpCh            (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpTh            (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpCth           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAsh           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAch           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);
errorStatus_e DiffOpAthOrActh     (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile);

errorStatus_e ConstFold(binTreeNode_t *inNode, bool *isChanged);
errorStatus_e AlgebraSimpl(binTreeNode_t **node, bool *isChanged);
errorStatus_e RelocateNode(binTreeNode_t **node, binTreeNode_t *delNode, binTreeNode_t *reconNode);

errorStatus_e (*const diffFuncList[])(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff, FILE *latexFile) = {
    DiffOpSum,
    DiffOpMult,
    DiffOpSub,
    DiffOpDiv,
    DiffOpDeg,
    DiffOpLog,
    DiffOpSin,
    DiffOpCos,
    DiffOpTan,
    DiffOpCot,
    DiffOpAsin,
    DiffOpAcos,
    DiffOpAtan,
    DiffOpAcot,
    DiffOpSh,
    DiffOpCh,
    DiffOpTh,
    DiffOpCth,
    DiffOpAsh,
    DiffOpAch,
    DiffOpAthOrActh,
    DiffOpAthOrActh,
};

#endif
