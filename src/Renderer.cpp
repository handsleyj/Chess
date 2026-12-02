#include "..\include\Renderer.h"
#include "..\include\Game.h"

Renderer::Renderer(unsigned int windowSize)
    : window(sf::VideoMode({windowSize, windowSize}), "Chess"),
      bgColour(78, 135, 83),
      lightSquareColour(200, 200, 200),
      darkSquareColour(20, 20, 20)
{
    /* Load SQUARES .pngs ------------------------------------------------ */
    if (!whiteSquareTexture.loadFromFile("assets/white/square.png")) {
        throw std::runtime_error("Failed to load assets/white/square.png");
    }

    if(!blackSquareTexture.loadFromFile("assets/black/square.png")) {
        throw std::runtime_error("Failed to load assets/black/sqaure.png");
    }

    /* Load PAWNS .pngs ------------------------------------------------ */
    if (!whitePawnTexture.loadFromFile("assets/white/pawn.png")) {
        throw std::runtime_error("Failed to load assets/white/pawn.png");
    }

    if (!blackPawnTexture.loadFromFile("assets/black/pawn.png")) {
        throw std::runtime_error("Failed to load assets/black/pawn.png");
    }

    /* Load ROOKS .pngs ------------------------------------------------ */
    if (!whiteRookTexture.loadFromFile("assets/white/rook.png")) {
        throw std::runtime_error("Failed to load assets/white/rook.png");
    }

    if (!blackRookTexture.loadFromFile("assets/black/rook.png")) {
        throw std::runtime_error("Failed to load assets/black/rook.png");
    }

    /* Load KNIGHTS .pngs ------------------------------------------------ */
    if (!whiteKnightTexture.loadFromFile("assets/white/knight.png")) {
        throw std::runtime_error("Failed to load assets/white/knight.png");
    }

    if (!blackKnightTexture.loadFromFile("assets/black/knight.png")) {
        throw std::runtime_error("Failed to load assets/black/knight.png");
    }

    /* Load BISHOPS .pngs ------------------------------------------------ */
    if (!whiteBishopTexture.loadFromFile("assets/white/bishop.png")) {
        throw std::runtime_error("Failed to load assets/white/bishop.png");
    }

    if (!blackBishopTexture.loadFromFile("assets/black/bishop.png")) {
        throw std::runtime_error("Failed to load assets/black/bishop.png");
    }

    /* Load QUEENS .pngs ------------------------------------------------ */
    if (!whiteQueenTexture.loadFromFile("assets/white/queen.png")) {
        throw std::runtime_error("Failed to load assets/white/bishop.png");
    }

    if (!blackQueenTexture.loadFromFile("assets/black/queen.png")) {
        throw std::runtime_error("Failed to load assets/black/queen.png");
    }

    /* Load KINGS .pngs ------------------------------------------------ */
    if (!whiteKingTexture.loadFromFile("assets/white/king.png")) {
        throw std::runtime_error("Failed to load assets/white/king.png");
    }

    if (!blackKingTexture.loadFromFile("assets/black/king.png")) {
        throw std::runtime_error("Failed to load assets/black/king.png");
    }
}

void Renderer::run(Game &game) {
    this->window.setVerticalSyncEnabled(true);

    while (this->window.isOpen()) {
        while (const std::optional event = this->window.pollEvent()) {
            /* If the window is closed, exit the program */
            if (event->is<sf::Event::Closed>()) {
                this->window.close();
            }

            /* If the mouse is pressed */
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2i mousePosition = sf::Mouse::getPosition(this->window);

                    Coordinate mouseCoordinate = this->screenToBoard(mousePosition);

                    Piece *pieceToMove = game.getBoard().getPieceFromCoordinate(mouseCoordinate);

                    if (pieceToMove != nullptr) {
                        this->draggedPiece = pieceToMove;
                        this->draggedFrom = mouseCoordinate;
                        this->dragPosition = {
                            static_cast<float>(mousePosition.x),
                            static_cast<float>(mousePosition.y)
                        };
                    }
                }
            }

            /* If the mouse is released */
            if (const auto *mouseReleased = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (
                    mouseReleased->button == sf::Mouse::Button::Left && 
                    this->draggedPiece != nullptr
                ) {
                    sf::Vector2i mousePosition = sf::Mouse::getPosition(this->window);
                    Coordinate dest = this->screenToBoard(mousePosition);

                    game.makeMove(this->draggedFrom, dest);

                    this->draggedPiece = nullptr;
                }
            }

            /* If the window is resized, reposition visual elements */
            if (event->is<sf::Event::Resized>()) {
                const auto &resized = event->getIf<sf::Event::Resized>();
                sf::View view {
                    sf::FloatRect(
                        {0.0f, 0.0f},
                        {
                            static_cast<float>(resized->size.x),
                            static_cast<float>(resized->size.y)
                        }
                    )
                };

                this->window.setView(view);
            }
        }

        this->window.clear(this->bgColour);
        this->drawBoard();

        if (
            this->draggedPiece != nullptr &&
            sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)
        ) {
            sf::Vector2i mousePosition = sf::Mouse::getPosition(this->window);
            this->dragPosition = {
                static_cast<float>(mousePosition.x),
                static_cast<float>(mousePosition.y)
            };
        }

        this->drawPieces(game.getBoard());
        this->window.display();
    }
} 

void Renderer::drawBoard() {
    sf::RectangleShape square;
    square.setSize({SQUARE_SIZE, SQUARE_SIZE});

    for (int row = 0; row < BOARD_DIMENSION; row++) {
        for (int col = 0; col < BOARD_DIMENSION; col++) {
            sf::Texture texture;
            if ((row + col) % 2 == 0) {
                square.setTexture(&this->whiteSquareTexture);
            }
            else {
                square.setTexture(&this->blackSquareTexture);
            }

            square.setPosition(this->boardToScreen(row, col));

            this->window.draw(square);
        }
    }
}

void Renderer::drawPieces(Board &board) {
    for (int row = 0; row < BOARD_DIMENSION; row++) {
        for (int col = 0; col < BOARD_DIMENSION; col++) {
            Piece *pieceToDraw = board.getPieceFromCoordinate({row, col});

            if (pieceToDraw == nullptr) {
                continue;
            }

            if (pieceToDraw == this->draggedPiece) {
                continue;
            }

            switch (pieceToDraw->getType()) {
                case PieceType::PAWN: {
                    sf::Sprite pawn(
                        (pieceToDraw->getColour() == PieceColour::WHITE) ? this->whitePawnTexture : this->blackPawnTexture
                    );
                    pawn.setPosition(this->boardToScreen(row, col));
                    this->window.draw(pawn);
                    break;
                }
                case PieceType::ROOK: {
                    sf::Sprite rook(
                        (pieceToDraw->getColour() == PieceColour::WHITE) ? this->whiteRookTexture : this->blackRookTexture
                    );
                    rook.setPosition(this->boardToScreen(row, col));
                    this->window.draw(rook);
                    break;
                }
                case PieceType::KNIGHT: {
                    sf::Sprite knight(
                        (pieceToDraw->getColour() == PieceColour::WHITE) ? this->whiteKnightTexture : this->blackKnightTexture
                    );
                    knight.setPosition(this->boardToScreen(row, col));
                    this->window.draw(knight);
                    break;
                }
                case PieceType::BISHOP: {
                    sf::Sprite bishop(
                        (pieceToDraw->getColour() == PieceColour::WHITE) ? this->whiteBishopTexture : this->blackBishopTexture
                    );
                    bishop.setPosition(this->boardToScreen(row, col));
                    this->window.draw(bishop);
                    break;
                }
                case PieceType::QUEEN: {
                    sf::Sprite queen(
                        (pieceToDraw->getColour() == PieceColour::WHITE) ? this->whiteQueenTexture : this->blackQueenTexture
                    );
                    queen.setPosition(this->boardToScreen(row, col));
                    this->window.draw(queen);
                    break;
                }
                case PieceType::KING: {
                    sf::Sprite king (
                        (pieceToDraw->getColour() == PieceColour::WHITE) ? this->whiteKingTexture : this->blackKingTexture
                    );
                    king.setPosition(this->boardToScreen(row, col));
                    this->window.draw(king);
                    break;
                }
                default:
                    break;
            }
        }
    }

    /* Draw dragged piece */
    if (this->draggedPiece != nullptr) {
        switch (this->draggedPiece->getType()) {
            case PieceType::PAWN: {
                sf::Sprite pawn(
                    (this->draggedPiece->getColour() == PieceColour::WHITE) ? this->whitePawnTexture : this->blackPawnTexture
                );
                /* Centre the sprite on the mouse, rather than aligning the top left corner with the mouse*/
                pawn.setOrigin(pawn.getLocalBounds().size / 2.0f);
                pawn.setPosition(this->dragPosition);
                this->window.draw(pawn);
                break;
            }
            case PieceType::ROOK: {
                sf::Sprite rook(
                    (this->draggedPiece->getColour() == PieceColour::WHITE) ? this->whiteRookTexture : this->blackRookTexture
                );
                rook.setOrigin(rook.getLocalBounds().size / 2.0f);
                rook.setPosition(this->dragPosition);
                this->window.draw(rook);
                break;
            }
            case PieceType::KNIGHT: {
                sf::Sprite knight(
                    (this->draggedPiece->getColour() == PieceColour::WHITE) ? this->whiteKnightTexture : this->blackKnightTexture
                );
                knight.setOrigin(knight.getLocalBounds().size / 2.0f);
                knight.setPosition(this->dragPosition);
                this->window.draw(knight);
                break;
            }
            case PieceType::BISHOP: {
                sf::Sprite bishop(
                    (this->draggedPiece->getColour() == PieceColour::WHITE) ? this->whiteBishopTexture : this->blackBishopTexture
                );
                bishop.setOrigin(bishop.getLocalBounds().size / 2.0f);
                bishop.setPosition(this->dragPosition);
                this->window.draw(bishop);
                break;
            }
            case PieceType::QUEEN: {
                sf::Sprite queen(
                    (this->draggedPiece->getColour() == PieceColour::WHITE) ? this->whiteQueenTexture : this->blackQueenTexture
                );
                queen.setOrigin(queen.getLocalBounds().size / 2.0f);
                queen.setPosition(this->dragPosition);
                this->window.draw(queen);
                break;
            }
            case PieceType::KING: {
                sf::Sprite king (
                    (this->draggedPiece->getColour() == PieceColour::WHITE) ? this->whiteKingTexture : this->blackKingTexture
                );
                king.setOrigin(king.getLocalBounds().size / 2.0f);
                king.setPosition(this->dragPosition);
                this->window.draw(king);
                break;
            }
            default:
                break;
        }
    }
}

/* Converts coordinate on board to position on screen */
sf::Vector2f Renderer::boardToScreen(int row, int col) const {
    float xPadding = (this->window.getSize().x - (BOARD_DIMENSION * SQUARE_SIZE)) / 2.0f;
    float yPadding = (this->window.getSize().y - (BOARD_DIMENSION * SQUARE_SIZE)) / 2.0f;
    
    return {
        xPadding + (col * SQUARE_SIZE),
        yPadding + (row * SQUARE_SIZE)
    };
}

/* Converts position in screen space to board coordinate */
Coordinate Renderer::screenToBoard(sf::Vector2i position) const {
    float xPadding = (this->window.getSize().x - (BOARD_DIMENSION * SQUARE_SIZE)) / 2.0f;
    float yPadding = (this->window.getSize().y - (BOARD_DIMENSION * SQUARE_SIZE)) / 2.0f;

    int col = static_cast<int>((position.x - xPadding) / SQUARE_SIZE);
    int row = static_cast<int>((position.y - yPadding) / SQUARE_SIZE);

    return {row, col};
}