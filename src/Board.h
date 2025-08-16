#pragma once
#include <array>
#include <vector>

// Holds the current Sudoku state and the original clues so we can style them differently.
class Board {
public:
    using Grid = std::array<std::array<int,9>,9>;

    Board();
    void clear();
    void resetToOriginal();

    // Put value v at (r,c). v=0 clears. Returns true if it doesn't break the rules.
    bool set(int r,int c,int v);

    int  get(int r,int c) const;
    bool isEmpty(int r,int c) const;
    bool validAt(int r,int c,int v) const;

    bool loadPreset(const Grid& g); // also used by Random
    Grid getGrid() const;
    void setGrid(const Grid& g);
    const Grid& originalClues() const { return original_; }

    static std::vector<Grid> puzzleBank(); // small built-in set

private:
    Grid g_{};        // working grid
    Grid original_{}; // remember starting clues
};
