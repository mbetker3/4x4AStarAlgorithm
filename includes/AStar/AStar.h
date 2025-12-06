//
// Created by Michael Betker on 5/25/25.
//
#ifndef ASTAR_H
#define ASTAR_H

#include <unordered_set>
#include <unordered_map>
#include <queue>
#include "../AStarNode/AStarNode.h"

class AStar {
public:
    AStar(std::string start, std::string key, int size);
    std::vector<Move> solveBoard();

private:
    std::priority_queue<AStarNode> nodeList;
    std::unordered_set<std::string> visited;
    std::unordered_map<std::string, int> gScores;
    std::unordered_map<std::string, std::string> reconstruct;
    std::unordered_map<std::string, Move> moveRecord;
    std::string start, key, goalKey;
    int size;

    std::vector<Move> reconstructPath();
};


#endif



