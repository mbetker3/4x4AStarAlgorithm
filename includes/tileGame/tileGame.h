//
// Created by Michael Betker on 5/25/25.
//

#ifndef TILEGAME_H
#define TILEGAME_H

#include <Malena/common.hpp>
#include "../AStar/AStar.h"
#include "../dummyBoard/dummyBoard.h"
#include "Malena/Utilities/ImageRects.h"
#include "Malena/Utilities/TextureSlicer.h"


class tileGame : public ml::Application{
public:
    tileGame(const std::string &start, const std::string &key, const int &size, const sf::Vector2f &window);

    void initialization() override;
    void registerEvents() override;
    void fireUpdateEvents() override;

    void fireAll() const;

    void setAllPositions();
    void updateAllPositions();

    sf::Vector2f coordToPixels(const Coord& c) const;

    int getMovesSize() const;

private:
    AStar tileSolver;
    std::vector<Move> path;
    Board board;
    dummyBoard dummyBoard;
    sf::Vector2f window;
    sf::Texture texture;
    ml::ImageRects rects;
    int currentStep;
};

#endif



