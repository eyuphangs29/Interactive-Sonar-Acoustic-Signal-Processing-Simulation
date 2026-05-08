#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>
#include <iostream>

class Enemy {
public:
    sf::Sprite sprite;

    static sf::Texture texture;
    static bool isTextureLoaded;

    Enemy(sf::Vector2f position) {
        if (!isTextureLoaded) {
            if (!texture.loadFromFile("rock.png")) {
                std::cout << "rock.png yuklenemedi\n";
            }
            isTextureLoaded = true;
        }

        sprite.setTexture(texture);
        sprite.setScale(0.05f, 0.05f);

        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        sprite.setPosition(position);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }
};

sf::Texture Enemy::texture;
bool Enemy::isTextureLoaded = false;

#endif