#include "../include/modes.h"

errorStatus_e GetDataAndChooseGameMode(const char *inFileName)
{
    $INFO("starting game");
    errorStatus_e statusCode = OK;

    FILE *inFile = stdin;
    if (inFileName) {
        inFile = fopen(inFileName, "r");
        if (!inFile)
            return $ERR(WRIN, "NO FILE MATCHING USER INPUT NAME %s", inFileName);
    }

    binTree_t tree = {};
    string_t  str  = {};

    bool   varsExistList[VARS_AMOUNT] = {};
    RUN_COMMAND(ReadDataAndCreateTree(&tree, &str, inFile, varsExistList), "PROBLEM WHILE CREATING TREE");

    FILE *latexFile = {};
    TexDumpStart(&latexFile);

    int gameMode = -1;
    RUN_COMMAND(GetGameMode(&gameMode), "PROBLEM WHILE GETTING GAME MODE");

    switch (gameMode)
    {
    case CALCULATE:
        RUN_COMMAND(Calc(&tree, varsExistList, latexFile), "PROBLEM WHILE CALCULATION PROCESS");
        break;
    case FIND_DERIVATIVE:
        RUN_COMMAND(ModeDiff(&tree, varsExistList, latexFile), "PROBLEM WHILE FINDING DIFFS");
        break;
    case SERIES:
        // *modePtr = SERIES;
        return OK;
    default:
        return $ERR(WRIN, "INCORRECT USER INPUT WHILE CHOOSING GAME MODE");
    }

    TexDumpEnd(latexFile);

    $INFO("ending game");
    return OK;
}

errorStatus_e ModeDiff(binTree_t *inTree, bool *varsExistList, FILE *latexFile)
{
    assert(inTree);
    assert(varsExistList);
    assert(latexFile);
    errorStatus_e statusCode = OK;

    int diffAmount = -1;
    printf("Сколько производных брать? ");
    scanf("%d", &diffAmount);
    ClearBuffer();
    if (diffAmount <= 0) {
        printf(RED "НЕ НЕ БРО, ТАКИЕ ПРОИЗВОДНЫЕ МЫ НЕ БЕРЁМ" COLOR_RESET);
        return WRIN;
    }

    vars_e varToDiff = {};
    RUN_COMMAND(GetVarToDiff(varsExistList, &varToDiff), "PROBLEM WHILE GETTING DIFF VAR");

    binTree_t inCTree  = {};
    RUN_COMMAND(CopyTreeNode(inTree -> data, &(inCTree.data)), "PROBLEM WHILE COPYING");

    binTree_t *outPtr  = 0;
    binTree_t *inPtr   = &inCTree;

    for (int i = 0; i < diffAmount; i++) {
        TEX("\\section{Берём %d производную}  \n", i + 1);
        FindDerivative(inPtr, &outPtr, varToDiff, latexFile);
        TreeDtor(inPtr);
        inPtr = outPtr;
    }

    return OK;
}

errorStatus_e GetGameMode(int *inPtr)
{
    assert(inPtr);

    printf("Выбери режим работы:\n");
    printf("[1] - Просто посчитаю твоё выражение\n");
    printf("[2] - Вычислю производную любого порядка\n");
    printf("[3] - Раскину в рядок (Разложение в ряд Маклорена)\n");
    printf("Твой выбор пал на: ");

    if (scanf("%d", inPtr) != 1) return $ERR(WRIN, "INCORRECT USER INPUT");
    ClearBuffer();

    return OK;
}