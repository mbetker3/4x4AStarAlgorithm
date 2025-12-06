//
// Created by Michael Betker on 5/25/25.
//
#ifndef DUMMYBOARD_H
#define DUMMYBOARD_H

#include "../board/Board.h"

struct dummyTile final : public ml::Rectangle{
    explicit dummyTile(const Tile& tile);

    Coord loc;
    Number num;

};

struct dummyBoard {
    dummyBoard();
    explicit dummyBoard(const Board& realBoard);
    void swapThese(const Coord& here, const Coord& toHere);
    void init(const Board& realBoard);

    std::vector<std::vector<dummyTile>> tiles;
    int size{};
};

#endif



