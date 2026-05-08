#ifndef SONARSYSTEM_H
#define SONARSYSTEM_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <cmath>
#include <iostream>
#include "Enemy.h"
#include "Fish.h"

struct SonarWave {
    sf::CircleShape circle;
    float alpha = 200.f;
};

class SonarSystem {
public:
    sf::VertexArray scanLine;
    sf::Clock waveClock;
    std::vector<SonarWave> waves;
    float angle = 0.f;

    sf::SoundBuffer pingBuffer;
    sf::Sound pingSound;

    SonarSystem() : scanLine(sf::Lines, 2) {
        scanLine[0].color = sf::Color(0, 255, 0, 255);
        scanLine[1].color = sf::Color(0, 255, 0, 50);

        if (!pingBuffer.loadFromFile("ping.mp3")) {
            std::cout << "Ses dosyasi yuklenemedi!" << std::endl;
        }
        pingSound.setBuffer(pingBuffer);
        pingSound.setVolume(20.f);
    }

    bool update(sf::Vector2f subPos, std::vector<Enemy>& enemies, std::vector<Fish>& school) {
        bool tespitVarMi = false;
        
        if (waveClock.getElapsedTime().asSeconds() > 3.0f) {
            SonarWave w;
            w.circle.setRadius(5.f);
            w.circle.setOutlineThickness(1.5f);
            w.circle.setFillColor(sf::Color::Transparent);
            w.circle.setPosition(subPos);
            waves.push_back(w);

            pingSound.play();
            waveClock.restart();
        }

        // Dalga Boyunu ayarlama
        for (int i = 0; i < waves.size(); ++i) {
            waves[i].circle.setRadius(waves[i].circle.getRadius() + 0.7f);
            waves[i].circle.setOrigin(waves[i].circle.getRadius(), waves[i].circle.getRadius());
            waves[i].alpha -= 1.0f;
            if (waves[i].alpha <= 0) {
                waves.erase(waves.begin() + i);
                continue;
            }
            waves[i].circle.setOutlineColor(sf::Color(0, 255, 0, (sf::Uint8)waves[i].alpha));
        }

        // Radar Çizgisini ayarlama
        angle += 2.0f;
        if (angle > 360) angle = 0;
        float rad = angle * 3.14159f / 180.f;
        scanLine[0].position = subPos;
        scanLine[1].position = subPos + sf::Vector2f(cos(rad) * 120.f, sin(rad) * 120.f);

        for (auto& fish : school) {
            if (fish.sprite.getGlobalBounds().contains(scanLine[1].position)) {
                tespitVarMi = true;
                break;
            }
        }
        return tespitVarMi;
    }

    void draw(sf::RenderWindow& w) {
        for (auto& wave : waves) {
            w.draw(wave.circle);
        }
        w.draw(scanLine);
    }
};

#endif