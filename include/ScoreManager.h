#pragma once

#include "Common.h"
#include "Singleton.h"

#include <map>
#include <string>

// =============================================================================
// ScoreManager  --  tracks three tiers of score:
//
//   1. current score   -- this round only, lives entirely on Game.
//   2. player best      -- the highest score THIS player name has ever
//                          reached, kept across sessions.
//   3. global best      -- the highest score ANY player has ever reached on
//                          this machine, kept across sessions.
//
// It is a Singleton (via the CRTP Singleton<T> base) because "the high score
// table" is conceptually a single, program-wide resource -- exactly the kind
// of shared, mutable global state a Singleton is meant for, as opposed to
// reaching for a raw global variable.
//
// Persistence is deliberately a dependency-free, human-readable text format
// (see save/load) so the project builds with nothing beyond the standard
// library -- no external JSON dependency to install for a portfolio piece.
// =============================================================================

class ScoreManager : public Singleton<ScoreManager> {
    friend class Singleton<ScoreManager>; // only Singleton<T> may construct us

public:
    /// Loads persisted scores from `path`. If the file doesn't exist yet
    /// (first ever run) this is not an error -- we simply start from zero.
    void load(const std::string& path);

    /// Persists the current in-memory scores to `path`. Throws
    /// std::runtime_error if the file can't be written.
    void save(const std::string& path) const;

    /// Reports a freshly-finished round for `playerName`, updating both the
    /// per-player best and the global best as needed. Returns true if this
    /// round set a brand new global record.
    bool recordScore(const std::string& playerName, int score);

    int globalBest() const { return globalBest_; }
    int playerBest(const std::string& playerName) const;

private:
    ScoreManager() = default;

    int globalBest_ = 0;
    std::map<std::string, int> playerBests_;
};
