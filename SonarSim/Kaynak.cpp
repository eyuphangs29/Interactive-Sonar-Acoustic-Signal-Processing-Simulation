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
    //Pencere Ayarlama
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sonar Simulation System");
    window.setFramerateLimit(60);

    Submarine sub;
    SonarSystem sonar;
    
    //Kayalarýn yerini ayarlama
    std::vector<Enemy> enemies;
    enemies.push_back(Enemy(sf::Vector2f(200, 150)));
    enemies.push_back(Enemy(sf::Vector2f(600, 200)));
    enemies.push_back(Enemy(sf::Vector2f(300, 450)));

    // Balýk sürüsü
    std::vector<Fish> school;
    for (int i = 0; i < 6; i++) school.push_back(Fish());

    sf::Font font;
    font.loadFromFile("arial.ttf");
    sf::Text statusText;
    statusText.setFont(font);
    statusText.setCharacterSize(22);
    statusText.setPosition(20, 20);

    // Tespit Takip Deðiþkenleri
    sf::Clock detectionClock;
    float alertDuration = 1.8f;
    int lastDetectedType = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        sf::Vector2f oldPos = sub.sprite.getPosition();
        sub.handleInput();

        bool captiMi = false;
        for (auto& rock : enemies) {
            if (sub.sprite.getGlobalBounds().intersects(rock.sprite.getGlobalBounds())) {
                captiMi = true;
                sub.sprite.setPosition(oldPos);
                break;
            }
        }

        // Radar Güncelleme
        int currentScan = sonar.update(sub.sprite.getPosition(), enemies, school);

        // Yeni bir þey yakalandýysa bilgiyi güncelle
        if (currentScan > 0) {
            lastDetectedType = currentScan;
            detectionClock.restart();
        }

        // Görsel efektler
        for (auto& fish : school) {
            fish.update();
            sf::Color c = fish.sprite.getColor();
            if (c.g > 120) fish.sprite.setColor(sf::Color(c.r - 1.5, c.g - 1.5, c.b - 1.5));
        }
        for (auto& rock : enemies) {
            sf::Color c = rock.sprite.getColor();
            if (c.g > 120) rock.sprite.setColor(sf::Color(c.r - 2, c.g - 2, c.b - 2));
        }

        // Arayüz ayarlama
        std::string statusMsg;
        if (captiMi) {
            statusMsg = "SYSTEM: COLLISION ALERT!\n";
            statusText.setFillColor(sf::Color::Red);
        }
        else if (detectionClock.getElapsedTime().asSeconds() < alertDuration) {
            if (lastDetectedType == 2) {
                statusMsg = "SYSTEM: OBSTACLE DETECTED (ROCK)!\n";
                statusText.setFillColor(sf::Color(255, 127, 39)); // Turuncu
            }
            else {
                statusMsg = "SYSTEM: BIOLOGICAL TARGET (FISH)!\n";
                statusText.setFillColor(sf::Color(0, 255, 255)); // Cyan
            }
        }
        else {
            statusMsg = "SYSTEM: Scanning...\n";
            statusText.setFillColor(sf::Color::Green);
        }

        statusMsg += "Coordinates: X:" + std::to_string((int)sub.sprite.getPosition().x) +
            " Y:" + std::to_string((int)sub.sprite.getPosition().y);

        statusText.setString(statusMsg);

        window.clear(sf::Color(0, 15, 45));
        for (auto& rock : enemies) rock.draw(window);
        for (auto& fish : school) window.draw(fish.sprite);
        sonar.draw(window);
        sub.draw(window);
        window.draw(statusText);
        window.display();
    }
    return 0;
}