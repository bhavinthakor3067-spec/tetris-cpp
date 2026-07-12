#include "Game.h"
#include "InputHandler.h"
#include "Renderer.h"
#include "ScoreManager.h"
#include "Screens.h"

#include <iostream>
#include <memory>
#include <string>

namespace {

const std::string kScoreFile = "tetris_scores.dat";

Difficulty promptDifficulty() {
    std::cout << "\n\nDifficulty Levels:\n"
              << "1. Easy\n2. Medium\n3. Hard\n\n"
              << "(Anything else defaults to Medium)\n"
              << "Set Difficulty Level: ";

    int choice = 0;
    std::cin >> choice;

    switch (choice) {
        case 1: return Difficulty::Easy;
        case 3: return Difficulty::Hard;
        case 2:
        default: return Difficulty::Medium;
    }
}

bool promptPlayAgain() {
    std::cout << "\nDo you want to play again?\n"
              << "Enter 1 for YES, 0 for NO: ";
    int choice = 0;
    std::cin >> choice;
    return choice == 1;
}

} // namespace

int main() {
    // Load the persistent global/player-best score table up front so the
    // very first round already has real numbers to display.
    ScoreManager::instance().load(kScoreFile);

    Screens::showWelcomeBanner();

    std::string playerName;
    std::cout << "\n\nEnter your name: ";
    std::cin.ignore();
    std::getline(std::cin, playerName);
    if (playerName.empty()) playerName = "Player";

    bool playAgain = true;

    while (playAgain) {
        Difficulty difficulty = promptDifficulty();

        Screens::showCountdownAnimation(playerName);

        auto& scoreManager = ScoreManager::instance();
        const int globalBestBefore = scoreManager.globalBest();

        // Dependency injection: Game only sees the IInputHandler / IRenderer
        // interfaces, main() is the one place that decides which concrete
        // implementations to wire up.
        Game game(playerName,
                  difficulty,
                  std::make_unique<TerminalInputHandler>(),
                  std::make_unique<AnsiRenderer>());

        int score = game.run(); // also records the score into scoreManager

        const bool isNewGlobalRecord = score > globalBestBefore;

        try {
            scoreManager.save(kScoreFile);
        } catch (const std::exception& e) {
            std::cerr << "\nWarning: could not save scores (" << e.what() << ")\n";
        }

        Screens::showGameOverBanner(score,
                                     scoreManager.playerBest(playerName),
                                     scoreManager.globalBest(),
                                     isNewGlobalRecord);
        playAgain = promptPlayAgain();
    }

    std::cout << "\nThanks for playing, " << playerName << "! Global best score: "
              << ScoreManager::instance().globalBest() << "\n";
    return 0;
}
