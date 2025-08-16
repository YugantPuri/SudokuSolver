#pragma once
#include "Board.h"
#include <optional>

// Backtracking solver: returns solved grid or std::nullopt if impossible.
class Solver {
public:
    static std::optional<Board::Grid> solve(const Board::Grid& grid);
private:
    static bool backtrack(Board::Grid& g);
    static bool findEmpty(const Board::Grid& g,int& r,int& c);
    static bool valid(const Board::Grid& g,int r,int c,int v);
};
