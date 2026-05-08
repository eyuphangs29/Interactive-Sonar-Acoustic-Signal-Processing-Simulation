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
    float scanRadius = 150.f;

    sf::SoundBuffer pingBuffer;
    sf::Sound pingSound;

    SonarSystem() : scanLine(sf::Lines, 2) {
        scanLine[0].color = sf::Color(0, 255, 0, 255);
        scanLine[1].color = sf::Color(0, 255, 0, 50);

        if (!pingBuffer.loadFromFile("ping.mp3")) {
            std::cout << "Audio file could not be loaded!" << std::endl;
        }
        pingSound.setBuffer(pingBuffer);
        pingSound.setVolume(20.f);
    }

    // Bool dönmesi main içinde kontrol yapmaný saðlar
    bool update(sf::Vector2f subPos, std::vector<Enemy>& enemies, std::vector<Fish>& school) {
        bool tespitVarMi = false;

        // Dalga Efekti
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

        // Radar Dönüþü
        angle += 2.5f;
        if (angle > 360.f) angle -= 360.f;
        float rad = angle * 3.14159f / 180.f;

        scanLine[0].position = subPos;
        scanLine[1].position = subPos + sf::Vector2f(cos(rad) * scanRadius, sin(rad) * scanRadius);

        for (auto& fish : school) {
            sf::Vector2f dir = fish.sprite.getPosition() - subPos;
            float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);
            if (dist < scanRadius) {
                float targetAngle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;
                if (targetAngle < 0) targetAngle += 360.f;

                if (std::abs(angle - targetAngle) < 6.0f) {
                    fish.sprite.setColor(sf::Color(0, 255, 0, 255));
                    tespitVarMi = true;
                }
            }
        }

 
        for (auto& rock : enemies) {
            sf::Vector2f dir = rock.sprite.getPosition() - subPos;
            float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);
            if (dist < scanRadius) {
                float targetAngle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;
                if (targetAngle < 0) targetAngle += 360.f;

                if (std::abs(angle - targetAngle) < 6.0f) {
                    rock.sprite.setColor(sf::Color(0, 255, 0, 255));
                }
            }
        }
        return tespitVarMi;
    }

    void draw(sf::RenderWindow& w) {
        for (auto& wave : waves) w.draw(wave.circle);
        w.draw(scanLine);
    }
};

#endif