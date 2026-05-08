#ifndef SUBMARINE_H
#define SUBMARINE_H

#include <SFML/Graphics.hpp>

class Submarine {
public:

    // DenizAltý Boyut ayarlama
    sf::Sprite sprite;
    sf::Texture texture;
    float currentScale = 0.15f;

    Submarine() {
      
        if (!texture.loadFromFile("submarine.png")) { /* Hata yönetimi */ }
        sprite.setTexture(texture);
        sprite.setScale(currentScale, currentScale);
        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        sprite.setPosition(400.f, 300.f);
    }

    void handleInput() {
        // DenizAltý Hýz ayarý
        float hiz = 1.3f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            sprite.move(0, -hiz);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            sprite.move(0, hiz);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
            sprite.move(-hiz, 0);        
            sprite.setScale(currentScale, currentScale);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
            sprite.move(hiz, 0);
            sprite.setScale(-currentScale, currentScale);
        }

        sf::Vector2f pos = sprite.getPosition();
        if (pos.x < 40)  sprite.setPosition(40, pos.y);
        if (pos.x > 760) sprite.setPosition(760, pos.y);
        if (pos.y < 40)  sprite.setPosition(pos.x, 40);
        if (pos.y > 560) sprite.setPosition(pos.x, 560);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }
};

#endif