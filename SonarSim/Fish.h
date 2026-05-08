#ifndef FISH_H
#define FISH_H

#include <SFML/Graphics.hpp>

class Fish {
public:
    sf::Sprite sprite;
    static sf::Texture texture;
    static bool isTextureLoaded;
    sf::Vector2f velocity;

    Fish() {

        if (!isTextureLoaded) {
            if (!texture.loadFromFile("fish.png")) {
            }
            isTextureLoaded = true;
        }

        // Balýklarýn Boyutunu ayarlama
        sprite.setTexture(texture);
        sprite.setScale(0.07f, 0.07f); 

        // Rastgele baþlangýç pozisyonu
        sprite.setPosition(static_cast<float>(rand() % 800), static_cast<float>(rand() % 600));

        // Rastgele hýz
        velocity = sf::Vector2f((rand() % 100 - 50) / 50.0f, (rand() % 100 - 50) / 50.0f);
    }

    void update() {
        sprite.move(velocity);
        // Sýnýr kontrolleri
        if (sprite.getPosition().x < -50) sprite.setPosition(850, sprite.getPosition().y);
        if (sprite.getPosition().x > 850) sprite.setPosition(-50, sprite.getPosition().y);
        if (sprite.getPosition().y < -50) sprite.setPosition(sprite.getPosition().x, 650);
        if (sprite.getPosition().y > 650) sprite.setPosition(sprite.getPosition().x, -50);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }
};

sf::Texture Fish::texture;
bool Fish::isTextureLoaded = false;

#endif