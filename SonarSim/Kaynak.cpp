#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <string>
#include "Submarine.h"
#include "SonarSystem.h"
#include "Enemy.h"
#include "Fish.h"

int main() {
    // Pencere ayarý
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sonar Simulation System");
    window.setFramerateLimit(60);

    Submarine sub;
    SonarSystem sonar;

    // Kayalar Konumu
    std::vector<Enemy> enemies;
    enemies.push_back(Enemy(sf::Vector2f(200, 150)));
    enemies.push_back(Enemy(sf::Vector2f(600, 200)));
    enemies.push_back(Enemy(sf::Vector2f(300, 450)));

    // Balýk Sürüsü
    std::vector<Fish> school;
    for (int i = 0; i < 6; i++) {
        school.push_back(Fish());
    }

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Failed to load font!" << std::endl;
    }

    sf::Text statusText;
    statusText.setFont(font);
    statusText.setCharacterSize(22);
    statusText.setPosition(20, 20);
    statusText.setFillColor(sf::Color::Green);
    statusText.setString("System: Initializing...");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        //Fizik ve Haraket
        sf::Vector2f eskiKonum = sub.sprite.getPosition();
        sub.handleInput();

        bool captiMi = false;
        for (auto& rock : enemies) {
            if (sub.sprite.getGlobalBounds().intersects(rock.sprite.getGlobalBounds())) {
                captiMi = true;
                sub.sprite.setPosition(eskiKonum); // Çarpýþma anýnda geri çek
                break;
            }
        }

        sonar.update(sub.sprite.getPosition(), enemies, school);

        // Balýklarý hareket ettir ve parlamayý yavaþça söndür
        for (auto& fish : school) {
            fish.update();
            sf::Color c = fish.sprite.getColor();
            if (c.g > 100) { // Eðer parlak yeþilse karart
                fish.sprite.setColor(sf::Color(c.r - 2, c.g - 2, c.b - 2));
            }
        }

        // Kayalarýn parlamasýný söndür
        for (auto& rock : enemies) {
            sf::Color c = rock.sprite.getColor();
            if (c.g > 100) {
                rock.sprite.setColor(sf::Color(c.r - 2, c.g - 2, c.b - 2));
            }
        }

        // Arayüz Ayarlama
        std::string statusMessage;
        if (captiMi) {
            statusMessage = "SYSTEM: COLLISION DETECTED!\n";
            statusText.setFillColor(sf::Color::Red);
        }
        else {
            statusMessage = "SYSTEM: Scanning...\n";
            statusText.setFillColor(sf::Color::Green);
        }

        // Canlý Koordinat Takibi
        statusMessage += "Coordinates: X:" + std::to_string((int)sub.sprite.getPosition().x) +
            " Y:" + std::to_string((int)sub.sprite.getPosition().y);

        statusText.setString(statusMessage);

        window.clear(sf::Color(0, 15, 45)); // Derin deniz mavisi

        // Önce nesneler
        for (auto& rock : enemies) rock.draw(window);
        for (auto& fish : school) window.draw(fish.sprite);

        sonar.draw(window);
        sub.draw(window);

        window.draw(statusText);

        window.display();
    }

    return 0;
}