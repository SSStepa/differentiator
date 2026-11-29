#include "../include/diff.h"

errorStatus_e FindDerivative(const char *inFileName)
{
    $INFO("starting diff function");
    errorStatus_e statusCode = OK;

    FILE *inFile = stdin;
    if (inFileName) {
        inFile = fopen(inFileName, "r");
        if (!inFile)
            return $ERR(WRIN, "NO FILE MATCHING USER INPUT NAME %s", inFileName);
    }

    binTree_t inTree  = {};
    string_t  instr   = {};

    bool varsExistList[VARS_AMOUNT] = {};

    RUN_COMMAND(ReadDataAndCreateTree(&inTree, &instr, inFile, varsExistList), "PROBLEM WHILE BUILDING TREE");

    binTree_t outTree = {};
    vars_e varToDiff = {};
    RUN_COMMAND(GetVarToDiff(varsExistList, &varToDiff), "PROBLEM WHILE GETTING DIFF VAR");
    
    TexDumpStart();
    TexDumpTree(inTree.data);

    RUN_COMMAND(Diff(inTree.data, &outTree.data, varToDiff), "PROBLEM WHILE TRYING TO DERIVATE");

    TexDumpEnd();
    TreeDump(&outTree);

    bool isChanged = false;
    do {
        isChanged = false;
        ConstFold(outTree.data, &isChanged);
        AlgebraSimpl(&outTree.data, &isChanged);
    } while (isChanged);

    TreeDump(&outTree);

    TreeDtor(&inTree);
    TreeDtor(&outTree);

    $INFO("ending diff function");
    return statusCode;
}

errorStatus_e Diff(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);


    switch (IN_TYPE)
    {
    case CONST_T: return DiffConst(outNodePtr);
    case VAR_T  : return DiffVar  (IN_VAR, outNodePtr, varToDiff);
    case OP_T   : return DiffOp   (inNode,  outNodePtr, varToDiff);
    default:
        return $ERR(WRIN, "UNSUPPORTED NODE TYPE WILE TRYING TO DIFF");
    }
}

errorStatus_e DiffConst(binTreeNode_t **outNodePtr)
{
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_CONST(0);

    return statusCode;
}

errorStatus_e DiffVar(vars_e var, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    if (var == varToDiff) {
        INIT_CONST(1);
    }
    else {
        INIT_CONST(0);
    }
    
    return statusCode;
}

errorStatus_e DiffOp(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    RUN_COMMAND(diffFuncList[IN_OP](inNode, outNodePtr, varToDiff), "PROBLEM WHILE FINDING DIFF");

    return statusCode;
}

errorStatus_e DiffOpSum(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);

    errorStatus_e statusCode = OK;

    INIT_OP(OP_ADD);

    DIFF_L(&OUT_L);
    DIFF_R(&OUT_R);
    
    return OK;
}

// (uv)' = u'v + v'u
errorStatus_e DiffOpMult(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_ADD);
    INIT_SUB_OP(OP_MULT, &OUT_L);
    INIT_SUB_OP(OP_MULT, &OUT_R);
    
    DIFF_L(&OUT_LL);
    COPY_R(&OUT_LR);

    DIFF_R(&OUT_RL);
    COPY_L(&OUT_RR);

    return statusCode;
}

errorStatus_e DiffOpSub(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);

    errorStatus_e statusCode = OK;

    INIT_OP(OP_SUB);

    DIFF_L(&OUT_L);
    DIFF_R(&OUT_R);
    
    return OK;

}

// (u/v)' = (u'v - v'u)/(v^2)
errorStatus_e DiffOpDiv(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        INIT_SUB_OP(OP_SUB, &OUT_L);
            INIT_SUB_OP(OP_MULT, &OUT_LL);
                DIFF_L(&L(OUT_LL));
                COPY_R(&R(OUT_LL));
            INIT_SUB_OP(OP_MULT, &OUT_LR);
                DIFF_R(&L(OUT_LR));
                COPY_L(&R(OUT_LR));
        INIT_SUB_OP(OP_DEG, &OUT_R);
            COPY_R(&OUT_RL);
            INIT_SUB_CONST(2, &OUT_RR);

    return statusCode;
}

// (u^v)' = (u^v)(v'ln(u) + vu'/u) but some special cases: (c^c) = 0 (u^c)' = cu^(c-1)u'  (c^u)' = c^u*lnc*u'
errorStatus_e DiffOpDeg(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    if (T(IN_L) == CONST_T && T(IN_R) == CONST_T) {
        INIT_CONST(0);
    }
    else if (T(IN_R) == CONST_T) {
        RUN_COMMAND(DiffOpDegFuncInC(inNode, outNodePtr, varToDiff), "PROBLEM WHILE DIFF u^c");
    }
    else if (T(IN_L) == CONST_T) {
        RUN_COMMAND(DiffOpDegFuncInC(inNode, outNodePtr, varToDiff), "PROBLEM WHILE DIFF c^u");
   }
    else {
        RUN_COMMAND(DiffOpDegFuncInFunc(inNode, outNodePtr, varToDiff), "PROBLEM WHILE DIFF u^v");
    }

    return statusCode;
}

errorStatus_e DiffOpDegFuncInC(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);
        INIT_SUB_OP(OP_MULT, &OUT_L);
            DIFF_L(&OUT_LL);
            INIT_SUB_CONST(C(IN_R), &OUT_LR);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            COPY_L(&OUT_RL);
            INIT_SUB_CONST(C(IN_R) - 1, &OUT_RR);

    return statusCode;
}

errorStatus_e DiffOpDegCInFunc(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);
        INIT_SUB_OP(OP_DEG, &OUT_L);
            INIT_SUB_CONST(C(IN_L), &OUT_LL);
            COPY_R(&OUT_LR);
        INIT_SUB_OP(OP_MULT, &OUT_R);
            DIFF_R(&OUT_RL);
            INIT_SUB_OP(OP_LOG, &OUT_RR);
                INIT_SUB_CONST(M_E, &L(OUT_RR));
                INIT_SUB_CONST(C(IN_L), &R(OUT_RR));
 
    return statusCode;
}

errorStatus_e DiffOpDegFuncInFunc(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);
        COPY_NODE(&OUT_L);
        INIT_SUB_OP(OP_ADD, &OUT_R);
            INIT_SUB_OP(OP_MULT, &OUT_RL);
                DIFF_R(&L(OUT_RL));
                INIT_SUB_OP(OP_LOG, &R(OUT_RL));
                    INIT_SUB_CONST(M_E, &L(R(OUT_RL)));
                    COPY_L(&R(R(OUT_RL)));
            INIT_SUB_OP(OP_DIV, &OUT_RR);
                INIT_SUB_OP(OP_MULT, &L(OUT_RR));
                    COPY_R(&R(L(OUT_RR)));
                    DIFF_L(&L(L(OUT_RR)));
                COPY_L(&R(OUT_RR)); 

    return statusCode;
}

// (u log v)' = (log_u(v))' = (lnv/lnu)' = ((v'/v)lnu - (u'/u)lnv)/lnu^2
// special cases: (log_c(c))' = 0  (log_c(u))' = u'/(u lnc)
errorStatus_e DiffOpLog(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    if (T(IN_L) == CONST_T && T(IN_R) == CONST_T) {
        INIT_CONST(0);
    }
    else if (T(IN_L) == CONST_T) {
        RUN_COMMAND(DiffOpLogBaseC(inNode, outNodePtr, varToDiff), "PROBLEM WHILE DIFF log_c(u)");
    }
    else {
        RUN_COMMAND(DiffOpLogBaseFunc(inNode, outNodePtr, varToDiff), "PROBLEM WHILE DIFF log_v(u)");
    }
    return statusCode;
}

errorStatus_e DiffOpLogBaseC(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_MULT, &OUT_R);
            COPY_R(&OUT_RL);
            INIT_SUB_OP(OP_LOG, &OUT_RR);
                INIT_SUB_CONST(M_E, &L(OUT_RR));
                INIT_SUB_CONST(C(IN_L), &R(OUT_RR));

    return statusCode;
}

errorStatus_e DiffOpLogBaseFunc(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        INIT_SUB_OP(OP_SUB, &OUT_L);
            INIT_SUB_OP(OP_MULT, &OUT_LL);
                INIT_SUB_OP(OP_DIV, &L(OUT_LL));
                    DIFF_R(&L(L(OUT_LL)));
                    COPY_R(&R(L(OUT_LL)));
                INIT_SUB_OP(OP_LOG, &R(OUT_LL));
                    INIT_SUB_CONST(M_E, &L(R(OUT_LL)));
                    COPY_L(&R(R(OUT_LL)));
            INIT_SUB_OP(OP_MULT, &OUT_LR);
                INIT_SUB_OP(OP_DIV, &L(OUT_LR));
                    DIFF_L(&L(L(OUT_LR)));
                    COPY_L(&R(L(OUT_LR)));
                INIT_SUB_OP(OP_LOG, &R(OUT_LR));
                    INIT_SUB_CONST(M_E, &L(R(OUT_LR)));
                    COPY_R(&R(R(OUT_LR)));
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_LOG, &OUT_RL);
                INIT_SUB_CONST(M_E, &L(OUT_RL));
                COPY_L(&R(OUT_RL));
            INIT_SUB_CONST(2, &OUT_RR);

    return statusCode;
}
// (sin(u))' = cos(u)*u'
errorStatus_e DiffOpSin(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);

    INIT_SUB_OP(OP_COS, &OUT_L);
    COPY_R(&OUT_LR);

    DIFF_R(&OUT_R);

    return statusCode;
}

// (cos(u))' = -sin(u)*u'
errorStatus_e DiffOpCos(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);
        INIT_SUB_OP(OP_MULT, &OUT_L);
            INIT_SUB_CONST(-1, &OUT_LL);
            INIT_SUB_OP(OP_SIN, &OUT_LR);
                COPY_R(&R(OUT_LR));
        DIFF_R(&OUT_R);

    return statusCode;
}

// (tan(u))' = (u')/cos(u)^2
errorStatus_e DiffOpTan(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_COS, &OUT_RL);
                COPY_R(&R(OUT_RL));
            INIT_SUB_CONST(2, &OUT_RR);


    return statusCode;
}

// (cot(u))' = -1*(u')/sin(u)^2
errorStatus_e DiffOpCot(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        INIT_SUB_OP(OP_MULT, &OUT_L);
            INIT_SUB_CONST(-1, &OUT_LL);
            DIFF_R(&OUT_LR);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_SIN, &OUT_RL);
                COPY_R(&R(OUT_RL));
            INIT_SUB_CONST(2, &OUT_RR);


    return statusCode;
}

// (arcsin(u))' = u'/(sqrt(1 - u^2))
errorStatus_e DiffOpAsin(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_SUB, &OUT_RL);
                INIT_SUB_CONST(1, &L(OUT_RL));
                INIT_SUB_OP(OP_DEG, &R(OUT_RL));
                    COPY_R(&L(R(OUT_RL)));
                    INIT_SUB_CONST(2, &R(R(OUT_RL)));
            INIT_SUB_CONST(0.5, &OUT_RR);

    return statusCode;
}

// (arccos(u))' = -u'/(sqrt(1 - u^2))
errorStatus_e DiffOpAcos(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        INIT_SUB_OP(OP_MULT, &OUT_L);
            INIT_SUB_CONST(-1, &OUT_LL);
            DIFF_R(&OUT_LR);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_SUB, &OUT_RL);
                INIT_SUB_CONST(1, &L(OUT_RL));
                INIT_SUB_OP(OP_DEG, &R(OUT_RL));
                    COPY_R(&L(R(OUT_RL)));
                    INIT_SUB_CONST(2, &R(R(OUT_RL)));
            INIT_SUB_CONST(0.5, &OUT_RR);

    return statusCode;
}

// (arctan(u))' = u'/(1 + u^2))
errorStatus_e DiffOpAtan(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_ADD, &OUT_R);
            INIT_SUB_CONST(1, &OUT_RL);
            INIT_SUB_OP(OP_DEG, &OUT_RR);
                COPY_R(&L(OUT_RR));
                INIT_SUB_CONST(2, &R(OUT_RR));

    return statusCode;
}

// (arccot(u))' = -u'/(1 + u^2))
errorStatus_e DiffOpAcot(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        INIT_SUB_OP(OP_MULT, &OUT_L);
            INIT_SUB_CONST(-1, &OUT_LL);
            DIFF_R(&OUT_LR);
        INIT_SUB_OP(OP_ADD, &OUT_R);
            INIT_SUB_CONST(1, &OUT_RL);
            INIT_SUB_OP(OP_DEG, &OUT_RR);
                COPY_R(&L(OUT_RR));
                INIT_SUB_CONST(2, &R(OUT_RR));

    return statusCode;
}

// (sh(u))' = u'*ch(u)
errorStatus_e DiffOpSh(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_CH, &OUT_R);
            COPY_R(&OUT_RR);

    return statusCode;
}

// (ch(u))' = u'*sh(u)
errorStatus_e DiffOpCh(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_MULT);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_SH, &OUT_R);
            COPY_R(&OUT_RR);

    return statusCode;
}

// (th(u))' = (u')/ch(u)^2
errorStatus_e DiffOpTh(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_CH, &OUT_RL);
                COPY_R(&R(OUT_RL));
            INIT_SUB_CONST(2, &OUT_RR);


    return statusCode;
}

// (cth(u))' = -1*(u')/sh(u)^2
errorStatus_e DiffOpCth(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        INIT_SUB_OP(OP_MULT, &OUT_L);
            INIT_SUB_CONST(-1, &OUT_LL);
            DIFF_R(&OUT_LR);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_SH, &OUT_RL);
                COPY_R(&R(OUT_RL));
            INIT_SUB_CONST(2, &OUT_RR);


    return statusCode;
}

// (arcsh(u))' = u'/(sqrt(1 + u^2))
errorStatus_e DiffOpAsh(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_ADD, &OUT_RL);
                INIT_SUB_CONST(1, &L(OUT_RL));
                INIT_SUB_OP(OP_DEG, &R(OUT_RL));
                    COPY_R(&L(R(OUT_RL)));
                    INIT_SUB_CONST(2, &R(R(OUT_RL)));
            INIT_SUB_CONST(0.5, &OUT_RR);

    return statusCode;
}

// (arcch(u))' = u'/(sqrt(-1 + u^2))
errorStatus_e DiffOpAch(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_DEG, &OUT_R);
            INIT_SUB_OP(OP_ADD, &OUT_RL);
                INIT_SUB_CONST(-1, &L(OUT_RL));
                INIT_SUB_OP(OP_DEG, &R(OUT_RL));
                    COPY_R(&L(R(OUT_RL)));
                    INIT_SUB_CONST(2, &R(R(OUT_RL)));
            INIT_SUB_CONST(0.5, &OUT_RR);

    return statusCode;
}

// (arcth(u))' = (arccthu))' = u'/(1 - u^2)) 
errorStatus_e DiffOpAthOrActh(binTreeNode_t *inNode, binTreeNode_t **outNodePtr, vars_e varToDiff)
{
    assert(inNode);
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    INIT_OP(OP_DIV);
        DIFF_R(&OUT_L);
        INIT_SUB_OP(OP_SUB, &OUT_R);
            INIT_SUB_CONST(1, &OUT_RL);
            INIT_SUB_OP(OP_DEG, &OUT_RR);
                COPY_R(&L(OUT_RR));
                INIT_SUB_CONST(2, &R(OUT_RR));

    return statusCode;
}

errorStatus_e CopyTreeNode(binTreeNode_t *inNode, binTreeNode_t **outNodePtr)
{
    assert(outNodePtr);
    errorStatus_e statusCode = OK;

    if (!inNode) return OK;

    RUN_COMMAND(TreeNodeCreate(inNode -> val, outNodePtr), "PROBLEM WHILE CREATING NODE COPY");
    RUN_COMMAND(CopyTreeNode(IN_L, &OUT_L), "PROBLEM WHILE COPYING LEFT SON");
    RUN_COMMAND(CopyTreeNode(IN_R, &OUT_R), "PROBLEM WHILE COPYING RIGHT SON");

    return OK;
}

errorStatus_e GetVarToDiff(bool *varsExistList, vars_e *resVar)
{
    assert(varsExistList);
    assert(resVar);

    char var = 0;

    printf("По какой переменной хочешь дифференцировать: ");
    scanf("%c", &var);
    ClearBuffer();

    int ind = 0;
    for (; ind < VARS_AMOUNT; ind++) {
        if (VARS[ind].name == var) {
            *resVar = VARS[ind].varCode;
            break;
        }
    } 

    if (ind == VARS_AMOUNT) {
        printf(RED "NO SUCH VAR" COLOR_RESET);
        return $ERR(WRIN, "USER INPUT VAR <%c> IS NOT IN VAR LIST", var);
    }

    if (!varsExistList[ind])
        printf(YEL "Предупреждаю: переменной которую вы ввели нету в выражении\n" COLOR_RESET);
    
    return OK;
}

errorStatus_e ConstFold(binTreeNode_t *inNode, bool *isChanged)
{
    assert(isChanged);

    if (!inNode) return OK;
    if (IN_TYPE == CONST_T || IN_TYPE == VAR_T) return OK;

    if (ConstFold(IN_L, isChanged) != OK) return WRIN;
    if (ConstFold(IN_R, isChanged) != OK) return WRIN;

    if (IN_L && T(IN_L) == CONST_T && T(IN_R) == CONST_T) {
        *isChanged = true;
        switch (IN_OP)
        {
        case OP_ADD:
            IN_CONST = C(IN_L) + C(IN_R);
            break;
        case OP_SUB:
            IN_CONST = C(IN_L) - C(IN_R);
            break;
        case OP_MULT:
            IN_CONST = C(IN_L) * C(IN_R);
            break;
        case OP_DIV:
            if (IsZero(C(IN_R))) return $ERR(WRIN, "DIVISION BY ZERO");
            IN_CONST = C(IN_L) / C(IN_R);
            break;
        case OP_LOG:
            if (C(IN_R) <= 0 || C(IN_L) <= 0 || IsZero(C(IN_L) - 1)) return $ERR(WRIN, "WRONG LOG ARGUMENTS");
            IN_CONST = log(C(IN_R)) / log(C(IN_L));
            break;
        case OP_DEG:
            IN_CONST = pow(C(IN_L), C(IN_R));
            if (isnan(IN_CONST) || isinf(IN_CONST)) return $ERR(WRIN, "WRONG POW ARGUMENTS");
            break;
        default:
            return $ERR(WRIN, "UNSUPPORTED OPERATION");
        }
        TreeNodeDelete(&IN_L);
        TreeNodeDelete(&IN_R);
        IN_TYPE = CONST_T;
    }

    return OK;
}

errorStatus_e AlgebraSimpl(binTreeNode_t **node, bool *isChanged)
{
    assert(node);
    assert(isChanged);

    binTreeNode_t *inNode = *node;
    errorStatus_e statusCode = OK;
    binTreeNodeVal_t val = {};

    if (!inNode) return OK;
    if (IN_TYPE == CONST_T || IN_TYPE == VAR_T) return OK;

    RUN_COMMAND(AlgebraSimpl(&IN_L, isChanged), "PROBLEM WHILE CHECKING LEFT SUBTREE"); 
    RUN_COMMAND(AlgebraSimpl(&IN_R, isChanged), "PROBLEM WHILE CHECKING RIGHT SUBTREE");

    if (!IN_R || !IN_L) return OK;

    switch (IN_OP)
    {
        case OP_ADD:
            if      (T(IN_L) == CONST_T && IsZero(C(IN_L))) {RelocateNode(node, IN_L, IN_R); *isChanged = true;}
            else if (T(IN_R) == CONST_T && IsZero(C(IN_R))) {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        case OP_SUB:
            if      (T(IN_R) == CONST_T && IsZero(C(IN_R)))                          {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            else if (T(IN_L) == VAR_T && T(IN_R) == VAR_T && VAR(IN_L) == VAR(IN_R)) {REPLACE_WITH(0); *isChanged = true;}
            return OK;
        case  OP_MULT:
            if      (T(IN_L) == CONST_T && IsZero(C(IN_L)))     {REPLACE_WITH(0); *isChanged = true;}
            else if (T(IN_R) == CONST_T && IsZero(C(IN_R)))     {REPLACE_WITH(0); *isChanged = true;}
            else if (T(IN_L) == CONST_T && IsZero(C(IN_L) - 1)) {RelocateNode(node, IN_L, IN_R); *isChanged = true;}
            else if (T(IN_R) == CONST_T && IsZero(C(IN_R) - 1)) {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        case OP_DIV:
            if      (T(IN_L) == CONST_T && IsZero(C(IN_L)))                          {REPLACE_WITH(0); *isChanged = true;}
            else if (T(IN_R) == CONST_T && IsZero(C(IN_R) - 1))                      {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            else if (T(IN_L) == VAR_T && T(IN_R) == VAR_T && VAR(IN_L) == VAR(IN_R)) {REPLACE_WITH(1); *isChanged = true;}
            return OK;
        case OP_DEG:
            if      (T(IN_L) == CONST_T && IsZero(C(IN_L) - 1)) {REPLACE_WITH(1); *isChanged = true;}
            else if (T(IN_R) == CONST_T && IsZero(C(IN_R)))     {REPLACE_WITH(1); *isChanged = true;}
            else if (T(IN_L) == CONST_T && IsZero(C(IN_L)))     {REPLACE_WITH(0); *isChanged = true;}
            else if (T(IN_R) == CONST_T && IsZero(C(IN_R) - 1)) {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        case OP_LOG:
            if (T(IN_R) == CONST_T && IsZero(C(IN_R) - 1)) {REPLACE_WITH(0); *isChanged = true;}
            return OK;
        default:
            return OK;
    }
}

errorStatus_e RelocateNode(binTreeNode_t **node, binTreeNode_t *delNode, binTreeNode_t *reconNode)
{
    assert(node);
    assert(delNode);
    assert(reconNode);

    TreeNodeDelete(&delNode);
    free(*node);
    *node = reconNode;

    return OK;
}

errorStatus_e TexDumpStart()
{
    FILE *latexFile = fopen(LATEX_TEXT_FILE, "w");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");
    
    fprintf(latexFile, "\\documentclass[a4paper, 12pt]{article}\n");
    fprintf(latexFile, "\\usepackage[utf8]{inputenc}\n");
    fprintf(latexFile, "\\usepackage[T2A]{fontenc}\n");
    fprintf(latexFile, "\\usepackage[russian]{babel}\n");
    fprintf(latexFile, "\\usepackage{amsmath, amssymb, amsfonts}\n");
    fprintf(latexFile, "\\usepackage[left=2cm, right=2cm, top=2cm, bottom=2cm]{geometry}\n");
    fprintf(latexFile, "\\begin{document}\n");

    fclose(latexFile);

    return OK;
}

errorStatus_e TexDumpEnd()
{
    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    fprintf(latexFile, "\\end{document}\n");
    fclose(latexFile);

    return OK;
}

errorStatus_e TexDumpTree(binTreeNode_t *inNode)
{
    assert(inNode);
    errorStatus_e statusCode = OK;

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");
    
    TEX("$$");
    TexDumpNode(inNode, latexFile);
    TEX("$$\n");
    
    fclose(latexFile);

    return statusCode;
}

errorStatus_e TexDumpNode(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);

    switch (IN_TYPE)
    {
    case CONST_T:
        TEX("%lg", IN_CONST);
        return OK;
    case VAR_T:
        TEX("%c", VARS[IN_VAR].name);
        return OK;
    case OP_T:
        TexFuncList[IN_OP](inNode, latexFile);
        return OK;
    default:
        return $ERR(WRIN, "UNSUPPORTED NODE TYPE");
    }

}

errorStatus_e TexOpSum(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    TexDumpNode(IN_L, latexFile);
    TEX(" + ");
    TexDumpNode(IN_R, latexFile);

    return OK;
}

errorStatus_e TexOpMult(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    TexDumpNode(IN_L, latexFile);
    TEX("\\cdot");
    TexDumpNode(IN_R, latexFile);

    return OK;
}

errorStatus_e TexOpSub(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    TexDumpNode(IN_L, latexFile);
    TEX("-");
    TexDumpNode(IN_R, latexFile);

    return OK;
}

errorStatus_e TexOpDiv(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    TEX("\\frac{");
    TexDumpNode(IN_L, latexFile);
    TEX(", ");
    TexDumpNode(IN_R, latexFile);
    TEX("}");

    return OK;
}

errorStatus_e TexOpDeg(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    TEX("{");
    TexDumpNode(IN_L, latexFile);
    TEX("}^{");
    TexDumpNode(IN_R, latexFile);
    TEX("}");

    return OK;
}

errorStatus_e TexOpLog(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    TEX("log_{");
    TexDumpNode(IN_L, latexFile);
    TEX("}({");
    TexDumpNode(IN_R, latexFile);
    TEX("})");

    return OK;
}

GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Sin,  "sin");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Cos,  "cos");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Tan,  "tan");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Cot,  "cot");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Asin, "arcsin");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Acos, "arccos");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Atan, "arctan");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Acot, "operatorname{arccot}");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Sh,   "sinh");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Ch,   "cosh");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Th,   "tanh");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Cth,  "coth");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Ash,  "operatorname{arcsinh}");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Ach,  "operatorname{arccosh}");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Ath,  "operatorname{arctanh}");
GENERATE_CODE_TEX_ONE_ARG_FUNCTION(Acth, "operatorname{arccoth}");

errorStatus_e TexDiffOpSum(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpSum(inNode, latexFile);
    TEX(")' = (");
    TexDumpNode(IN_L, latexFile);
    TEX(")' + (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'$$\n");

    fclose(latexFile);
    return OK;
}

errorStatus_e TexDiffOpSub(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpSub(inNode, latexFile);
    TEX(")' = (");
    TexDumpNode(IN_L, latexFile);
    TEX(")' - (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'$$\n");

    fclose(latexFile);
    return OK;
}

errorStatus_e TexDiffOpMult(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpMult(inNode, latexFile);
    TEX(")' = (");
    TexDumpNode(IN_L, latexFile);
    TEX(")' \\cdot ");
    TexDumpNode(IN_R, latexFile);
    TEX(" + ");
    TexDumpNode(IN_L, latexFile);
    TEX(" \\cdot (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'$$\n");

    fclose(latexFile);
    return OK;
}

errorStatus_e TexDiffOpDiv(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpDiv(inNode, latexFile);
    TEX(")' = \\frac{(");
    TexDumpNode(IN_L, latexFile);
    TEX(")' \\cdot ");
    TexDumpNode(IN_R, latexFile);
    TEX(" - ");
    TexDumpNode(IN_L, latexFile);
    TEX(" \\cdot (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'}{(");
    TexDumpNode(IN_R, latexFile);
    TEX(")^2}$$\n");

    fclose(latexFile);
    return OK;
}

// (u^c)' = c * u^(c - 1) * u'
errorStatus_e TexDiffOpDegFuncInC(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpDeg(inNode, latexFile);
    TEX(")' = ");
    TexDumpNode(IN_R, latexFile);
    TEX(" \\cdot (");
    TexDumpNode(IN_L, latexFile);
    TEX(")^{");
    TexDumpNode(IN_R, latexFile);
    TEX(" - 1} \\cdot (");
    TexDumpNode(IN_L, latexFile);
    TEX(")'$$\n");

    fclose(latexFile);
    return OK;
}

// (a^v)' = a^v * ln(a) * v'
errorStatus_e TexDiffOpDegCInFunc(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpDeg(inNode, latexFile);
    TEX(")' = ");
    TexOpDeg(inNode, latexFile);
    TEX(" \\cdot \\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(") \\cdot (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'$$\n");

    fclose(latexFile);
    return OK;
}

// (u^v)' = u^v * (v' * ln(u) + (v * u') / u)
errorStatus_e TexDiffOpDegFuncInFunc(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpDeg(inNode, latexFile);
    TEX(")' = ");
    TexOpDeg(inNode, latexFile);
    TEX(" \\cdot \\left((");
    TexDumpNode(IN_R, latexFile);
    TEX(")' \\cdot \\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(") + \\frac{");
    TexDumpNode(IN_R, latexFile);
    TEX(" \\cdot (");
    TexDumpNode(IN_L, latexFile);
    TEX(")'}{");
    TexDumpNode(IN_L, latexFile);
    TEX("}\\right)$$\n");

    fclose(latexFile);
    return OK;
}

// (log_a(v))' = v' / (v * ln(a))
errorStatus_e TexDiffOpLogBaseC(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpLog(inNode, latexFile);
    TEX(")' = \\frac{(");
    TexDumpNode(IN_R, latexFile);
    TEX(")'}{");
    TexDumpNode(IN_R, latexFile);
    TEX(" \\cdot \\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(")}$$\n");

    fclose(latexFile);
    return OK;
}

// (log_u(v))' = (ln(v) / ln(u))'
errorStatus_e TexDiffOpLogBaseFunc(binTreeNode_t *inNode)
{
    assert(inNode);

    FILE *latexFile = fopen(LATEX_TEXT_FILE, "a");
    if (!latexFile)
        return $ERR(FILEERR, "PROBLEM WHILE OPENING TEX FILE");

    TEX("$$(");
    TexOpLog(inNode, latexFile);
    TEX(")' = \\left(\\frac{\\ln(");
    TexDumpNode(IN_R, latexFile);
    TEX(")}{\\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(")}\\right)'$$\n");

    fclose(latexFile);
    return OK;
}

GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Sin);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Cos);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Tan);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Cot);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Asin);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Acos);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Atan);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Acot);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Sh);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Ch);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Th);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Cth);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Ash);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Ach);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Ath);
GENERATE_CODE_TEX_DIFF_ONE_ARG_FUNCTION(Acth);
