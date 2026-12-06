#pragma once

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "util.h"

#define BOLD "\u001b[1m"
#define GRAY "\u001b[38;5;248m"
#define CYAN "\u001b[36m"
#define RED "\u001b[31m"
#define GREEN "\u001b[32m"
#define YELLOW "\u001b[33m"
#define RESET "\u001b[0m"

#define FAIL(...)                                                                                  \
    {                                                                                              \
        printf(RED BOLD "FAIL: " RESET __VA_ARGS__);                                               \
        printf("\n");                                                                              \
        std::exit(1);                                                                              \
    }

#define CHECK(condition, ...)                                                                      \
    if (!(condition))                                                                              \
    {                                                                                              \
        FAIL(__VA_ARGS__);                                                                         \
    }

// Lines of a test file, with their line numbers. Lines starting with '#' are skipped.
std::vector<std::pair<size_t, std::string>> read_file(const std::string& path);

struct Instance
{
    std::vector<Roastery> roasteries;
    std::vector<Cafe> cafes;
    int range = 0;
};

// Reads an input file (format in README.md).
Instance read_instance(const std::string& path);

// Reads an expected answer file: one roastery id (or -1) per cafe, one per line.
std::vector<int> read_expected(const std::string& path);
