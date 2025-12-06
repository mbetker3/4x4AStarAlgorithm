cmake_minimum_required(VERSION 3.29)
project(Bartholomew)

include(FetchContent)
FetchContent_Declare(
        malena
        GIT_REPOSITORY https://github.com/daversmith/Malena.git
        GIT_TAG v0.2.5
)
FetchContent_MakeAvailable(malena)

add_executable(${PROJECT_NAME}
        main.cpp
        includes/Tiles/Tile.cpp
        includes/Tiles/Tile.h
        includes/helpers/helpers.h
        includes/board/Board.h
        includes/board/Board.cpp
        includes/AStarNode/AStarNode.h
        includes/AStar/AStar.cpp
        includes/AStar/AStar.h
        includes/tileGame/tileGame.cpp
        includes/tileGame/tileGame.h
        includes/dummyBoard/dummyBoard.cpp
        includes/dummyBoard/dummyBoard.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE Malena::Malena)
