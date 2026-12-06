#pragma once

#include <vector>

struct Roastery
{
    int x;
    int y;
};

struct Cafe
{
    int x;
    int y;
    int demand;  // not used in Level 1
};

// Implement this in solution.cc. See README.md for the rule.
// Returns one entry per cafe: the id (index into roasteries) of the roastery that supplies
// it, or -1 if no roastery is in range.
std::vector<int> assign(const std::vector<Roastery>& roasteries, const std::vector<Cafe>& cafes,
                        int range);
