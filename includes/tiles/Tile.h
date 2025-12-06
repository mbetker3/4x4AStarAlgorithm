//
// Created by Michael Betker on 5/17/25.
//
#ifndef TILE_H
#define TILE_H

#include <Malena/common.hpp>
#include "../helpers/helpers.h"



class Tile final : ml::Rectangle{
public:
    Tile();
    explicit Tile(const Coord& location, const Number& number, const int& boardSize);

    Type getType() const;
    Number getNumber() const;
    Coord getSolve() const;
    Coord getLocation() const;
    [[nodiscard]] int manHat() const;
    [[nodiscard]] int disFromStart() const;

    void setNumber(const Number& number);
    void setLocation(const Coord& location);

    bool isBlank() const;

private:
    int boardSize{};
    Type t;
    Coord loc, solve, start;
    Number num;
};

#endif





