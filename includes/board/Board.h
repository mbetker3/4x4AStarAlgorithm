//
// Created by Michael Betker on 5/17/25.
//
#ifndef BOARD_H
#define BOARD_H

#include "../tiles/Tile.h"

class Board {
public:
    explicit Board(const int& size);
    Board(const int& size, const std::string& info);
    Board(const Board& other);

    [[nodiscard]] int getStepsFromSolve() const;
    [[nodiscard]] int getStepsFromBegin() const;

    void fromString(const std::string& info);
    [[nodiscard]] std::string toString() const;
    [[nodiscard]] bool isGoal(const std::string& solvedString) const;

    [[nodiscard]] Coord getZero() const;
    [[nodiscard]] std::vector<Board> neighbors() const;

    friend std::ostream& operator<<(std::ostream& os, const Board& board);

    void swapThese(const Coord& lhs, const Coord& rhs);

    [[nodiscard]] const std::vector<std::vector<Tile>>& getTiles() const;

    [[nodiscard]] int getSize() const;

    [[nodiscard]] int manHatConflicts() const;

private:
    int size{};
    std::vector<std::vector<Tile>> tiles;
    [[nodiscard]] int manHat() const;
    [[nodiscard]] int generateStepsFromBegin() const;
};
#endif
