#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

// Размеры окна и клеток
const int WINDOW_SIZE = 800;
const int BOARD_SIZE = 8;
const int CELL_SIZE = WINDOW_SIZE / BOARD_SIZE;

// Перечисление для типов фигур
enum class PieceType {
    NONE = -1,
    PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING,
    COUNT
};

// Цвет фигуры
enum class PieceColor {
    WHITE, BLACK
};

// Структура для представления фигуры
struct ChessPiece {
    PieceType type;
    PieceColor color;
    sf::Sprite sprite;
    int boardX, boardY;
};

class ChessBoard {
private:
    sf::RenderWindow window;
    sf::Texture piecesTexture;
    std::vector<ChessPiece> pieces;
    sf::RectangleShape boardCells[BOARD_SIZE][BOARD_SIZE];
    
public:
    ChessBoard() : window(sf::VideoMode(WINDOW_SIZE, WINDOW_SIZE), "Chess Board") {
        initializeBoard();
        loadTextures();
        setupPieces();
    }
    
    void run() {
        while (window.isOpen()) {
            handleEvents();
            render();
        }
    }
    
private:
    void initializeBoard() {
        // Создание клеток доски
        for (int y = 0; y < BOARD_SIZE; ++y) {
            for (int x = 0; x < BOARD_SIZE; ++x) {
                boardCells[x][y].setSize(sf::Vector2f(CELL_SIZE, CELL_SIZE));
                boardCells[x][y].setPosition(x * CELL_SIZE, y * CELL_SIZE);
                
                // Чередование цветов клеток
                if ((x + y) % 2 == 0) {
                    boardCells[x][y].setFillColor(sf::Color(240, 217, 181)); // Светлые
                } else {
                    boardCells[x][y].setFillColor(sf::Color(181, 136, 99));  // Темные
                }
            }
        }
    }
    
    void loadTextures() {
        // Загрузка текстуры с фигурами
        if (!piecesTexture.loadFromFile("chess_pieces.png")) {
            // Если файл не найден, создаем простую текстуру для демонстрации
            createFallbackTexture();
        }
    }
    
    void createFallbackTexture() {
        // Создание простой текстуры для демонстрации
        piecesTexture.create(360, 120);
        
        // В реальном проекте здесь должна быть загружена настоящая текстура с фигурами
        // Пример расположения фигур в спрайт-листе (6 фигур × 2 цвета):
        // Порядок: Pawn, Rook, Knight, Bishop, Queen, King
        // Сначала белые, потом черные
    }
    
    void setupPieces() {
        // Очистка предыдущих фигур
        pieces.clear();
        
        // Расстановка пешек
        for (int x = 0; x < BOARD_SIZE; ++x) {
            addPiece(PieceType::PAWN, PieceColor::BLACK, x, 1);
            addPiece(PieceType::PAWN, PieceColor::WHITE, x, 6);
        }
        
        // Расстановка фигур в начальной позиции
        std::vector<PieceType> backRow = {
            PieceType::ROOK, PieceType::KNIGHT, PieceType::BISHOP, PieceType::QUEEN,
            PieceType::KING, PieceType::BISHOP, PieceType::KNIGHT, PieceType::ROOK
        };
        
        for (int x = 0; x < BOARD_SIZE; ++x) {
            addPiece(backRow[x], PieceColor::BLACK, x, 0);
            addPiece(backRow[x], PieceColor::WHITE, x, 7);
        }
    }
    
    void addPiece(PieceType type, PieceColor color, int boardX, int boardY) {
        ChessPiece piece;
        piece.type = type;
        piece.color = color;
        piece.boardX = boardX;
        piece.boardY = boardY;
        
        // Создание спрайта
        piece.sprite.setTexture(piecesTexture);
        
        // Расчет текстуры в спрайт-листе
        // Предполагаем, что текстура имеет размер 360x120 (6 фигур × 2 цвета)
        int textureX = static_cast<int>(type) * 60; // 360 / 6 = 60
        int textureY = (color == PieceColor::WHITE) ? 0 : 60; // 120 / 2 = 60
        
        piece.sprite.setTextureRect(sf::IntRect(textureX, textureY, 60, 60));
        
        // Масштабирование под размер клетки
        float scale = static_cast<float>(CELL_SIZE) / 60.0f;
        piece.sprite.setScale(scale, scale);
        
        // Позиционирование на доске
        piece.sprite.setPosition(boardX * CELL_SIZE, boardY * CELL_SIZE);
        
        pieces.push_back(piece);
    }
    
    void handleEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            // Обработка кликов для перемещения фигур
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    handleMouseClick(event.mouseButton.x, event.mouseButton.y);
                }
            }
            
            // Перезапуск игры по нажатию R
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::R) {
                    setupPieces();
                }
            }
        }
    }
    
    void handleMouseClick(int mouseX, int mouseY) {
        // Преобразование координат мыши в координаты доски
        int boardX = mouseX / CELL_SIZE;
        int boardY = mouseY / CELL_SIZE;
        
        // Поиск фигуры в указанной клетке
        for (auto& piece : pieces) {
            if (piece.boardX == boardX && piece.boardY == boardY) {
                // Просто выводим информацию о фигуре (в реальной игре здесь была бы логика перемещения)
                std::string pieceNames[] = {"Pawn", "Rook", "Knight", "Bishop", "Queen", "King"};
                std::string colorNames[] = {"White", "Black"};
                
                std::cout << "Clicked on: " << colorNames[static_cast<int>(piece.color)] 
                          << " " << pieceNames[static_cast<int>(piece.type)] 
                          << " at (" << boardX << ", " << boardY << ")" << std::endl;
                break;
            }
        }
    }
    
    void render() {
        window.clear();
        
        // Отрисовка доски
        for (int y = 0; y < BOARD_SIZE; ++y) {
            for (int x = 0; x < BOARD_SIZE; ++x) {
                window.draw(boardCells[x][y]);
            }
        }
        
        // Отрисовка фигур
        for (const auto& piece : pieces) {
            window.draw(piece.sprite);
        }
        
        window.display();
    }
};

int main() {
    ChessBoard chessBoard;
    chessBoard.run();
    return 0;
}