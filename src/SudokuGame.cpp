#include "SudokuGame.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <limits>
#include <cctype>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

    
    void SudokuGame::printBoard() const{
        for (int i = 0; i < 9; ++i) {
            if (i%3 == 0 && i != 0) {
                std::cout << "-------+--------+------" << std::endl;
            }
            for (int j = 0; j < 9; ++j) {
                if (j%3 == 0 && j != 0) {
                    std::cout << " | ";
                }
               if (board.getCell(i, j) == 0) {
                    std::cout << "* ";
                } else {
                    if(board.isCellFixed(i, j)){
                        std::cout << "\033[1;36m" << board.getCell(i, j) << "\033[0m "; 
                    } else {
                        std::cout << "\033[1;32m" << board.getCell(i, j) << "\033[0m "; 
                    }
                }
            }
            std::cout << std::endl;
        }
    }
    void SudokuGame::handleNextMove() {
        while (true) {
            std::cout << "Enter row (1-9), column (1-9) and number (1-9) [Type 0 to go back]: ";
            std::vector<int> input = readInt();
            if (input.size() == 1 && input[0] == 0) 
                return; // User chose to go back
            if (input.size() == 3) {
                int row = input[0] - 1; // Convert to 0-based index
                int col = input[1] - 1; // Convert to 0-based index
                int num = input[2];
                if (!board.setCell(row, col, num)) {
                    std::cout << "Invalid move! Try again." << std::endl;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                    continue; // Invalid move, ask for input again
                }
                if(board.isSolved()){
                    isSolved = true; 
                    std::cout << "\033[2J\033[1;1H"; // Clear the console
                    printBoard();
                    std::cout << "Congratulations! You've solved the puzzle!" << std::endl;
                    return; // Exit the function after solving
                }
                break; // Valid move, exit the loop
            }
             else 
                std::cout << "Invalid input!" << std::endl;
        }
    }
    void SudokuGame::handleClearCellInput() {
        while (true) { 
            std::cout << "Enter row (1-9), column (1-9) of cell to clear [Type 0 to go back]: ";
            std::vector<int> input = readInt();
            if (input.size() == 1 && input[0] == 0)
                return; // User chose to go back
            if (input.size() == 2) {
                int row = input[0] - 1; // Convert to 0-based index
                int col = input[1] - 1; // Convert to 0-based index
                if (!board.clearCell(row, col)) {
                    std::cout << "Invalid move! Try again." << std::endl;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                    continue ; // Invalid move
                }
                break; // Valid move, exit the loop
            }
        }
    }
    bool SudokuGame::handleReset() {
        char choice;
        while (true) {
            std::cout << "Do you want to reset all your moves? (y/n): ";
            choice = readChar();
            if (choice == 'y' || choice == 'Y') {
                board.resetPlayerMoves();
                return true; // Reset successful
            }
            else if (choice == 'n' || choice == 'N') {
                return false; // Reset cancelled
            } else {
                std::cout << "Invalid input! Please enter 'y' or 'n'." << std::endl;
                continue; // Ask again
            }
        }
    }
    void SudokuGame::handleSolve(){
        char choice;
        while (true) {
            std::cout << "Do you want me to solve the puzzle? (y/n): ";
            choice = readChar();
            if (choice == 'y' || choice == 'Y') {
                if(!board.solve()){
                    std::cout << "The puzzle cannot be solved! - you have made a mistake." << std::endl;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
                    if (handleReset())
                        continue; // If reset was successful, continue to the next iteration
                    return; // Exit after handling the unsolvable case
                }
                else{
                    isSolved = true; // Mark the game as solved
                    std::cout << "\033[2J\033[1;1H"; // Clear the console
                    printBoard();
                    std::cout << "Thanks for playing!" << std::endl;
                    return;
                }
            }
            else if (choice == 'n' || choice == 'N') 
                return ; // Solve cancelled
            else {
            std::cout << "Invalid input! Please enter 'y' or 'n'." << std::endl;
            continue; // Ask again
            }
        }
    }
    void SudokuGame::gameMenu() {
        std::vector<int> userChoice;
        std::cout << "Menu Options:" << std::endl;
        std::cout << "1. Enter a number" << std::endl;
        std::cout << "2. Clear a cell" << std::endl;
        std::cout << "3. Reset all moves" << std::endl;
        std::cout << "4. Solve the puzzle" << std::endl;
        std::cout << "5. Get an AI hint" << std::endl;
        std::cout << "6. Quit" << std::endl;
        userChoice = readInt();
        if (userChoice.size()!=1 || (userChoice[0] < 1 || userChoice[0] > 6)) {
            std::cout << "Invalid choice! Please select a valid option." << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(1500));
            return;
        }
        if (userChoice[0] == 1) {
            handleNextMove();
        } else if (userChoice[0] == 2) {
            handleClearCellInput();
        } else if (userChoice[0] == 3) {
            handleReset();
        } else if (userChoice[0] == 4) {
            handleSolve();
        } else if (userChoice[0] == 5) {
            handleHint();
        } else if (userChoice[0] == 6) {
            std::cout << "Thanks for playing!" << std::endl;
            isPlaying = false;
        }
    }

    SudokuGame::SudokuGame(){
        std::cout << "chose a difficulty level 1(easy)-3(hard): "; // Clear the console
        bool validLevelInput = false;
        while (!validLevelInput) {
            std::vector<int> levelInput = readInt();
            if (levelInput.size() == 1 && levelInput[0] >= 1 && levelInput[0] <= 3) {
                validLevelInput = true;
                board.PuzzleCreator(levelInput[0]);
            } else {
                std::cout << "Invalid input! Please enter a number between 1 and 3: ";
            }
        }
        isPlaying = true;
        isSolved = false;
    }
    void SudokuGame::run() {
        while (isPlaying && !isSolved) {
            std::cout << "\033[2J\033[1;1H"; // Clear the console
            printBoard();
            gameMenu();
        }
    }          
    std::vector<int> SudokuGame::readInt() const {
        std::string line;
        std::vector<int> values = {};
        std::string number;
        bool isValid = true;
        while (true) {
            isValid = true;
            values.clear();
            if (!std::getline(std::cin, line)) {
                if (std::cin.eof()) 
                    return {};
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (!lineCleaner(line)) {
                std::cout << "Invalid characters in input. Try again: ";
                continue;
            }
            std::istringstream iss(line);
            while(iss >> number) {
                if (number.size() != 1 || !std::isdigit(static_cast<unsigned char>(number[0]))) {
                    isValid = false;
                    break;
                }
                values.push_back(number[0] - '0'); 
            }
            if (!isValid || values.empty()) {
                std::cout << "Invalid input, please enter valid numbers only. Try again: ";
                continue;
            }
            return values;
        }
    }
    char SudokuGame::readChar() const {
        std::string line;
        std::string str;
        std::vector<std::string> strings = {};
        bool isValid = true;
        while (true) {
            isValid = true;
            strings.clear();
            if (!std::getline(std::cin, line)) {
                if (std::cin.eof()) 
                    return '\0';
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (!lineCleaner(line)) {
                std::cout << "Invalid characters in input. Try again: ";
                continue;
            }
            std::istringstream iss(line);
            while(iss >> str) {
                strings.push_back(str);
            }
            if (strings.size() != 1 || strings[0].size() != 1 || !std::isalpha(static_cast<unsigned char>(strings[0][0]))) 
                isValid = false;
            if (!isValid || strings.empty()) {
                std::cout << "Invalid input, please enter valid characters only. Try again: ";
                continue;
            }
            return strings[0][0];
        }
    }
    bool SudokuGame::lineCleaner(std::string& line) const {
        for (char& ch : line) {
            unsigned char c = static_cast<unsigned char>(ch);
            if (ch == ',') {
                ch = ' ';
            } else if (!std::isspace(c) && !std::isalnum(c)) {
                return false;
            }
        }
        return true;
        }
    void SudokuGame::handleHint() {
        std::cout << "\nFetching hint from Gemini...\n";
        try {
            GeminiClient client;
            const std::string hint = client.getHint(board.getBoard(), board.getFixedCells());
            std::cout << "\nHint:\n" << hint << "\n";
        } catch (const std::exception& e) {
            std::cerr << "\nCould not fetch hint: " << e.what() << "\n";
        }

        std::cout << "\nPress Enter to continue...";
        std::string dummy;
        std::getline(std::cin, dummy);
    }