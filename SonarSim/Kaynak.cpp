#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Submarine.h"
#include "Enemy.h"
#include "Fish.h"
#include "SonarSystem.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sonar Simulation System");
    window.setFramerateLimit(60);

    Submarine sub;
    SonarSystem sonar;

    // Kayalar (Enemy listesi)
    std::vector<Enemy> enemies;
    enemies.push_back(Enemy(sf::Vector2f(200, 150)));
    enemies.push_back(Enemy(sf::Vector2f(500, 400)));

    // Balýklar (Fish listesi)
    std::vector<Fish> fishes;
    for (int i = 0; i < 3; i++) {
        fishes.push_back(Fish());
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        // --- GÜNCELLEME (Update) ---
        sub.handleInput();

        // DOÐRU ÇAÐRI: SonarSystem::update(subPos, enemies, school)
        // Fonksiyonun beklediði tüm parametreleri sýrayla gönderiyoruz
        bool nesneTespitEdildi = sonar.update(sub.sprite.getPosition(), enemies, fishes);

        if (nesneTespitEdildi) {
            std::cout << "RADAR UYARISI: Hareketli nesne (Balik) tespit edildi!" << std::endl;
        }

        for (auto& fish : fishes) {
            fish.update();
        }

        // --- ÇARPIÞMA (Collision) ---
        for (auto& enemy : enemies) {
            if (sub.sprite.getGlobalBounds().intersects(enemy.sprite.getGlobalBounds())) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) sub.sprite.move(0, 3.0f);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) sub.sprite.move(0, -3.0f);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) sub.sprite.move(3.0f, 0);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) sub.sprite.move(-3.0f, 0);
            }
        }

        // --- ÇÝZÝM (Draw) ---
        window.clear(sf::Color(0, 15, 45));

        for (auto& enemy : enemies) enemy.draw(window);
        for (auto& fish : fishes) fish.draw(window);

        sub.draw(window);
        sonar.draw(window);

        window.display();
    }
    return 0;
}