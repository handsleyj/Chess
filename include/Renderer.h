#pragma once

#include "Board.h"
#include <SFML/Graphics.hpp>

class Game;

#define BOARD_SIZE 640.0f
#define BOARD_DIMENSION 8
#define SQUARE_SIZE (BOARD_SIZE / BOARD_DIMENSION)

class Renderer {
public:
    Renderer(unsigned int windowSize = 800);
    void run(Game &game);
    void drawBoard();
    void drawPieces(Board &board);
    sf::Vector2f boardToScreen(int row, int col) const;
    Coordinate screenToBoard(sf::Vector2i position) const;

private:
    sf::RenderWindow window;
    sf::Color bgColour;
    sf::Color lightSquareColour;
    sf::Color darkSquareColour;

    sf::Texture whiteSquareTexture;
    sf::Texture blackSquareTexture;

    sf::Texture whitePawnTexture;
    sf::Texture blackPawnTexture;

    sf::Texture whiteRookTexture;
    sf::Texture blackRookTexture;

    sf::Texture whiteKnightTexture;
    sf::Texture blackKnightTexture;

    sf::Texture whiteBishopTexture;
    sf::Texture blackBishopTexture;

    sf::Texture whiteQueenTexture;
    sf::Texture blackQueenTexture;

    sf::Texture whiteKingTexture;
    sf::Texture blackKingTexture;

    Piece *draggedPiece = nullptr;
    Coordinate draggedFrom;
    sf::Vector2f dragPosition;
};