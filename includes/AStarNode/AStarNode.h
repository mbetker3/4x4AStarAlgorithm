//
// Created by Michael Betker on 5/24/25.
//

#ifndef AStarNode_h
#define AStarNode_h

#include "../board/Board.h"

struct AStarNode {
    Board board;
    int gScore;

    explicit AStarNode(const Board& brd, const int& g = 0) : board(brd), gScore(g) {
    }

    [[nodiscard]] int fScore() const {
        return gScore + static_cast<int>(1.5 * board.getStepsFromSolve());
    }

    bool operator<(const AStarNode& rhs) const {
        if(fScore() != rhs.fScore())
            return fScore() > rhs.fScore();

        return board.getStepsFromSolve() > rhs.board.getStepsFromSolve();
    }

};

#endif

