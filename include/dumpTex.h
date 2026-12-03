#ifndef DUMP_TEX_H
#define DUMP_TEX_H

#include "basic.h"
#include "binTree.h"

// -------------------------- Latex printf --------------------------------

const int CLEVER_WORDS_AMOUNT = 20;
const char *const OUT_CLEVER_WORDS[] = {
    "Нетрудно заметить что:\n",
    "Простыми математическими преобразованиями:\n",
    "Проделав несколько простых вычислений:\n",
    "Легко получить что:\n",
    "Раскрывая скобки и приводя подобные достаточно просто получить результат:\n",
    "После очевидных упрощений имеем:\n",
    "Путём элементарных алгебраических преобразований получаем:\n",
    "Отсюда непосредственно следует, что:\n",
    "Тривиальным образом приходим к выражению:\n",
    "После ряда рутинных выкладок (здесь не приводятся) выражение принимает вид:\n",
    "Непосредственной проверкой можно убедиться, что:\n",
    "Воспользовавшись стандартными тождествами, находим:\n",
    "Глядя на выражение пристальным взглядом, получаем:\n",
    "В силу очевидных соображений симметрии и здравого смысла:\n",
    "Понизив степень и сгруппировав слагаемые, без труда находим:\n",
    "Учитывая вышесказанное, в два счёта получаем:\n",
    "Пропуская скучные промежуточные выкладки:\n",
    "Из базовых свойств дифференцирования мгновенно вытекает:\n",
    "Пользуясь уже имеющимся мат аппаратом:\n",
    "Применяя школьные знания:\n",
};

const char *const OUT_SKIP_WORDS[] = {
    "Дальнейшие вычисления оставим читателю в качестве простого упражнения, сразу записав ответ:\n",
    "Очевидно, что:\n",
    "Опустив немного рутины, очевидной любому внимательному читателю:\n"
};
// -------------------------- !Latex printf --------------------------------

errorStatus_e TexCalcStart(binTree_t *tree, double *varsList, FILE* latexFile);
errorStatus_e TexCalcEnd(double ans, FILE* latexFile);

errorStatus_e TexDumpStart(FILE **latexFilePtr);
errorStatus_e TexDumpEnd(FILE *latexFile);
errorStatus_e TexBeginingPage(const char *workName, FILE *latexFile);

errorStatus_e TexDumpTree(binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDumpNode(binTreeNode_t *inNode, FILE *latexFile);

errorStatus_e AddCleverPhrase(FILE *latexFile);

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


errorStatus_e TexDiffConst           (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffVar             (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpSum           (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpMult          (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpSub           (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpDiv           (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpDegFuncInC    (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpDegCInFunc    (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpDegFuncInFunc (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpLogBaseC      (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpLogBaseFunc   (binTreeNode_t *inNode, FILE *latexFile);
errorStatus_e TexDiffOpOneArgFunc    (binTreeNode_t *inNode, binTreeNode_t *outNode, FILE *latexFile);


#define TEX(...)      fprintf(latexFile  , __VA_ARGS__); 
#define GNU_PLOT(...) fprintf(gnuPlotFile, __VA_ARGS__);

#define GNU_PLOT_FILE_NAME "plot.gn"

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