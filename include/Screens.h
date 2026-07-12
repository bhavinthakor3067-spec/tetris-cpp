#pragma once

#include <string>

// =============================================================================
// Screens  --  intro/outro presentation only, kept deliberately separate
// from game logic (single-responsibility: Game knows nothing about banners,
// Screens knows nothing about tetrominoes).
// =============================================================================

namespace Screens {

void clearConsole();
void showWelcomeBanner();
void showCountdownAnimation(const std::string& playerName);
void showGameOverBanner(int score, int playerBest, int globalBest, bool isNewGlobalRecord);

} // namespace Screens
