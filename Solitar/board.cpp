#include "board.h"
#include <iostream>
#include <stdexcept>

// Constructor
Board::Board(int rows, int cols) : rows(rows), cols(cols), stoneCount(0) {
    allocateGrid();
}

// Destructor
Board::~Board() {
    deallocateGrid();
}

// Copy constructor
Board::Board(const Board& other) : rows(other.rows), cols(other.cols), stoneCount(other.stoneCount) {
    allocateGrid();
    copyGrid(other);
}

// Move constructor
Board::Board(Board&& other) noexcept 
    : rows(other.rows), cols(other.cols), grid(other.grid), stoneCount(other.stoneCount) {
    other.rows = 0;
    other.cols = 0;
    other.grid = nullptr;
    other.stoneCount = 0;
}

// Copy assignment operator
Board& Board::operator=(const Board& other) {
    if (this != &other) {
        deallocateGrid();
        rows = other.rows;
        cols = other.cols;
        stoneCount = other.stoneCount;
        allocateGrid();
        copyGrid(other);
    }
    return *this;
}

// Move assignment operator
Board& Board::operator=(Board&& other) noexcept {
    if (this != &other) {
        deallocateGrid();
        rows = other.rows;
        cols = other.cols;
        grid = other.grid;
        stoneCount = other.stoneCount;
        
        other.rows = 0;
        other.cols = 0;
        other.grid = nullptr;
        other.stoneCount = 0;
    }
    return *this;
}

// Private helper function - Grid allocation
void Board::allocateGrid() {
    if (rows > 0 && cols > 0) {
        grid = new char*[rows];
        for (int i = 0; i < rows; ++i) {
            grid[i] = new char[cols];
            for (int j = 0; j < cols; ++j) {
                grid[i][j] = ' ';
            }
        }
    } else {
        grid = nullptr;
    }
}

// Private helper function - Grid deallocation
void Board::deallocateGrid() {
    if (grid) {
        for (int i = 0; i < rows; ++i) {
            delete[] grid[i];
        }
        delete[] grid;
        grid = nullptr;
    }
}

// Private helper function - Copy grid content
void Board::copyGrid(const Board& other) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            grid[i][j] = other.grid[i][j];
        }
    }
}

// Private helper function - Count stones
void Board::countStones() {
    stoneCount = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (grid[i][j] == 'o') {
                stoneCount++;
            }
        }
    }
}

// Get cell content
char Board::getCell(int x, int y) const {
    if (x < 0 || x >= rows || y < 0 || y >= cols) {
        return ' ';
    }
    return grid[x][y];
}

// Check if position has stone
bool Board::hasStone(int x, int y) const {
    return getCell(x, y) == 'o';
}

// Check if position is empty
bool Board::isEmpty(int x, int y) const {
    return getCell(x, y) == '.';
}

// Check if move is valid
bool Board::isValidMove(const Move& move) const {
    int x = move.getX();
    int y = move.getY();
    int d = move.getDirection();
    
    // Check board boundaries
    if (x < 0 || x >= rows || y < 0 || y >= cols) {
        return false;
    }
    
    // Current position must have a stone
    if (!hasStone(x, y)) {
        return false;
    }
    
    int dx = 0, dy = 0;
    switch (d) {
        case 0: dx = -1; break; // up
        case 1: dy = 1; break;  // right
        case 2: dx = 1; break;  // down
        case 3: dy = -1; break; // left
        default: return false;
    }
    
    // Jumped stone coordinates
    int jumpX = x + dx;
    int jumpY = y + dy;
    
    // Target position
    int targetX = x + 2 * dx;
    int targetY = y + 2 * dy;
    
    // Boundary checks
    if (jumpX < 0 || jumpX >= rows || jumpY < 0 || jumpY >= cols ||
        targetX < 0 || targetX >= rows || targetY < 0 || targetY >= cols) {
        return false;
    }
    
    // Jumped position must have a stone
    if (!hasStone(jumpX, jumpY)) {
        return false;
    }
    
    // Target position must be empty
    if (!isEmpty(targetX, targetY)) {
        return false;
    }
    
    return true;
}

// Execute a move
void Board::executeMove(const Move& move) {
    if (!isValidMove(move)) {
        throw std::invalid_argument("Invalid move");
    }
    
    int x = move.getX();
    int y = move.getY();
    int d = move.getDirection();
    
    int dx = 0, dy = 0;
    switch (d) {
        case 0: dx = -1; break; // up
        case 1: dy = 1; break;  // right
        case 2: dx = 1; break;  // down
        case 3: dy = -1; break; // left
    }
    
    // Apply the move
    grid[x][y] = '.';
    grid[x + dx][y + dy] = '.';
    grid[x + 2 * dx][y + 2 * dy] = 'o';
    
    stoneCount--;
}

// Undo a move
void Board::undoMove(const Move& move) {
    int x = move.getX();
    int y = move.getY();
    int d = move.getDirection();
    
    int dx = 0, dy = 0;
    switch (d) {
        case 0: dx = -1; break; // up
        case 1: dy = 1; break;  // right
        case 2: dx = 1; break;  // down
        case 3: dy = -1; break; // left
    }
    
    // Reverse the move
    grid[x][y] = 'o';
    grid[x + dx][y + dy] = 'o';
    grid[x + 2 * dx][y + 2 * dy] = '.';
    
    stoneCount++;
}

// Check if board is solved
bool Board::isSolved(int targetX, int targetY) const {
    return (stoneCount == 1) && hasStone(targetX, targetY);
}

// Input operator
std::istream& operator>>(std::istream& is, Board& board) {
    // Read dimensions
    is >> board.rows >> board.cols;
    is.ignore();
    
    // Reallocate grid
    board.deallocateGrid();
    board.allocateGrid();
    
    // Read grid content
    std::string line;
    for (int i = 0; i < board.rows; ++i) {
        std::getline(is, line);
        for (int j = 0; j < board.cols; ++j) {
            if (j < line.length()) {
                board.grid[i][j] = line[j];
            }
        }
    }
    
    // Count stones
    board.countStones();
    
    return is;
}

// Output operator  
std::ostream& operator<<(std::ostream& os, const Board& board) {
    for (int i = 0; i < board.rows; ++i) {
        for (int j = 0; j < board.cols; ++j) {
            os << board.grid[i][j];
        }
        os << '\n';
    }
    return os;
}
