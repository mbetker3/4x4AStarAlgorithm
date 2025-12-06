#include <iostream>
#include "includes/tileGame/tileGame.h"

int main()
{
    /*
    AStar solver("867254301", "123456780", 3);

    const Board b(3, "867254301");
    b.neighbors();
    std::cout << b.getStepsFromSolve() << __LINE__ << std::endl;

    const std::vector<Move> vec = solver.solveBoard();
    std::cout << vec.size() << " " << __LINE__ << std::endl;
    print(vec);
    std::cout << __LINE__ << std::endl;*/

    tileGame t("jmfkglpchodibnea", "bcdefghijklmnopa", 4, sf::Vector2f(800, 800));

    //867254301, 486132570, jmfkglpchodibnea, bcdefghijklmnopa, ighcfedab,bcdefghia

    //1 2 3
    //4 5 6
    //0 8 7

    std::cout << t.getMovesSize() << std::endl;
    t.run();


    return 0;
}
