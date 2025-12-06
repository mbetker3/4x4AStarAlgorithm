//
// Created by Michael Betker on 5/25/25.
//

#include "AStar.h"

AStar::AStar(std::string  start, std::string  key, const int size) : start(std::move(start)), key(std::move(key)), size(size) {
}

std::vector<Move> AStar::solveBoard() {
    reconstruct.clear();
    gScores.clear();
    visited.clear();
    moveRecord.clear();
    nodeList = std::priority_queue<AStarNode>();

    Board startBoard(size, start);

    nodeList.emplace(startBoard);

    gScores[start] = 0;

    while (!nodeList.empty()) {
        AStarNode currNode = nodeList.top();
        nodeList.pop();
        std::string currKey = currNode.board.toString();

        if(visited.count(currKey)) {continue;}
        if(currNode.board.isGoal(key)) {goalKey = currKey; break;}

        visited.insert(currKey);
        std::vector<Board> neighbors = currNode.board.neighbors();
        const Coord fromZero = currNode.board.getZero();

        for(const auto& nextBoard: neighbors) {
            const Coord toZero = nextBoard.getZero();
            const std::string neighborKey = nextBoard.toString();
            const int tempG = currNode.gScore + 1;

            if (visited.count(neighborKey))
                continue;

            if (!gScores.count(neighborKey) || tempG < gScores[neighborKey]) {
                gScores[neighborKey] = tempG;
                reconstruct[neighborKey] = currKey;
                moveRecord[neighborKey] = Move{fromZero, toZero};
                nodeList.emplace(nextBoard, tempG);
            }
        }

    }
    return reconstructPath();
}

std::vector<Move> AStar::reconstructPath() {
    std::vector<Move> path;
    std::string curr = goalKey;

    while(curr != start) {
        path.emplace_back(moveRecord[curr]);
        curr = reconstruct[curr];
    }

    reverse(path.begin(), path.end());
    return path;
}
