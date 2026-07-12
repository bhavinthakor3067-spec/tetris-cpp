#pragma once

// =============================================================================
// Singleton<T>  --  small reusable CRTP base for "exactly one instance,
// globally reachable" services (here: ScoreManager).
//
// Using a template base instead of hand-rolling the same getInstance()
// boilerplate on every singleton-ish class keeps that plumbing in one place
// and documents the intent: any class that derives from Singleton<Derived>
// opts into Meyer's-singleton semantics (lazy, thread-safe construction,
// automatic destruction at program exit) for free.
// =============================================================================

template <typename T>
class Singleton {
public:
    static T& instance() {
        static T inst; // constructed on first use, guaranteed thread-safe (C++11+)
        return inst;
    }

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

protected:
    Singleton() = default;
    ~Singleton() = default;
};
