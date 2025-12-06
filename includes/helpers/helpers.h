//
// Created by Michael Betker on 5/17/25.
//

#ifndef HELPERS_H
#define HELPERS_H
#include <ostream>

struct Coord {
    int x;
    int y;

    Coord(const int& x, const int& y) : x(x), y(y) {};

    friend std::ostream& operator<<(std::ostream& os, const Coord& c) {
        os << "(" << c.x << ", " << c.y << ")";
        return os;
    }
};

enum Type {
    number,
    blank
};

enum Number {
    zero,
    one,
    two,
    three,
    four,
    five,
    six,
    seven,
    eight,
    nine,
    ten,
    eleven,
    twelve,
    thirteen,
    fourteen,
    fifteen,
    sixteen
};



template<typename Grid, typename Func>
void iterate(Grid& board, const int& size, Func f) {
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            f(board[x][y], x, y);
        }
    }
}

template<typename Grid, typename Func>
void iterate(const Grid& board, const int& size, Func f) {
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            f(board[x][y], x, y);
        }
    }
}

template<typename Grid, typename Func>
void offSet(const Grid& board, const int size, const Coord& zero, Func f)
{
    static constexpr int x[4] = { 1, -1,  0,  0 };
    static constexpr int y[4] = { 0,  0,  1, -1 };

    for (int i = 0; i < 4; ++i) {
        Coord curr{ zero.x + x[i], zero.y + y[i] };
        if (curr.x >= 0 && curr.x < size && curr.y >= 0 && curr.y < size) {
            f(board[curr.x][curr.y], curr);
        }
    }
}

struct InvalidSizeError final : public std::runtime_error {
    InvalidSizeError(const int& given, const int& expected) :
    std::runtime_error("Yeah so this size: " + std::to_string(given) +
          ", is not right you're gonna have to try something like this: " + std::to_string(expected)){}
};

struct Move {
    Move(): here(0,0), toHere(0,0) {
    };

    Move(const Coord& moveThis, const Coord& moveOther) : here(moveThis), toHere(moveOther) {
    };

    friend std::ostream& operator<<(std::ostream& os, const Move& move) {
        os << move.here << " -> " << move.toHere << std::endl;
        return os;
    }

    Coord here, toHere;
};

template<typename T>
void print(const T& printMe) {
    for (const auto& element : printMe) {
        std::cout << element << " ";
    }
}
#endif
