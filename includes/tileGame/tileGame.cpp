//
// Created by Michael Betker on 5/25/25.
//

#include "tileGame.h"

tileGame::tileGame(const std::string &start, const std::string &key, const int &size, const sf::Vector2f& window) : Application(
        sf::VideoMode(sf::Vector2u(window), 32), "TileGame", *this),
    tileSolver(start, key, size), board(size, start), dummyBoard(board), window(window), rects(0), currentStep(0) {
    path = tileSolver.solveBoard();
    if (!texture.loadFromFile("includes/tileGame/minesweep_cut.png")) {
        std::cerr << "failed to load texture\n";
    } else {
        rects = ml::TextureSlicer::getImageRects(texture,11, 12);
    }
}

void tileGame::initialization() {
    dummyBoard.init(board);

    iterate(dummyBoard.tiles, dummyBoard.size, [&](dummyTile &tile, const int x, const int y) {
        addComponent(tile);
    });

    setAllPositions();

    currentStep = 0;

}

void tileGame::registerEvents() {

}

void tileGame::fireUpdateEvents() {
    if (currentStep < path.size()) {
        const Move& m = path[currentStep];

        dummyBoard.swapThese(m.here, m.toHere);

        auto pixA = coordToPixels(m.here);
        auto pixB = coordToPixels(m.toHere);
        dummyBoard.tiles[m.here.x][m.here.y].setPosition(pixA);
        dummyBoard.tiles[m.toHere.x][m.toHere.y].setPosition(pixB);

        ++currentStep;
        sf::sleep(sf::seconds(0.1f));
    }
}


void tileGame::fireAll() const {
}

void tileGame::setAllPositions() {
    float tileW = window.x  / dummyBoard.size;
    float tileH = window.y / dummyBoard.size;

    for (int row = 0; row < dummyBoard.size; ++row) {
        for (int col = 0; col < dummyBoard.size; ++col) {
            auto &dt = dummyBoard.tiles[row][col];

            dt.setPosition({ col * tileW, row * tileH });

            dt.setSize({ tileW, tileH });

            if (dt.num == Number::zero) {
                dt.setFillColor(sf::Color::White);
                dt.setTexture(&texture);
                dt.setTextureRect(rects.getIntRect(0, 1));
            } else {
                dt.setFillColor( sf::Color::White);
                dt.setTexture(&texture);
                if (dt.num == Number::fifteen) {
                    dt.setTextureRect(rects.getIntRect(2, 2));
                }
                else if (dt.num > 12) {
                    dt.setTextureRect(rects.getIntRect(1, dt.num - col));
                }else {
                    dt.setTextureRect(rects.getIntRect(1, dt.num - 1));
                }
            }
        }
    }
}


void tileGame::updateAllPositions() {
}

sf::Vector2f tileGame::coordToPixels(const Coord& c) const {
    const float tileW = window.x  / static_cast<float>(dummyBoard.size);
    const float tileH = window.y / static_cast<float>(dummyBoard.size);
    return { c.y * tileW, c.x * tileH };
}

int tileGame::getMovesSize() const {
    return path.size();
}
