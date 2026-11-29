#ifndef DIFF_H
#define DIFF_H

#include "basic.h"
#include "binTree.h"

// -------------------  DSL --------------------------------------

#define IN_TYPE   ((inNode -> val).nodeType         )
#define IN_CONST  ((inNode -> val).nodeVal.constVal )
#define IN_VAR    ((inNode -> val).nodeVal.varVal   )
#define IN_OP     ((inNode -> val).nodeVal.opVal    )
#define IN_L      (inNode -> left )
#define IN_R      (inNode -> right)

#define OUT_TYPE  (((*outNodePtr) -> val).nodeType         )
#define OUT_CONST (((*outNodePtr) -> val).nodeVal.constVal )
#define OUT_VAR   (((*outNodePtr) -> val).nodeVal.varVal   )
#define OUT_OP    (((*outNodePtr) -> val).nodeVal.opVal    )
#define OUT_L     ((*outNodePtr) -> left )
#define OUT_R     ((*outNodePtr) -> right)
#define OUT_LL    (((*outNodePtr) -> left ) -> left )
#define OUT_LR    (((*outNodePtr) -> left ) -> right)
#define OUT_RL    (((*outNodePtr) -> right) -> left )
#define OUT_RR    (((*outNodePtr) -> right) -> right)

#define L(ptr)   ((ptr) -> left)
#define R(ptr)   ((ptr) -> right)
#define T(ptr)   (((ptr) -> val).nodeType)
#define C(ptr)   (((ptr) -> val).nodeVal.constVal)
#define VAR(ptr) (((ptr) -> val).nodeVal.varVal)
#define OP(ptr)  (((ptr) -> val).nodeVal.opVal)

#define INIT_CONST(cVal)  binTreeNodeVal_t val = {};     \
                    val.nodeType         = CONST_T;      \
                    val.nodeVal.constVal = cVal;         \
                    RUN_COMMAND(TreeNodeCreate(val, outNodePtr), "PROBLEM WHILE CREATING CONST NODE");

#define INIT_SUB_CONST(cVal, conPtr)                     \
                    val.nodeType         = CONST_T;      \
                    val.nodeVal.constVal = cVal;         \
                    RUN_COMMAND(TreeNodeCreate(val, conPtr), "PROBLEM WHILE CREATING CONST NODE");

#define INIT_VAR(vVal)  binTreeNodeVal_t val = {};     \
                    val.nodeType         = VAR_T;      \
                    val.nodeVal.varVal   = vVal;       \
                    RUN_COMMAND(TreeNodeCreate(val, outNodePtr), "PROBLEM WHILE CREATING VAR NODE");

#define INIT_OP(oVal)  binTreeNodeVal_t val = {};     \
                    val.nodeType         = OP_T;      \
                    val.nodeVal.opVal    = oVal;      \
                    RUN_COMMAND(TreeNodeCreate(val, outNodePtr), "PROBLEM WHILE CREATING OP NODE");

#define INIT_SUB_OP(oVal, conPtr)                                 \
                    val.nodeType         = OP_T;                  \
                    val.nodeVal.opVal    = oVal;                  \
                    RUN_COMMAND(TreeNodeCreate(val, conPtr), "PROBLEM WHILE CREATING OP NODE");


#define DIFF_L(conPtr)    RUN_COMMAND(Diff(IN_L, conPtr, varToDiff), "PROBLEM WHILE DIFF FIND");
#define DIFF_R(conPtr)    RUN_COMMAND(Diff(IN_R, conPtr, varToDiff), "PROBLEM WHILE DIFF FIND");

#define COPY_NODE(conPtr)    RUN_COMMAND(CopyTreeNode(inNode, conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");
#define COPY_L(conPtr)       RUN_COMMAND(CopyTreeNode(IN_L, conPtr  ), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");
#define COPY_R(conPtr)       RUN_COMMAND(CopyTreeNode(IN_R, conPtr  ), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");


#define REPLACE_WITH(val)                  \
                TreeNodeDelete(node);      \
                INIT_SUB_CONST(val, node);

// -------------------  !DSL --------------------------------------

errorStatus_e FindDerivative(const char *inFileName);
errorStatus_e Diff(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);

errorStatus_e CopyTreeNode(binTreeNode_t *inNode, binTreeNode_t **outNodePtr);
errorStatus_e GetVarToDiff(bool *varsExistList, vars_e *resVar);

errorStatus_e DiffConst(binTreeNode_t **outNodePtr);
errorStatus_e DiffVar(vars_e var, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOp(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);

errorStatus_e DiffOpSum           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpMult          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpSub           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpDiv           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpDeg           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpDegFuncInC    (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpDegCInFunc    (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpDegFuncInFunc (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpLog           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpLogBaseC      (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpLogBaseFunc   (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpSin           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpCos           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpTan           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpCot           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAsin          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAcos          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAtan          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAcot          (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpSh            (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpCh            (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpTh            (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpCth           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAsh           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAch           (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);
errorStatus_e DiffOpAthOrActh     (binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff);

errorStatus_e ConstFold(binTreeNode_t *inNode, bool *isChanged);
errorStatus_e AlgebraSimpl(binTreeNode_t **node, bool *isChanged);
errorStatus_e RelocateNode(binTreeNode_t **node, binTreeNode_t *delNode, binTreeNode_t *reconNode);

errorStatus_e (*const diffFuncList[])(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff) = {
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

errorStatus_e TexDumpStart();
errorStatus_e TexDumpEnd();
errorStatus_e TexDumpTree(binTreeNode_t *inNode);
errorStatus_e TexDumpNode(binTreeNode_t *inNode, FILE *latexFile);

errorStatus_e TexOpSum       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpMult      (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpSub       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpDiv       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpDeg       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpLog       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpSin       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpCos       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpTan       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpCot       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAsin      (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAcos      (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAtan      (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAcot      (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpSh        (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpCh        (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpTh        (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpCth       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAsh       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAch       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpAth       (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexOpActh      (binTreeNode_t *inNode, FILE *latexFile);

errorStatus_e TexDiffOpSum           (binTreeNode_t *inNode);
errorStatus_e TexDiffOpMult          (binTreeNode_t *inNode);
errorStatus_e TexDiffOpSub           (binTreeNode_t *inNode);
errorStatus_e TexDiffOpDiv           (binTreeNode_t *inNode);
errorStatus_e TexDiffOpDegFuncInC    (binTreeNode_t *inNode);
errorStatus_e TexDiffOpDegCInFunc    (binTreeNode_t *inNode);
errorStatus_e TexDiffOpDegFuncInFunc (binTreeNode_t *inNode);
errorStatus_e TexDiffOpLogBaseC      (binTreeNode_t *inNode);
errorStatus_e TexDiffOpLogBaseFunc   (binTreeNode_t *inNode);
errorStatus_e TexDiffOpSin           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpCos           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpTan           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpCot           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAsin          (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAcos          (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAtan          (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAcot          (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpSh            (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpCh            (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpTh            (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpCth           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAsh           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAch           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpAth           (binTreeNode_t *inNode, binTreeNode_t *outNode);
errorStatus_e TexDiffOpActh          (binTreeNode_t *inNode, binTreeNode_t *outNode);


#define TEX(...) fprintf(latexFile, __VA_ARGS__); 

#define GENERATE_CODE_TEX_ONE_ARG_FUNCTION(func, name)                \
errorStatus_e TexOp ## func(binTreeNode_t *inNode, FILE *latexFile)   \
{                                                                     \
    assert(inNode);                                                   \
    assert(latexFile);                                                \
                                                                      \
    TEX("\\" name "({");                                              \
    TexDumpNode(IN_R, latexFile);                                     \
    TEX("})");                                                        \
                                                                      \
    return OK;                                                        \
}

#define GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(func)                           \
errorStatus_e TexDiffOp ## func(binTreeNode_t *inNode, binTreeNode_t *outNode)  \
{                                                                               \
    assert(inNode);                                                             \
    assert(outNode);                                                            \
                                                                                \
    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");                              \
    if (!latexFile)                                                             \
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");                 \
                                                                                \
    TEX("$$(");                                                                 \
    TexDumpNode(inNode, latexFile);                                             \
    TEX(")' = ");                                                               \
    TexDumpNode(outNode -> left, latexFile);                                    \
                                                                                \
    TEX("\\cdot ({");                                                           \
    TexDumpNode(IN_R, latexFile);                                               \
    TEX("})'");                                                                 \
                                                                                \
    TEX("$$\n");                                                                \
                                                                                \
    fclose(latexFile);                                                          \
    return OK;                                                                  \
}
 
errorStatus_e (*const TexFuncList[])(binTreeNode_t *inNode, FILE *latexFile) = {
    TexOpSum,
    TexOpMult,
    TexOpSub,
    TexOpDiv,
    TexOpDeg,
    TexOpLog,
    TexOpSin,
    TexOpCos,
    TexOpTan,
    TexOpCot,
    TexOpAsin,
    TexOpAcos,
    TexOpAtan,
    TexOpAcot,
    TexOpSh,
    TexOpCh,
    TexOpTh,
    TexOpCth,
    TexOpAsh,
    TexOpAch,
    TexOpAth,
    TexOpActh,
};

#endif
