#pragma once

#include <variant>
#include <vector>
#include "SudokuBoard.hpp"

class SudokuGame {
private:
    SudokuBoard board;
    bool isPlaying;
    bool isSolved;
    void printBoard()const;
    void handleNextMove();
    void handleClearCellInput();
    bool handleReset();
    void handleSolve();
    void gameMenu() ;
    std::vector<int> readInt() const;
    char readChar() const;
    bool lineCleaner(std::string& line) const;

public:
    SudokuGame();
    void run();
    
};

