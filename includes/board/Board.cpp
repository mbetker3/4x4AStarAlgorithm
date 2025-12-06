//
// Created by Michael Betker on 5/22/25.
//
#include "Board.h"

Board::Board(const int& size) : size(size) {

}

Board::Board(const int& size, const std::string &info) : size(size) {
    fromString(info);
}

Board::Board(const Board &other) : size(other.size){
    tiles = other.tiles;

}

int Board::getStepsFromSolve() const {
    return manHatConflicts();
}

int Board::getStepsFromBegin() const {
    return generateStepsFromBegin();
}

int Board::manHat() const {
    int total = 0;
    iterate(tiles, size, [&](auto &tile, int x, int y){
        total += tile.manHat();
    });
    return total;
}

int Board::generateStepsFromBegin() const {
    int total = 0;
    iterate(tiles, size, [&](auto &tile, int x, int y){
        total += tile.disFromStart();
    });
    return total;
}


std::string Board::toString() const {
    std::string s;
    s.reserve(size*size);
    iterate(tiles, size, [&](auto &tile, int x, int y){
        s.push_back(static_cast<char>(97 + static_cast<int>(tile.getNumber())));
    });
    return s;
}

void Board::fromString(const std::string &info) {
    if (static_cast<int>(info.size()) != size * size)
        throw InvalidSizeError(static_cast<int>(info.size()), size * size);

    tiles.assign(size, std::vector<Tile>(size));

    iterate(tiles, size, [&](Tile &tile, const int x, const int y) {
        const char curr = info[x*size + y];
        int v = curr - 'a';
        tile = Tile(Coord{x,y}, static_cast<Number>(v), size);
    });
}

Coord Board::getZero() const {
    Coord found{-1, -1};
    iterate(tiles, size, [&](const Tile &tile, int x, int y) {
        if (tile.getType() == Type::blank) {
            found = {x, y};
        }
    });
    return found;
}

std::vector<Board> Board::neighbors() const {
    std::vector<Board> neighbors;
    const Coord zero = getZero();

    offSet(tiles, size, zero, [&](const Tile &neighbor, const Coord& newPos) {
        Board newBoard(*this);

        std::swap(newBoard.tiles[zero.x][zero.y], newBoard.tiles[newPos.x][newPos.y]);

        newBoard.tiles[zero.x][zero.y].setLocation({zero.x, zero.y});
        newBoard.tiles[newPos.x][newPos.y].setLocation({newPos.x, newPos.y});
        neighbors.emplace_back(newBoard);
    });
    //print(neighbors);

    return neighbors;
}

bool Board::isGoal(const std::string& solvedString) const {
    return toString() == solvedString;
}

std::ostream & operator<<(std::ostream &os, const Board &board) {
    os << board.toString();
    return os;
}

void Board::swapThese(const Coord &lhs, const Coord &rhs) {
    std::swap(tiles[lhs.x][lhs.y], tiles[rhs.x][rhs.y]);
    tiles[lhs.x][lhs.y].setLocation({lhs.x, lhs.y});
    tiles[rhs.x][rhs.y].setLocation({rhs.x, rhs.y});
}

const std::vector<std::vector<Tile>> & Board::getTiles() const {
    return tiles;
}

int Board::getSize() const {
    return size;
}



//custom hueristic,,, works by adding 2 moves per linear conflict as there will be at least 2 more moves manhat doesnt account for each conflict
int Board::manHatConflicts() const {
    const int man = manHat();
    int conflicts = 0;

    for(int row = 0; row < size; row++) {
        std::vector<const Tile*> rowCons;
        for(int col = 0; col < size; col++) {
            if(!tiles[row][col].isBlank() && tiles[row][col].getSolve().y == row) {
                rowCons.push_back(&tiles[row][col]);
            }
        }
        for (int i = 0; i < rowCons.size(); ++i) {
            for (int j = i + 1; j < rowCons.size(); ++j) {
                if ( rowCons[i]->getSolve().x > rowCons[j]->getSolve().x )
                    ++conflicts;
            }
        }
    }

    for (int col = 0; col < size; ++col) {
        std::vector<const Tile*> colCons;
        for (int row = 0; row < size; ++row) {
            if (!tiles[row][col].isBlank() && tiles[row][col].getSolve().x == col)
                colCons.push_back(&tiles[row][col]);
        }
        for (int i = 0; i < colCons.size(); ++i) {
            for (int j = i + 1; j < colCons.size(); ++j) {
                if (colCons[i]->getSolve().y > colCons[j]->getSolve().y)
                    ++conflicts;
            }
        }
    }

    return 2*conflicts + man;
}

