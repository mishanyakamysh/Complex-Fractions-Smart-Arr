#include "Fraction.h"
#include "Complex.h"
#include "martArr.h"
#include <windows.h>
int main()
{
    SetConsoleCP(CP_UTF8);       
    SetConsoleOutputCP(CP_UTF8);
    
    try {


        SmartArr<int> a(5600);
        std::cout << a[5599];
    }
    catch (const char* msg)
    {
        std::cout << msg << '\n';
    }
    std::cout << '\n' <<"11 11 2026!\n";
}