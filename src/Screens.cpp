#include "Screens.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

namespace Screens {

void clearConsole() {
#if defined(_WIN32) || defined(_WIN64)
    if (std::system("cls") != 0) { /* non-fatal: cosmetic only */ }
#else
    if (std::system("clear") != 0) { /* non-fatal: cosmetic only */ }
#endif
}

void showWelcomeBanner() {
    clearConsole();
    std::cout << "\n\n\n"
              << "          **************************************************************************************\n\n"
              << "                                 W E L C O M E  T O  T E T R I S  G A M E ! !\n\n"
              << "          **************************************************************************************\n\n\n\n";
}

void showCountdownAnimation(const std::string& playerName) {
    clearConsole();
    std::cout << "\n\n\n"
              << "          *************************************************************************\n\n"
              << "                                      T E T R I S  G A M E\n\n"
              << "                                      Get Ready, " << playerName << "..!!\n\n"
              << "          *************************************************************************\n\n\n\n\n\n\n"
              << "                                    L O A D I N G ";

    for (int i = 0; i < 5; ++i) {
        std::cout << "." << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    static const char* digits[4] = {
        R"(
                                          _
                                         / |
                                         | |
                                         | |
                                         | |
                                         |_|
        )",
        R"(
                                        ______
                                       / ____ \
                                       \/   / /
                                           / /
                                          / /___
                                         /______|
        )",
        R"(
                                         ____
                                        |___ \
                                          __) |
                                         |__ <
                                         ___) |
                                        |____/
        )",
        R"(
                          _____   _______      __      _____     _______
                         / ____| |_______|    /  \     |  __ \  |_______|
                        | (___      | |      / _  \    | |__) |    | |
                         \___ \     | |     / / \  \   |  _  /     | |
                         ____) |    | |    /  ____  \  | | \ \     | |
                        |_____/     |_|   /__/    \__\ |_|  \_\    |_|
        )"
    };

    for (int i = 3; i >= 0; --i) {
        clearConsole();
        std::cout << "\n\n\n\n\n\r                                    Starting in:\n\n\n";
        std::cout << digits[i] << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(600));
    }

    clearConsole();
}

void showGameOverBanner(int score, int playerBest, int globalBest, bool isNewGlobalRecord) {
    clearConsole();
    std::cout << "\n\n\n"
              << R"(
                              _____                         ____
                             / ____|                       / __ \
                            | |  __  __ _ _ __ ___   ___  | |  | |_   _____ _ __
                            | | |_ |/ _` | '_ ` _ \ / _ \ | |  | \ \ / / _ \ '__|
                            | |__| | (_| | | | | | |  __/ | |__| |\ V /  __/ |
                             \_____|\__,_|_| |_| |_|\___|  \____/  \_/ \___|_|
        )" << "\n\n\n\n\n"
              << "                                        G A M E  O V E R  ! ! ! \n\n\n\n\n"
              << "Your Score        : " << score << "\n"
              << "Your Best Score   : " << playerBest << "\n"
              << "Global Best Score : " << globalBest << "\n\n";

    if (isNewGlobalRecord) {
        std::cout << "*** NEW GLOBAL HIGH SCORE! ***\n\n";
    }
}

} // namespace Screens
