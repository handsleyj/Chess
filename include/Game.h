#pragma once

#include "Board.h"
#include "Renderer.h"

enum class Turn {
    WHITE, 
    BLACK
};

class Game {
public:
    Game();
    void run();
    Turn getCurrentTurn();
    void changeTurn();
    bool makeMove(Coordinate start, Coordinate end);
    Board &getBoard();

private:
    Board board;
    Turn currentTurn;
    Renderer renderer;
};