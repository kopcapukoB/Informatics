#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <limits>
#include <algorithm>
#include <array>

using namespace std;

const int BOARD_SIZE = 8;
const char EMPTY = '.';
const char BLACK = 'B';
const char WHITE = 'W';

class ReversiAI {
private:
    vector<vector<char>> board;
    char humanPlayer;
    char aiPlayer;
    int searchDepth;

public:
    ReversiAI() {
        initializeBoard();
        searchDepth = 3;
    }

    void initializeBoard() {
        board.resize(BOARD_SIZE, vector<char>(BOARD_SIZE, EMPTY));
        board[3][3] = WHITE;
        board[3][4] = BLACK;
        board[4][3] = BLACK;
        board[4][4] = WHITE;
    }

    void setPlayers(char human, char ai) {
        humanPlayer = human;
        aiPlayer = ai;
    }

    void setSearchDepth(int depth) {
        searchDepth = max(1, min(5, depth));
    }

    vector<vector<char>> getBoard() const {
        return board;
    }

    bool isValidMove(int row, int col, char player) {
        if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != EMPTY) {
            return false;
        }

        char opponent = (player == BLACK) ? WHITE : BLACK;
        bool valid = false;

        int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1},
                               {0, -1},           {0, 1},
                               {1, -1},  {1, 0},  {1, 1}};

        for (auto& dir : directions) {
            int dr = dir[0], dc = dir[1];
            int r = row + dr, c = col + dc;
            bool foundOpponent = false;

            while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE && board[r][c] == opponent) {
                foundOpponent = true;
                r += dr;
                c += dc;
            }

            if (foundOpponent && r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE && board[r][c] == player) {
                valid = true;
                break;
            }
        }

        return valid;
    }

    vector<pair<int, int>> getValidMoves(char player) {
        vector<pair<int, int>> moves;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (isValidMove(i, j, player)) {
                    moves.push_back({i, j});
                }
            }
        }
        return moves;
    }

    void makeMove(int row, int col, char player) {
        if (!isValidMove(row, col, player)) {
            return;
        }

        char opponent = (player == BLACK) ? WHITE : BLACK;
        board[row][col] = player;

        int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1},
                               {0, -1},           {0, 1},
                               {1, -1},  {1, 0},  {1, 1}};

        for (auto& dir : directions) {
            int dr = dir[0], dc = dir[1];
            int r = row + dr, c = col + dc;
            vector<pair<int, int>> toFlip;

            while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE && board[r][c] == opponent) {
                toFlip.push_back({r, c});
                r += dr;
                c += dc;
            }

            if (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE && board[r][c] == player) {
                for (auto& pos : toFlip) {
                    board[pos.first][pos.second] = player;
                }
            }
        }
    }

    int evaluateBoard() {
        int aiScore = 0, humanScore = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == aiPlayer) aiScore++;
                else if (board[i][j] == humanPlayer) humanScore++;
            }
        }
        return aiScore - humanScore;
    }

    int minimax(int depth, int alpha, int beta, bool maximizingPlayer) {
        if (depth == 0) {
            return evaluateBoard();
        }

        char currentPlayer = maximizingPlayer ? aiPlayer : humanPlayer;
        vector<pair<int, int>> moves = getValidMoves(currentPlayer);

        if (moves.empty()) {
            return minimax(depth - 1, alpha, beta, !maximizingPlayer);
        }

        if (maximizingPlayer) {
            int maxEval = numeric_limits<int>::min();
            for (auto& move : moves) {
                vector<vector<char>> tempBoard = board;
                makeMove(move.first, move.second, aiPlayer);
                int eval = minimax(depth - 1, alpha, beta, false);
                board = tempBoard;
                maxEval = max(maxEval, eval);
                alpha = max(alpha, eval);
                if (beta <= alpha) break;
            }
            return maxEval;
        } else {
            int minEval = numeric_limits<int>::max();
            for (auto& move : moves) {
                vector<vector<char>> tempBoard = board;
                makeMove(move.first, move.second, humanPlayer);
                int eval = minimax(depth - 1, alpha, beta, true);
                board = tempBoard;
                minEval = min(minEval, eval);
                beta = min(beta, eval);
                if (beta <= alpha) break;
            }
            return minEval;
        }
    }

    pair<int, int> findBestMove() {
        vector<pair<int, int>> moves = getValidMoves(aiPlayer);
        if (moves.empty()) return {-1, -1};
        
        int bestValue = numeric_limits<int>::min();
        pair<int, int> bestMove = moves[0];
        
        for (auto& move : moves) {
            vector<vector<char>> tempBoard = board;
            makeMove(move.first, move.second, aiPlayer);
            int moveValue = minimax(searchDepth - 1, numeric_limits<int>::min(), 
                                  numeric_limits<int>::max(), false);
            board = tempBoard;
            
            if (moveValue > bestValue) {
                bestValue = moveValue;
                bestMove = move;
            }
        }
        
        return bestMove;
    }

    void makeAIMove() {
        pair<int, int> bestMove = findBestMove();
        if (bestMove.first != -1) {
            makeMove(bestMove.first, bestMove.second, aiPlayer);
        }
    }

    void countPieces(int& blackCount, int& whiteCount) {
        blackCount = 0;
        whiteCount = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == BLACK) blackCount++;
                else if (board[i][j] == WHITE) whiteCount++;
            }
        }
    }

    bool isGameOver() {
        vector<pair<int, int>> blackMoves = getValidMoves(BLACK);
        vector<pair<int, int>> whiteMoves = getValidMoves(WHITE);
        return blackMoves.empty() && whiteMoves.empty();
    }
};

class ReversiGame {
private:
    sf::RenderWindow window;
    
    // Textures and sprites
    sf::Texture boardTexture;
    sf::Texture blackPieceTexture;
    sf::Texture whitePieceTexture;
    
    sf::Sprite boardSprite;
    
    // Game logic
    ReversiAI ai;
    char currentPlayer;
    char humanPlayer;
    char aiPlayer;
    bool gameOver;
    
    // Sizes
    float cellSize;
    const int boardSize = 8;

    // Font for text
    sf::Font font;
    sf::Text statusText;
    sf::Text resultText;

    // Side selection
    bool sideChosen;
    sf::Text sideText;
    sf::RectangleShape blackButton;
    sf::RectangleShape whiteButton;

public:
    ReversiGame() : window(sf::VideoMode(800, 900), "Reversi") {
        initializeGame();
    }

    void initializeGame() {
        // Load sprites
        loadTextures();
        
        // Setup players
        humanPlayer = BLACK;
        aiPlayer = WHITE;
        currentPlayer = BLACK;
        gameOver = false;
        sideChosen = false;
        
        ai.setPlayers(humanPlayer, aiPlayer);
        ai.setSearchDepth(3);
        
        // Scaling
        scaleBoard();
        
        // Create font
        
        // Setup text
        setupUI();
        
        updateStatusText();
    }

    void loadTextures() {
        // Load your sprites
        boardTexture.loadFromFile("blue2_64.jpg");
        blackPieceTexture.loadFromFile("bM.png");
        whitePieceTexture.loadFromFile("wM.png");
        
        boardSprite.setTexture(boardTexture);
    }

    void setupUI() {
        statusText.setFont(font);
        statusText.setCharacterSize(20);
        statusText.setFillColor(sf::Color::White);
        statusText.setPosition(10, 810);
        
        resultText.setFont(font);
        resultText.setCharacterSize(28);
        resultText.setFillColor(sf::Color::Yellow);
        resultText.setPosition(200, 850);
        
        sideText.setFont(font);
        sideText.setCharacterSize(24);
        sideText.setFillColor(sf::Color::White);
        sideText.setString("Choose your side:\nPress B for Black\nPress W for White");
        sideText.setPosition(250, 810);
        
        blackButton.setSize(sf::Vector2f(100, 40));
        blackButton.setPosition(200, 860);
        blackButton.setFillColor(sf::Color::Black);
        blackButton.setOutlineColor(sf::Color::White);
        blackButton.setOutlineThickness(2);
        
        whiteButton.setSize(sf::Vector2f(100, 40));
        whiteButton.setPosition(500, 860);
        whiteButton.setFillColor(sf::Color::White);
        whiteButton.setOutlineColor(sf::Color::Black);
        whiteButton.setOutlineThickness(2);
    }

    void scaleBoard() {
        // Scale board to window size
        float scaleX = 800.0f / boardSprite.getLocalBounds().width;
        float scaleY = 800.0f / boardSprite.getLocalBounds().height;
        boardSprite.setScale(scaleX, scaleY);
        
        cellSize = boardSprite.getGlobalBounds().width / boardSize;
    }

    sf::Vector2f getScreenPosition(int row, int col) {
        float x = col * cellSize + cellSize / 2;
        float y = row * cellSize + cellSize / 2;
        return sf::Vector2f(x, y);
    }

    void drawPieces() {
        vector<vector<char>> aiBoard = ai.getBoard();
        
        for (int row = 0; row < boardSize; row++) {
            for (int col = 0; col < boardSize; col++) {
                if (aiBoard[row][col] != EMPTY) {
                    sf::Sprite pieceSprite;
                    
                    if (aiBoard[row][col] == BLACK) {
                        pieceSprite.setTexture(blackPieceTexture);
                    } else {
                        pieceSprite.setTexture(whitePieceTexture);
                    }
                    
                    // Center sprite
                    sf::FloatRect bounds = pieceSprite.getLocalBounds();
                    pieceSprite.setOrigin(bounds.width / 2, bounds.height / 2);
                    
                    // Position on board
                    sf::Vector2f pos = getScreenPosition(row, col);
                    pieceSprite.setPosition(pos);
                    
                    // Scale to cell size
                    float pieceScale = cellSize * 0.8f / std::max(bounds.width, bounds.height);
                    pieceSprite.setScale(pieceScale, pieceScale);
                    
                    window.draw(pieceSprite);
                }
            }
        }
    }

    void updateStatusText() {
        if (!sideChosen) {
            statusText.setString("Choose your side (B/W)");
            return;
        }
        
        string status = "Current player: ";
        status += (currentPlayer == BLACK) ? "Black (B)" : "White (W)";
        status += " | You: " + string(1, humanPlayer);
        
        int blackCount, whiteCount;
        ai.countPieces(blackCount, whiteCount);
        status += " | Black: " + to_string(blackCount) + " White: " + to_string(whiteCount);
        
        vector<pair<int, int>> humanMoves = ai.getValidMoves(humanPlayer);
        vector<pair<int, int>> aiMoves = ai.getValidMoves(aiPlayer);
        status += "\nYour moves: " + to_string(humanMoves.size()) + " | AI moves: " + to_string(aiMoves.size());
        status += " | R - restart";
        
        statusText.setString(status);
        
        if (gameOver) {
            string result = "GAME OVER! ";
            if (blackCount > whiteCount) {
                result += "BLACK WINS!";
                if (humanPlayer == BLACK) result += " (You won!)";
                else result += " (AI won)";
            } else if (whiteCount > blackCount) {
                result += "WHITE WINS!";
                if (humanPlayer == WHITE) result += " (You won!)";
                else result += " (AI won)";
            } else {
                result += "DRAW!";
            }
            resultText.setString(result);
        } else {
            resultText.setString("");
        }
    }

    void chooseSide(char side) {
        if (toupper(side) == 'B') {
            humanPlayer = BLACK;
            aiPlayer = WHITE;
        } else {
            humanPlayer = WHITE;
            aiPlayer = BLACK;
        }
        currentPlayer = BLACK;
        ai.setPlayers(humanPlayer, aiPlayer);
        sideChosen = true;
        updateStatusText();
        
        if (humanPlayer == WHITE) {
            makeAIMove();
        }
    }

    void makeHumanMove(int row, int col) {
        if (!sideChosen || gameOver || currentPlayer != humanPlayer) return;
        
        if (ai.isValidMove(row, col, humanPlayer)) {
            ai.makeMove(row, col, humanPlayer);
            currentPlayer = aiPlayer;
            updateStatusText();
            
            checkGameOver();
            
            if (!gameOver && currentPlayer == aiPlayer) {
                // Delay before AI move
                sf::Clock clock;
                while (clock.getElapsedTime().asMilliseconds() < 500) {}
                makeAIMove();
            }
        }
    }

    void makeAIMove() {
        if (!sideChosen || gameOver || currentPlayer != aiPlayer) return;
        
        ai.makeAIMove();
        currentPlayer = humanPlayer;
        updateStatusText();
        
        checkGameOver();
    }

    void checkGameOver() {
        if (ai.isGameOver()) {
            gameOver = true;
            updateStatusText();
        }
    }

    void run() {
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();
                
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        handleMouseClick(event.mouseButton.x, event.mouseButton.y);
                    }
                }
                
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::R) {
                        restartGame();
                    } else if (!sideChosen) {
                        if (event.key.code == sf::Keyboard::B) {
                            chooseSide('B');
                        } else if (event.key.code == sf::Keyboard::W) {
                            chooseSide('W');
                        }
                    }
                }
            }
            
            render();
        }
    }

    void handleMouseClick(int mouseX, int mouseY) {
        if (!sideChosen) return;
        if (mouseY > 800) return;
        
        int col = static_cast<int>(mouseX / cellSize);
        int row = static_cast<int>(mouseY / cellSize);
        
        if (row >= 0 && row < boardSize && col >= 0 && col < boardSize) {
            makeHumanMove(row, col);
        }
    }

    void restartGame() {
        ai.initializeBoard();
        currentPlayer = BLACK;
        gameOver = false;
        sideChosen = false;
        updateStatusText();
    }

    void render() {
        window.clear(sf::Color::Black);
        
        window.draw(boardSprite);
        drawPieces();
        window.draw(statusText);
        window.draw(resultText);
        
        if (!sideChosen) {
            window.draw(sideText);
            window.draw(blackButton);
            window.draw(whiteButton);
            
            sf::Text blackText("Black", font, 20);
            blackText.setPosition(220, 870);
            blackText.setFillColor(sf::Color::White);
            window.draw(blackText);
            
            sf::Text whiteText("White", font, 20);
            whiteText.setPosition(520, 870);
            whiteText.setFillColor(sf::Color::Black);
            window.draw(whiteText);
        }
        
        window.display();
    }
};

int main() {
    ReversiGame game;
    game.run();
    return 0;
}