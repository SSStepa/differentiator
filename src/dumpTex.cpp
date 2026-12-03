#include "../include/dumpTex.h"


errorStatus_e TexDumpStart(FILE **latexFilePtr)
{
    assert(latexFilePtr);
    errorStatus_e statusCode = OK;

    RUN_COMMAND(OpenFile(latexFilePtr, LATEX_TEXT_FILE, "a"), "PROBLEM WHILE TEX FILE OPEN");

    FILE *latexFile = *latexFilePtr;
    
    TEX("\\documentclass[a4paper, 12pt]{article}\n");
    TEX("\\usepackage[utf8]{inputenc}\n");
    TEX("\\usepackage[T2A]{fontenc}\n");
    TEX("\\usepackage[russian]{babel}\n");
    TEX("\\usepackage{breqn}");
    TEX("\\usepackage{amsmath, amssymb, amsfonts}\n");
    TEX("\\usepackage[left=2cm, right=2cm, top=2cm, bottom=2cm]{geometry}\n");
    TEX("\\usepackage{breqn}\n");
    TEX("\\usepackage{graphicx}");
    TEX("\\usepackage{float}");

    TEX("\\begin{document}\n");
    return OK;
}

errorStatus_e TexDumpEnd(FILE *latexFile)
{
    assert(latexFile);

    fprintf(latexFile, "\\end{document}\n");

    fclose(latexFile);

    system("wsl pdflatex -interaction=batchmode latexOutFile.tex");
    system("code latexOutFile.pdf");

    return OK;
}

errorStatus_e TexCalcStart(binTree_t *tree, double *varsList, FILE* latexFile)
{
    assert(tree);
    assert(varsList);
    assert(latexFile);

    TexBeginingPage("Вычисление выражения", latexFile);
    TEX("Вычисляю выражение:\n");
    TexDumpTree(tree -> data, latexFile);
    TEX("С переменными:\n");
    for (int ind = 0; ind < VARS_AMOUNT; ind++) {
        if (!isnan(varsList[ind])) {
            TEX("$$<%c> = %lg$$\n", VARS[ind].name, varsList[ind]);
        }
    }

    return OK;
}

errorStatus_e TexCalcEnd(double ans, FILE* latexFile)
{
    assert(latexFile);

    TEX("Очевидно и легко получить что это : %lg", ans);

    return OK;
}

errorStatus_e TexDumpTree(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    errorStatus_e statusCode = OK;
    
    TEX("\\begin{dmath*}");
    TexDumpNode(inNode, latexFile);
    TEX("\\end{dmath*}\n");
    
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
    
    TEX("(");
    TexDumpNode(IN_L, latexFile);
    TEX(") \\cdot (");
    TexDumpNode(IN_R, latexFile);
    TEX(")");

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
    TEX("}{");
    TexDumpNode(IN_R, latexFile);
    TEX("}");

    return OK;
}

errorStatus_e TexOpDeg(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    if (T(IN_R) == CONST_T && IsZero(C(IN_R) - 0.5)) {
        TEX("\\sqrt{");
        TexDumpNode(IN_L, latexFile);
        TEX("}");
    } else {
        TEX("{(");
        TexDumpNode(IN_L, latexFile);
        TEX(")}^{");
        TexDumpNode(IN_R, latexFile);
        TEX("}");
    }

    return OK;
}

errorStatus_e TexOpLog(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);
    
    TEX("\\log_{");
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

errorStatus_e TexDiffConst(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}");
    TEX("(");
    TexDumpNode(inNode, latexFile);
    TEX(")' = 0");
    TEX("\\end{dmath*}");

    return OK;
}

errorStatus_e TexDiffVar(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}");
    TEX("(");
    TEX("%c", VARS[IN_VAR].name);
    TEX(")' = 1");
    TEX("\\end{dmath*}");

    return OK;
}

errorStatus_e TexDiffOpSum(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}");
    TEX("(");
    TexOpSum(inNode, latexFile);
    TEX(")' = (");
    TexDumpNode(IN_L, latexFile);
    TEX(")' + (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'\n");
    TEX("\\end{dmath*}\n");

    return OK;
}

errorStatus_e TexDiffOpSub(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}");
    TEX("(");
    TexOpSub(inNode, latexFile);
    TEX(")' = (");
    TexDumpNode(IN_L, latexFile);
    TEX(")' - (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'\n");
    TEX("\\end{dmath*}\n");

    return OK;
}

errorStatus_e TexDiffOpMult(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
    TexOpMult(inNode, latexFile);
    TEX(")' = (");
    TexDumpNode(IN_L, latexFile);
    TEX(")' \\cdot ");
    TexDumpNode(IN_R, latexFile);
    TEX(" + ");
    TexDumpNode(IN_L, latexFile);
    TEX(" \\cdot (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'\n");
    TEX("\\end{dmath*}\n")

    return OK;
}

errorStatus_e TexDiffOpDiv(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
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
    TEX(")^2$$\n");
    TEX("\\end{dmath*}\n")

    return OK;
}

// (u^c)' = c * u^(c - 1) * u'
errorStatus_e TexDiffOpDegFuncInC(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
    TexOpDeg(inNode, latexFile);
    TEX(")' = ");
    TexDumpNode(IN_R, latexFile);
    TEX(" \\cdot (");
    TexDumpNode(IN_L, latexFile);
    TEX(")^{");
    TexDumpNode(IN_R, latexFile);
    TEX(" - 1} \\cdot (");
    TexDumpNode(IN_L, latexFile);
    TEX(")'\n");
    TEX("\\end{dmath*}\n")

    return OK;
}

// (a^v)' = a^v * ln(a) * v'
errorStatus_e TexDiffOpDegCInFunc(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
    TexOpDeg(inNode, latexFile);
    TEX(")' = ");
    TexOpDeg(inNode, latexFile);
    TEX(" \\cdot \\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(") \\cdot (");
    TexDumpNode(IN_R, latexFile);
    TEX(")'\n");
    TEX("\\end{dmath*}\n")

    return OK;
}

// (u^v)' = u^v * (v' * ln(u) + (v * u') / u)
errorStatus_e TexDiffOpDegFuncInFunc(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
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
    TEX("}\\right)\n");
    TEX("\\end{dmath*}\n")

    return OK;
}

// (log_a(v))' = v' / (v * ln(a))
errorStatus_e TexDiffOpLogBaseC(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
    TexOpLog(inNode, latexFile);
    TEX(")' = \\frac{(");
    TexDumpNode(IN_R, latexFile);
    TEX(")'}{");
    TexDumpNode(IN_R, latexFile);
    TEX(" \\cdot \\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(")}\n");
    TEX("\\end{dmath*}\n")

    return OK;
}

// (log_u(v))' = (ln(v) / ln(u))'
errorStatus_e TexDiffOpLogBaseFunc(binTreeNode_t *inNode, FILE *latexFile)
{
    assert(inNode);
    assert(latexFile);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
    TexOpLog(inNode, latexFile);
    TEX(")' = \\left(\\frac{\\ln(");
    TexDumpNode(IN_R, latexFile);
    TEX(")}{\\ln(");
    TexDumpNode(IN_L, latexFile);
    TEX(")}\\right)'\n");
    TEX("\\end{dmath*}\n")

    return OK;
}
errorStatus_e TexDiffOpOneArgFunc(binTreeNode_t *inNode, binTreeNode_t *outNode, FILE *latexFile)
{
    assert(inNode);
    assert(outNode);

    AddCleverPhrase(latexFile);

    TEX("\\begin{dmath*}\n")
    TEX("(");
    TexDumpNode(inNode, latexFile);
    TEX(")' = ");
    TexDumpNode(outNode -> left, latexFile);

    TEX("\\cdot ({");
    TexDumpNode(IN_R, latexFile);
    TEX("})'");
    TEX("\\end{dmath*}\n")
    
    return OK;
}

errorStatus_e AddCleverPhrase(FILE *latexFile)
{
    assert(latexFile);

    TEX("%s", OUT_CLEVER_WORDS[rand() % CLEVER_WORDS_AMOUNT]);

    return OK;
}

errorStatus_e TexBeginingPage(const char *workName, FILE *latexFile)
{
    assert(workName);
    assert(latexFile);

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char dateStr[11];
    strftime(dateStr, sizeof(dateStr), "%d.%m.%Y", t);

    TEX("\\begin{titlepage}\n");
    TEX("\\centering\n");
    TEX("{\\large МОСКОВСКИЙ ФИЗИКО-ТЕХНИЧЕСКИЙ ИНСТИТУТ}  \\\n");
    TEX("{\\large ФРКТ}\\\\\n[2cm]\n");
    TEX("{\\huge\\bfseries %s}\\\\\n[0.5cm]\n", workName);
    TEX("{\\large Автор: Шикло Степан Сергеевич Б01-611}\\\\\n[1cm]\n");
    TEX("{\\large %s}\n", dateStr);
    TEX("\\end{titlepage}\n");
    TEX("\\newpage\n");

    return OK;
}
