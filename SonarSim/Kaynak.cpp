#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <fstream> // CSV kaydý için kritik kütüphane
#include "Submarine.h"
#include "Enemy.h"
#include "Fish.h"
#include "SonarSystem.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sonar Simulation System v1.0");
    window.setFramerateLimit(60);

    Submarine sub;
    SonarSystem sonar;

    std::vector<Enemy> enemies;
    enemies.push_back(Enemy(sf::Vector2f(200, 150)));
    enemies.push_back(Enemy(sf::Vector2f(500, 400)));

    std::vector<Fish> fishes;
    for (int i = 0; i < 3; i++) {
        fishes.push_back(Fish());
    }

    sf::Font font;
    font.loadFromFile("arial.ttf");

    sf::Text uiText;
    uiText.setFont(font);
    uiText.setCharacterSize(16);
    uiText.setFillColor(sf::Color::Green);
    uiText.setPosition(10.f, 10.f);

    // --- CSV DOSYASINI HAZIRLAMA ---
    // Program her açýldýðýnda baþlýklarý bir kez yazmasý için
    std::ofstream logFile("sonar_data.csv", std::ios::app);
    if (logFile.is_open()) {
        logFile << "Durum, Koordinat_X, Koordinat_Y" << std::endl;
        logFile.close();
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        sub.handleInput();

        // Radar tespiti kontrolü
        bool nesneTespitEdildi = sonar.update(sub.sprite.getPosition(), enemies, fishes);

        // --- VERÝ KAYIT (LOGGING) MANTIÐI ---
        if (nesneTespitEdildi) {
            std::ofstream logFile("sonar_data.csv", std::ios::app);
            if (logFile.is_open()) {
                logFile << "TESPIT,"
                    << (int)sub.sprite.getPosition().x << ","
                    << (int)sub.sprite.getPosition().y << std::endl;
                logFile.close(); // Veriyi yazdýktan sonra dosyayý güvenlice kapatýyoruz
            }
        }

        for (auto& fish : fishes) {
            fish.update();
        }

        // UI Güncelleme
        std::string status = "Sistem Durumu: Aktif\n";
        status += "Koordinat: X:" + std::to_string((int)sub.sprite.getPosition().x) +
            " Y:" + std::to_string((int)sub.sprite.getPosition().y) + "\n";
        status += nesneTespitEdildi ? "UYARI: NESNE TESPIT EDILDI!" : "Tarama Yapiliyor...";
        uiText.setString(status);

        // Çarpýþma (Collision)
        for (auto& enemy : enemies) {
            if (sub.sprite.getGlobalBounds().intersects(enemy.sprite.getGlobalBounds())) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) sub.sprite.move(0, 3.0f);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) sub.sprite.move(0, -3.0f);
            }
        }

        window.clear(sf::Color(0, 15, 45));
        for (auto& enemy : enemies) enemy.draw(window);
        for (auto& fish : fishes) fish.draw(window);
        sub.draw(window);
        sonar.draw(window);
        window.draw(uiText);
        window.display();
    }

    return 0;
}