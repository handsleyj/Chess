#include "../include/Game.h"
#include "../include/Coordinate.h"
#include <iostream>

Game::Game() 
    : renderer(800),
      currentTurn(Turn::WHITE)
{
}

/* Run the main gameplay loop */
void Game::run() {
    renderer.run(*this);
}

Turn Game::getCurrentTurn() {
    return this->currentTurn;
}

/* Flip the turn to the opposite player */
void Game::changeTurn() {
    this->currentTurn = (this->currentTurn == Turn::WHITE) ? Turn::BLACK : Turn::WHITE;
}

bool Game::makeMove(Coordinate start, Coordinate end) {
    Piece *piece = board.getPieceFromCoordinate(start);
    
    if (piece == nullptr) {
        return false;
    }
    
    /* Check if selected piece belongs to current player */
    if ((piece->getColour() == PieceColour::WHITE && this->currentTurn != Turn::WHITE) || 
    (piece->getColour() == PieceColour::BLACK && this->currentTurn != Turn::BLACK)) 
    {
        return false;
    }
    
    /* Attempt to move the piece */
    if (!board.movePiece(start, end)) {
        return false;
    }
    
    this->changeTurn();
    
    PieceColour opponentColour = (this->currentTurn == Turn::WHITE) ? PieceColour::WHITE : PieceColour::BLACK;
    if (board.isInCheck(opponentColour)) {
        std::cout << "CHECK\n";
    
        if (board.isCheckmate(opponentColour)) {
            std::cout << "CHECKMATE\n";
        }
    }
    
    if (board.isStalemate(opponentColour)) {
        std::cout << "STALEMATE\n";
    }

    return true;
}

Board &Game::getBoard() {
    return this->board;
}