#include "menu.h"
#include "tests.h"
#include <Windows.h>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::cout << "+--------------------------------------------------------+\n";
    std::cout << "|   ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ ¹3 - ÀËÃÎÐÈÒÌÛ ÍÀ ÃÐÀÔÀÕ        |\n";
    std::cout << "|   Êóðñ: Èíôîðìàòèêà (îðãàíèçàöèÿ è ïîèñê äàííûõ)      |\n";
    std::cout << "+--------------------------------------------------------+\n";

    if (argc > 1 && std::string(argv[1]) == "test") {
        TestRunner::runAllTests();
    }
    else {
        Menu::runInteractiveMode();
    }

    return 0;
}
