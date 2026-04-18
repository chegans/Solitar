#ifndef BOARD_H
#define BOARD_H

#include <iostream>

class Move {
private:
    int x;         // Satır (0-based)
    int y;         // Sütun (0-based)
    int direction; // Yön: 0=yukarı, 1=sağ, 2=aşağı, 3=sol

public:
    // Constructor
    Move(int x = 0, int y = 0, int direction = 0) : x(x), y(y), direction(direction) {}
    
    // Getter functions - const correct
    int getX() const { return x; }
    int getY() const { return y; }
    int getDirection() const { return direction; }
    
    // Setter functions
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    void setDirection(int newDir) { direction = newDir; }
};

class Board {
private:
    int rows; // Tahta boyutları (örn: 7x7)
    int cols; // Tahta boyutları (örn: 7x7)
    char** grid;   // 2D array: 'o'(taş), '.'(boş), ' '(geçersiz)
    int stoneCount;  // Kalan taş sayısı (performans için)

public:
    // Constructor & Destructor
    Board(int rows = 0, int cols = 0);
    ~Board();
    
    // Rule of Five
    Board(const Board& other);
    Board(Board&& other) noexcept;
    Board& operator=(const Board& other);
    Board& operator=(Board&& other) noexcept;
    
    // Public member functions
    bool isValidMove(const Move& move) const;// 1. (3,2)'de taş var mı? ('o')
                                                // 2. (2,2)'de taş var mı? (atlanacak) ('o')
                                                // 3. (1,2)'de boş mu? (hedef) ('.')
                                                // 4. Tahta sınırları içinde mi?
    void executeMove(const Move& move); // Önce: [3,2]=o, [2,2]=o, [1,2]=.
                                        // Sonra: [3,2]=., [2,2]=., [1,2]=o
                                        // stoneCount-- (1 taş azaldı)
    void undoMove(const Move& move);
    bool isSolved(int targetX, int targetY) const; // stoneCount == 1 ve target konumunda taş var mı?
    int getStoneCount() const { return stoneCount; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    char getCell(int x, int y) const;
    bool hasStone(int x, int y) const;
    bool isEmpty(int x, int y) const;
    
    // Input/Output operators
    friend std::istream& operator>>(std::istream& is, Board& board);
    friend std::ostream& operator<<(std::ostream& os, const Board& board);

private:
    // Private helper functions
    void allocateGrid();
    void deallocateGrid();
    void copyGrid(const Board& other);
    void countStones();
};

#endif
