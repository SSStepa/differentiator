/**
 * @file basic.h
 * @brief structs, consts and funcs i use daily.
 */
#ifndef BASIC_H
#define BASIC_H

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include <sys/stat.h>
#include <stdio.h>
#include <getopt.h>
#include <time.h>
#include <stdarg.h>
#include <direct.h>

// -------------------------------------------------------- Project basic only -----------------------------------------------------------------------------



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
                    RUN_COMMAND(TreeNodeCreate(val, &conPtr), "PROBLEM WHILE CREATING CONST NODE");

#define INIT_OP(oVal)  binTreeNodeVal_t val = {};     \
                    val.nodeType         = OP_T;      \
                    val.nodeVal.opVal    = oVal;      \
                    RUN_COMMAND(TreeNodeCreate(val, outNodePtr), "PROBLEM WHILE CREATING OP NODE");

#define INIT_SUB_OP(oVal, conPtr)                                 \
                    val.nodeType         = OP_T;                  \
                    val.nodeVal.opVal    = oVal;                  \
                    RUN_COMMAND(TreeNodeCreate(val, &conPtr), "PROBLEM WHILE CREATING OP NODE");


#define DIFF_L(conPtr)    RUN_COMMAND(Diff(IN_L, &conPtr, varToDiff, latexFile), "PROBLEM WHILE DIFF FIND");
#define DIFF_R(conPtr)    RUN_COMMAND(Diff(IN_R, &conPtr, varToDiff, latexFile), "PROBLEM WHILE DIFF FIND");

#define COPY_NODE(conPtr)    RUN_COMMAND(CopyTreeNode(inNode, &conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");
#define COPY_L(conPtr)       RUN_COMMAND(CopyTreeNode(IN_L,   &conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");
#define COPY_R(conPtr)       RUN_COMMAND(CopyTreeNode(IN_R,   &conPtr), "PROBLEM WHILE COPYING LEFT SON TO NEW TREE");


#define REPLACE_WITH(val)                  \
                TreeNodeDelete(node);      \
                INIT_SUB_CONST(val, *node);


#define IS_CONST(val) (val == CONST_T)
#define IS_VAR(val)   (val == VAR_T)

// -------------------  !DSL --------------------------------------


// -------------------------------------------------------------------------------------------------------------------------------------------------------------
/**
 * @brief Work of function available results.
 */
enum errorStatus_e {
    OK       = 0, // all good
    WRIN     = 1, // function got bad args
    NOMEM    = 2, // not enough memory
    FILEERR  = 4, // no file to open.
 
    STACK_STRUCT     = 10, // problem with struct
    STACK_DATA       = 11, // wrong data format
    STACK_CAP        = 12, // zero capacity
    STACK_OVERFLOW   = 13,  // size > capacity
    STACK_UNDERFLOW  = 14, // size < 0;
    STACK_CANARY_RIP = 15, // rip of stack canary;

    TAKEN_LABEL = 20, // label already has it's 
    NO_LABEL = 21, // label does not exist

    WRLINK = 30, // wrong link between nodes in list
};

/**
 * @brief struct to store info about string: length and pointer to first element
 * str - pointer to the first element of the string
 * len - length of the string (with no \0)
 */
struct string_t {
    char *str;
    size_t len;
};


const char *const MY_LOG_FOLDER = "logs";

/**
 * used to check that function run correctly
 * 
 * need to be variable statusCode initialized.
 */
#define RUN_COMMAND(func, errorMessage)           \
    if ((statusCode = func) != OK)                \
        return $ERR(statusCode, errorMessage)


/**
 * Const to say that number is zero(all numbers less than EPSILON are regarded as zeros)
 */
const double EPSILON = 0.0001;

/**
 * function to check if number is zero
 */
bool IsZero(double x);
//------------------------------------------------------------- COLORS ------------------------------------------------------------------------
/**
 * Basic colors
 */
#define BLK "\e[0;30m"
#define RED "\e[0;31m"
#define GRN "\e[0;32m"
#define YEL "\e[0;33m"
#define BLU "\e[0;34m"
#define MAG "\e[0;35m"
#define CYN "\e[0;36m"
#define WHT "\e[0;37m"
#define COLOR_RESET "\e[0m"

//----------------------------------------------------- PRINTING VARS AND ERRORS ------------------------------------------------------------------------

/**
 * define to translate name of something into string (usually is used for debugging)
 */
#define TO_STR(str) #str
#define NUM_TO_STR(num) TO_STR(num)

/**
 * basic log file name
 */
const char *const LOG_FILE = "mainLog.html";

/**
 * max length of error message
 */
const int MAX_MESS_LENGTH = 200;
const int NAME_MAX_LENGTH = 80;

/**
 * struct used to describe error info 
 */
struct debuggingInfo_t{
    const char *variableName;           // Name of object variable 
    const char *fileCreationName;       // file where object was created
    const char *functionCreationName;   // function where object was created 
    int         lineCreationNumber;     // number of line where object was created 

    const char *errorText;              // error message if error had occurred
    errorStatus_e    err;                    // error code 
};

#define INIT_DEBUGGING_INFO(debuggingDataStruct, variableName, fileCreationName, functionCreationName, lineCreationNumber)    \
    debuggingDataStruct.variableName         = variableName + 1;                                                                  \
    debuggingDataStruct.fileCreationName     = fileCreationName;                                                              \
    debuggingDataStruct.functionCreationName = functionCreationName;                                                          \
    debuggingDataStruct.lineCreationNumber   = lineCreationNumber;
    

/**
 * fuctions used  for debugging. With macro to create call shorter Usage pattern(for all):
 * $ind(variable) => <variable.name> = <variable.value>
 * with line of call
 */
void InfoPrintfInt      (int var, const char *varName, const char *file, int line);
void InfoPrintfStr      (const char *var, const char *varName, const char *file, int line);
void InfoPrintfC        (char var, const char *varName, const char *file, int line);
void InfoPrintfDouble   (double var, const char *varName, const char *file, int line);
void InfoPrintfLlu      (size_t var, const char *varName, const char *file, int line);

#define $int(Variable) InfoPrintfInt(Variable, TO_STR(Variable), __FILE__, __LINE__)
#define $str(Variable) InfoPrintfStr(Variable, TO_STR(Variable), __FILE__, __LINE__)
#define $ch(Variable) InfoPrintfC(Variable, TO_STR(Variable), __FILE__, __LINE__)
#define $dbl(Variable) InfoPrintfDouble(Variable, TO_STR(Variable), __FILE__, __LINE__)
#define $llu(Variable) InfoPrintfLlu(Variable, TO_STR(Variable), __FILE__, __LINE__)

/**
 * begining of new log session
 * prints divider form previous info
 */
errorStatus_e SetUpLog();

/**
 * ending of log session(prints line that all good)
 */
errorStatus_e EndLog();

errorStatus_e LogPrintf(const char *messageType, const char *Mess, int line, const char *file, errorStatus_e ErrCode, ...);
errorStatus_e StartError();
errorStatus_e EndError();

#define $ERR(ErrCode, ErrorMessage, ...)         LogPrintf("<font color=red>ERROR</font>", ErrorMessage, __LINE__, __FILE__, ErrCode, ##__VA_ARGS__)
#define $INFO(InfoMessage, ...)           ON_DBG(LogPrintf("<font color=blue>INFO</font>", InfoMessage, __LINE__, __FILE__, OK,  ##__VA_ARGS__))

const char *const GRAPHVIZ_TEXT_FILE = "graphvizInfo.txt";
const char *const GRAPHVIZ_OUT_BASE  = "dumpGraphviz";

const char *const LATEX_TEXT_FILE    = "latexOutFile.tex";

#define LOGS_START()                                     \
    logs.logFile       = fopen(LOG_FILE,           "a"); \
    logs.graphvizFile  = fopen(GRAPHVIZ_TEXT_FILE, "w"); \
    assert(logs.logFile     );                           \
    assert(logs.graphvizFile);                           \

#define LOG_END()              \
    fclose(logs.logFile     ); \
    fclose(logs.graphvizFile); \


#define LOG_PRINTF(...) \
    fprintf(logs -> logFile, __VA_ARGS__); \
    fflush(logs -> logFile);


struct logFiles_t {
    FILE *logFile;
    FILE *graphvizFile;
    FILE *latexFile;
};

#define DEBUGGER

#ifdef DEBUGGER
#define ON_DBG(...) __VA_ARGS__

#define MY_ASSERT(...) \
    if (!(__VA_ARGS__)) \
        return $ERR(WRIN, "MY ASSERTION FAILED: WRONG INPUT TO FUNCTION"); 
#else
#define ON_DBG(...) 

#define MY_ASSERT(...) 
#endif

const char *const OPTS = "i:o:h";

errorStatus_e GetFileFull(const char *fileName, string_t *string);
errorStatus_e GetFileFullBin(const char *fileName, string_t *string);

errorStatus_e FlagsParse(int argc, char *const *argv, const char **FileToReadFrom, const char **FileToWriteTo);
void ShowHelp();

errorStatus_e InitLogDir();

errorStatus_e ClearBuffer();
void SkipSpaces(char **ptrToString);

const int INIT_GETLINE_BUFF = 128;

/// @brief my realization of getline
/// WARNING: doesnot add '\n' in the end
/// @param lineToWritePtr [out] line to write data in 
/// @param buffLen [out] length of dynamic line
/// @param stream [in] file to get chars from
/// @return length of line or -1 if error
ssize_t my_getline(char **lineToWritePtr, size_t *buffLen, FILE *stream);

errorStatus_e OpenFile(FILE **file, const char *fileName, const char *Mode);

#endif
