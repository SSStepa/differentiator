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
        RUN_COMMAND(ModeSeries(&tree, varsExistList, latexFile), "PROBLEM WHILE FINDING DIFFS");
        break;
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

    TexBeginingPage("Взятие производной от функции", latexFile);
    for (int i = 0; i < diffAmount; i++) {
        TEX("\\section{Берём %d производную}  \n", i + 1);
        RUN_COMMAND(FindDerivative(inPtr, &outPtr, varToDiff, latexFile), "PROBLEM WHILE DIFF");
        TreeDtor(inPtr);
        inPtr = outPtr;
    }

    return OK;
}

errorStatus_e ModeSeries(binTree_t *inTree, bool *varsExistList, FILE *latexFile)
{
    assert(inTree);
    assert(varsExistList);
    assert(latexFile);
    errorStatus_e statusCode = OK;

    seriesData_t seriesData = {};
    RUN_COMMAND(CtorSeriesData(&seriesData, inTree, varsExistList), "PROBLEM WHILE USER INPUT");

    TexBeginingPage("Разложение функции в ряд Тейлора", latexFile);
    if (seriesData.membersAmount >= 1) {
       RUN_COMMAND(SeriesDoMath(&seriesData, latexFile), "PROBLEM WHILE COUNTING COEFF");
    }

    RUN_COMMAND(SeriesOutResult(&seriesData, latexFile), "PROBLEM WHILE OUTING TAILOR");

    RUN_COMMAND(DtorSeriesData(&seriesData), "PROBLEM WHILE CLEARING MEMORY");
    return statusCode;
}

errorStatus_e CtorSeriesData(seriesData_t *data, binTree_t *inTree, bool *varsExistList)
{
    assert(data);
    assert(inTree);
    assert(varsExistList);
    errorStatus_e statusCode = OK;

    printf("А до какого порядка мы раскидываем? ");
    scanf("%d", &(data -> membersAmount));
    ClearBuffer();
    if (data -> membersAmount < 0) {
        printf(RED "НУ БРО ТАК В РЯДОК НИКТО НЕ РАССКИДЫВАЕТ\n" COLOR_RESET);
        return $ERR(WRIN, "WRONG INPUT FOR MEMBERS AMOUNT");
    }

    data -> dotToSeries = (double *) calloc(VARS_AMOUNT, sizeof(double));
    if (!(data -> dotToSeries)) return $ERR(NOMEM, "NOT ENOUGH MEMORY");

    printf("А в какой точке?\n");
    RUN_COMMAND(AddVarValue(data -> dotToSeries, varsExistList), "PROBLEM WHILE INITING VARS");

    RUN_COMMAND(GetVarToDiff(varsExistList, &(data -> varToDiff)), "PROBLEM WHILE GETTING DIFF VAR");

    data -> treesList = (binTree_t **) calloc(data -> membersAmount + 1, sizeof(binTree_t *));
    data -> coeffList = (double *)     calloc(data -> membersAmount + 1, sizeof(double     ));
    if (data -> treesList ==  NULL) return $ERR(NOMEM, "NOT ENOUGH MEMORY FOR TREE LIST" );
    if (data -> coeffList ==  NULL) return $ERR(NOMEM, "NOT ENOUGH MEMORY FOR COEFF LIST");
    (data -> treesList)[0] = inTree;

    return OK;
}

errorStatus_e SeriesDoMath(seriesData_t *data, FILE *latexFile)
{
    assert(data);
    assert(latexFile);
    errorStatus_e statusCode = OK;

    TEX("\\section{Берём производные}");
    for (int ind = 1; ind <= data -> membersAmount; ind++) {
        TEX("\\subsection{член $f^{(%d)}(%c)$}", ind, VARS[data -> varToDiff].name);
        RUN_COMMAND(FindDerivative(
              (data -> treesList)[ind - 1], 
            &((data -> treesList)[ind])   , 
               data -> varToDiff          ,
            latexFile), "PROBLEM WHILE DIFF");
    }

    TEX("\\section{Подсчитываем коэффициенты}");
    for (int ind = 0; ind <= data -> membersAmount; ind++) {
        RUN_COMMAND(DoCalcOperations(
             (data -> treesList[ind]) -> data, 
            &(data -> coeffList[ind]), 
              data -> dotToSeries), "PROBLEM WHILE DIFF");
        TEX("\n\n член $a_{%d} = f^{%d}(%lg) = %lg$ \n\n", 
            ind, ind, 
            (data -> dotToSeries)[data -> varToDiff], 
            (data -> coeffList  )[ind]);
    }

    return statusCode;
}

errorStatus_e SeriesOutResult(seriesData_t *data, FILE *latexFile)
{
    assert(data);
    assert(latexFile);
    
    TEX("\\section{В конце концов}");
    TEX("\\begin{dmath*}\n f(%c) = ", VARS[data -> varToDiff].name);
    if (!IsZero((data -> coeffList)[0])) TEX("%lg", (data -> coeffList)[0]);

    size_t fact = 1;
    for (size_t ind = 1; ind <= data -> membersAmount; ind++) {
        fact *= ind;
        double val = ((double) (data -> coeffList)[ind])/fact;

        if (!IsZero(val)) {
            if (IsZero((data -> dotToSeries)[data -> varToDiff])) {
                TEX("%c %lg \\cdot x^{%zu}", (val >= 0) ? '+' : '-' , fabs(val), ind);
            } else {
                TEX("%c %lg \\cdot (x - %lg)^{%zu}", 
                    (val >= 0) ? '+' : '-' , 
                    fabs(val), 
                    (data -> dotToSeries)[data -> varToDiff], 
                    ind);
            }
        }
    }
    TEX("\\end{dmath*}\n");

    return OK;
}

errorStatus_e DtorSeriesData(seriesData_t *data)
{
    assert(data);

    free(data -> dotToSeries);
    for (int ind = 1; ind <= data -> membersAmount; ind++)
        TreeDtor((data -> treesList)[ind]);
    free(data -> treesList);
    free(data -> coeffList);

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