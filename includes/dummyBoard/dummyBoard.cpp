//
// Created by Michael Betker on 5/25/25.
//

#include "dummyBoard.h"

dummyBoard::dummyBoard() : tiles(), size(0) {
}

dummyTile::dummyTile(const Tile &tile) : loc(tile.getLocation()), num(tile.getNumber()) {
}

dummyBoard::dummyBoard(const Board &realBoard) {
    size = realBoard.getSize();
    auto realTiles = realBoard.getTiles();

    tiles.clear();
    tiles.resize(size);
    iterate(realTiles, size, [&](const Tile &tile, int x, int y) {
        tiles[x].emplace_back(tile);
    });
}

void dummyBoard::swapThese(const Coord &here, const Coord &toHere) {
    std::swap(tiles[here.x][here.y], tiles[toHere.x][toHere.y]);
    tiles[here.x][here.y].loc = toHere;
    tiles[toHere.x][toHere.y].loc = here;
}

void dummyBoard::init(const Board &realBoard) {
    size = realBoard.getSize();
    auto realTiles = realBoard.getTiles();

    tiles.clear();
    tiles.resize(size);
    iterate(realTiles, size, [&](const Tile &tile, int x, int y) {
        tiles[x].emplace_back(tile);
    });
}
