#include <SFML/Graphics.hpp>
#include <sstream>
#include <iomanip>

int main()
{
    // Создаем окно
    sf::RenderWindow window(sf::VideoMode(400, 200), "Stopwatch");
    
    // Загружаем шрифт
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        // Если не удалось загрузить, пробуем стандартные пути
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            // Если шрифт не найден, создаем базовый (но лучше иметь шрифт)
            return -1;
        }
    }
    
    // Создаем текст для отображения времени
    sf::Text timeText;
    timeText.setFont(font);
    timeText.setCharacterSize(60);
    timeText.setFillColor(sf::Color::White);
    timeText.setStyle(sf::Text::Bold);
    timeText.setPosition(100, 60);
    
    // Переменные для времени
    sf::Clock clock;
    float totalTime = 0.0f;
    bool isRunning = true;
    
    // Главный цикл
    while (window.isOpen())
    {
        // Обрабатываем события
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
                
            // Обработка нажатий клавиш
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
                // Пауза/продолжение по пробелу
                else if (event.key.code == sf::Keyboard::Space) {
                    isRunning = !isRunning;
                    if (isRunning) {
                        clock.restart(); // Перезапускаем часы при продолжении
                    }
                }
                // Сброс по R
                else if (event.key.code == sf::Keyboard::R) {
                    totalTime = 0.0f;
                    clock.restart();
                    isRunning = true;
                }
            }
        }
        
        // Обновляем время если секундомер работает
        if (isRunning) {
            totalTime += clock.restart().asSeconds();
        }
        
        // Форматируем время для отображения
        std::stringstream timeStream;
        timeStream << std::fixed << std::setprecision(2) << totalTime;
        std::string timeString = timeStream.str() + "s";
        
        timeText.setString(timeString);
        
        // Центрируем текст
        sf::FloatRect textBounds = timeText.getLocalBounds();
        timeText.setOrigin(textBounds.left + textBounds.width / 2.0f,
                          textBounds.top + textBounds.height / 2.0f);
        timeText.setPosition(200, 100);
        
        // Очищаем окно
        window.clear(sf::Color::Black);
        
        // Рисуем текст
        window.draw(timeText);
        
        // Рисуем инструкцию
        sf::Text instruction;
        instruction.setFont(font);
        instruction.setCharacterSize(16);
        instruction.setFillColor(sf::Color::Green);
        instruction.setString("Space: Pause/Resume  R: Reset  Esc: Exit");
        instruction.setPosition(50, 160);
        window.draw(instruction);
        
        // Отображаем статус (работает/на паузе)
        sf::Text status;
        status.setFont(font);
        status.setCharacterSize(20);
        status.setPosition(150, 20);
        
        if (isRunning) {
            status.setString("RUNNING");
            status.setFillColor(sf::Color::Green);
        } else {
            status.setString("PAUSED");
            status.setFillColor(sf::Color::Red);
        }
        window.draw(status);
        
        // Отображаем на экране
        window.display();
    }
    
    return 0;
}