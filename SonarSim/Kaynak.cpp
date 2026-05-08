#include <SFML/Graphics.hpp>

int main() {
    // 800x600 boyutunda sonar ekraný
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sonar Simulation System");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color(0, 15, 45)); // Koyu deniz mavisi arka plan
        window.display();
    }
    return 0;
}