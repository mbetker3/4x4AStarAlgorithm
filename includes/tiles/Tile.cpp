//
// Created by Michael Betker on 5/17/25.
//

#include "Tile.h"

Tile::Tile(): loc(0,0), solve(0,0), start(0,0) {
}

Tile::Tile(const Coord &location, const Number &number, const int& boardSize) : boardSize(boardSize), loc(location.x, location.y), solve(2,2), start(location.y, location.x), num(number) {
    if (num == Number::zero) t = Type::blank;
    else t = Type::number;
    if (num == Number::zero) { solve.x = 2, solve.y = 2; } else {
        const int n = num;
        solve.x = (n - 1) % boardSize;
        solve.y = (n - 1) / boardSize;
    }
}

Type Tile::getType() const {
    return t;
}

Number Tile::getNumber() const {
    return num;
}

Coord Tile::getSolve() const {
    return solve;
}

Coord Tile::getLocation() const {
    return loc;
}

int Tile::manHat() const {
    if (num == Number::zero)
        return 0;
    return std::abs(loc.x - solve.x) + std::abs(loc.y - solve.y);
}

int Tile::disFromStart() const {
    if (num == Number::zero)
        return 0;
    return std::abs(loc.x - start.x) + std::abs(loc.y - start.y);
}


void Tile::setNumber(const Number &number) {
    num = number;
}

void Tile::setLocation(const Coord &location) {
    loc.x = location.y;
    loc.y = location.x;
}

bool Tile::isBlank() const {
    return t == Type::blank;
}
