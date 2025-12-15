#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <thread>
#include <chrono>

// Функция для преобразования шахматной нотации в координаты доски
bool parsePosition(const std::string& input, int& row, int& col) {
    if (input.length() != 2) return false;
    
    char file = std::tolower(input[0]); // буква (a-h)
    char rank = input[1];               // цифра (1-8)
    
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {
        return false;
    }
    
    col = file - 'a';          // столбец (0-7)
    row = 8 - (rank - '0');    // строка (0-7)
    
    return true;
}

// Функция для ввода позиций в отдельном потоке
void inputThreadFunc(std::vector<std::pair<int, int>>& positions, bool& running) {
    while (running) {
        std::cout << "Введите позицию для белой шашки (например, e3) или 'quit' для выхода: ";
        std::string input;
        std::getline(std::cin, input);
        
        if (input == "quit" || input == "exit") {
            running = false;
            break;
        }
        
        int row, col;
        if (parsePosition(input, row, col)) {
            // Проверяем, что клетка темная (в шашках ходят только по темным клеткам)
            if ((row + col) % 2 == 1) {
                positions.push_back({row, col});
                std::cout << "Шашка добавлена на позицию: " << input 
                         << " (строка: " << row << ", столбец: " << col << ")" << std::endl;
            } else {
                std::cout << "Ошибка: в шашках ходят только по темным клеткам!" << std::endl;
            }
        } else {
            std::cout << "Ошибка: неверный формат. Используйте формат like e3, d4, etc." << std::endl;
        }
        
        // Небольшая задержка чтобы не загружать процессор
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 800), "Checkers Board - Interactive");
    
    const int boardSize = 8;
    const float cellSize = 100.f;
    
    // Цвета клеток
    sf::Color lightColor(240, 217, 181); // Светлый
    sf::Color darkColor(181, 136, 99);   // Темный
    sf::Color blackCheckerColor(50, 50, 50);   // Темно-серый для черных шашек
    sf::Color whiteCheckerColor(230, 230, 230); // Светло-серый для белых шашек
    sf::Color newWhiteCheckerColor(200, 255, 200); // Светло-зеленый для новых белых шашек
    sf::Color checkerOutline(30, 30, 30);      // Контур шашек
    
    // Загружаем шрифт
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            // Если шрифт не загрузился, продолжаем без текстовых меток
        }
    }

    // Начальная расстановка шашек
    // 'b' - черная шашка, 'w' - белая шашка, ' ' - пустая клетка
    std::vector<std::vector<char>> checkersSetup = {
        {' ', 'b', ' ', 'b', ' ', 'b', ' ', 'b'}, // 1-я строка (сверху)
        {'b', ' ', 'b', ' ', 'b', ' ', 'b', ' '}, // 2-я строка
        {' ', 'b', ' ', 'b', ' ', 'b', ' ', 'b'}, // 3-я строка
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}, // 4-я строка
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}, // 5-я строка
        {'w', ' ', 'w', ' ', 'w', ' ', 'w', ' '}, // 6-я строка
        {' ', 'w', ' ', 'w', ' ', 'w', ' ', 'w'}, // 7-я строка
        {'w', ' ', 'w', ' ', 'w', ' ', 'w', ' '}  // 8-я строка
    };

    // Массив для хранения клеток
    std::vector<std::vector<sf::RectangleShape>> cells(boardSize, 
        std::vector<sf::RectangleShape>(boardSize));
    
    // Массив для хранения шашек (круги)
    std::vector<std::vector<sf::CircleShape>> checkers(boardSize, 
        std::vector<sf::CircleShape>(boardSize));
    
    // Вектор для новых позиций белых шашек (введенных пользователем)
    std::vector<std::pair<int, int>> newWhitePositions;
    
    // Флаг для управления потоком ввода
    bool inputThreadRunning = true;
    
    // Запускаем поток для ввода позиций
    std::thread inputThread(inputThreadFunc, std::ref(newWhitePositions), std::ref(inputThreadRunning));
    
    // Инициализируем клетки и начальные шашки
    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            // Настраиваем клетку
            cells[row][col].setSize(sf::Vector2f(cellSize, cellSize));
            cells[row][col].setPosition(col * cellSize, row * cellSize);
            cells[row][col].setFillColor((row + col) % 2 == 0 ? lightColor : darkColor);
            
            // Настраиваем шашку если она есть на этой клетке в начальной расстановке
            if (checkersSetup[row][col] != ' ') {
                float checkerRadius = cellSize * 0.4f;
                checkers[row][col].setRadius(checkerRadius);
                checkers[row][col].setOrigin(checkerRadius, checkerRadius);
                checkers[row][col].setPosition(col * cellSize + cellSize / 2.0f, 
                                             row * cellSize + cellSize / 2.0f);
                
                if (checkersSetup[row][col] == 'b') {
                    checkers[row][col].setFillColor(blackCheckerColor);
                } else {
                    checkers[row][col].setFillColor(whiteCheckerColor);
                }
                
                checkers[row][col].setOutlineThickness(2.f);
                checkers[row][col].setOutlineColor(checkerOutline);
            }
        }
    }

    // Добавляем подписи для координат
    std::vector<sf::Text> fileLabels; // буквы a-h
    std::vector<sf::Text> rankLabels; // цифры 1-8
    
    // Буквы файлов (a-h)
    std::vector<std::string> files = {"a", "b", "c", "d", "e", "f", "g", "h"};
    for (int i = 0; i < boardSize; ++i) {
        sf::Text label;
        label.setFont(font);
        label.setString(files[i]);
        label.setCharacterSize(20);
        label.setFillColor(sf::Color::Black);
        label.setPosition(i * cellSize + cellSize / 2 - 5, boardSize * cellSize + 20);
        fileLabels.push_back(label);
    }
    
    // Цифры рангов (1-8)
    for (int i = 0; i < boardSize; ++i) {
        sf::Text label;
        label.setFont(font);
        label.setString(std::to_string(8 - i));
        label.setCharacterSize(20);
        label.setFillColor(sf::Color::Black);
        label.setPosition(-25, i * cellSize + cellSize / 2 - 10);
        rankLabels.push_back(label);
    }

    // Создаем текст с инструкцией
    sf::Text instruction;
    instruction.setFont(font);
    instruction.setString("Checkers - Enter positions in console (e.g., e3)");
    instruction.setCharacterSize(20);
    instruction.setFillColor(sf::Color::Blue);
    instruction.setPosition(150, boardSize * cellSize + 50);
    
    // Текст для отображения последней добавленной позиции
    sf::Text lastMoveText;
    lastMoveText.setFont(font);
    lastMoveText.setCharacterSize(18);
    lastMoveText.setFillColor(sf::Color::Red);
    lastMoveText.setPosition(150, boardSize * cellSize + 80);
    lastMoveText.setString("Last move: none");

    // Главный цикл
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                inputThreadRunning = false;
            }
            
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                    inputThreadRunning = false;
                }
            }
        }

        // Обрабатываем новые позиции из консоли
        if (!newWhitePositions.empty()) {
            auto [row, col] = newWhitePositions.back();
            
            // Создаем новую белую шашку на указанной позиции
            float checkerRadius = cellSize * 0.4f;
            checkers[row][col].setRadius(checkerRadius);
            checkers[row][col].setOrigin(checkerRadius, checkerRadius);
            checkers[row][col].setPosition(col * cellSize + cellSize / 2.0f, 
                                         row * cellSize + cellSize / 2.0f);
            checkers[row][col].setFillColor(newWhiteCheckerColor); // Особый цвет для новых шашек
            checkers[row][col].setOutlineThickness(2.f);
            checkers[row][col].setOutlineColor(checkerOutline);
            
            // Обновляем текст последнего хода
            std::string lastMove = "Last move: " + files[col] + std::to_string(8 - row);
            lastMoveText.setString(lastMove);
            
            // Удаляем обработанную позицию
            newWhitePositions.pop_back();
        }

        window.clear(sf::Color(150, 150, 200));

        // Рисуем клетки
        for (int row = 0; row < boardSize; ++row) {
            for (int col = 0; col < boardSize; ++col) {
                window.draw(cells[row][col]);
            }
        }

        // Рисуем шашки (сначала старые, потом новые будут поверх)
        for (int row = 0; row < boardSize; ++row) {
            for (int col = 0; col < boardSize; ++col) {
                if (checkersSetup[row][col] != ' ') {
                    window.draw(checkers[row][col]);
                }
            }
        }
        
        // Рисуем ВСЕ шашки еще раз (чтобы новые точно отобразились)
        for (int row = 0; row < boardSize; ++row) {
            for (int col = 0; col < boardSize; ++col) {
                if (checkers[row][col].getRadius() > 0) {
                    window.draw(checkers[row][col]);
                }
            }
        }
        
        // Рисуем координатные подписи
        for (auto& label : fileLabels) {
            window.draw(label);
        }
        for (auto& label : rankLabels) {
            window.draw(label);
        }
        
        // Рисуем инструкцию и информацию
        window.draw(instruction);
        window.draw(lastMoveText);

        window.display();
    }
    
    // Останавливаем поток ввода
    inputThreadRunning = false;
    if (inputThread.joinable()) {
        inputThread.join();
    }

    return 0;
}