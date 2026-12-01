#include "../include/modes.h"

#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    srand((unsigned int)time(NULL)); 
    
    InitLogDir();
    GetDataAndChooseGameMode(0);

    return OK;
}