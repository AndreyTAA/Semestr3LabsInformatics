#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "ConsoleMenuTree.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    runConsoleMenu();
    return 0;
}