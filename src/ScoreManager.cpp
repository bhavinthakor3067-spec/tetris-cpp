#include "ScoreManager.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

void ScoreManager::load(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        // First run, nothing to load yet -- not an error.
        return;
    }

    globalBest_ = 0;
    playerBests_.clear();

    std::string tag;
    while (in >> tag) {
        if (tag == "GLOBAL") {
            in >> globalBest_;
        } else if (tag == "PLAYER") {
            std::string name;
            int best = 0;
            in >> name >> best;
            playerBests_[name] = best;
        } else {
            // Unknown/corrupt line: skip the rest of it rather than crash.
            std::string discard;
            std::getline(in, discard);
        }
    }
}

void ScoreManager::save(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("ScoreManager: could not open '" + path + "' for writing");
    }

    out << "GLOBAL " << globalBest_ << "\n";
    for (const auto& [name, best] : playerBests_) {
        out << "PLAYER " << name << " " << best << "\n";
    }
}

bool ScoreManager::recordScore(const std::string& playerName, int score) {
    int& playerSlot = playerBests_[playerName]; // default-inits to 0 if new
    playerSlot = std::max(playerSlot, score);

    const bool newGlobalRecord = score > globalBest_;
    globalBest_ = std::max(globalBest_, score);

    return newGlobalRecord;
}

int ScoreManager::playerBest(const std::string& playerName) const {
    auto it = playerBests_.find(playerName);
    return it == playerBests_.end() ? 0 : it->second;
}
