#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include "Submarine.h"
#include "SonarSystem.h"
#include "Enemy.h"
#include "Fish.h"

int main() {
	// Pencere Boyutu ayarlama
	sf::RenderWindow window(sf::VideoMode(800, 600), "Sonar Simulation");
	window.setFramerateLimit(60);

	// Nesneleri baþlatma
	Submarine sub;
	SonarSystem sonar;

	// Kayalar nerede olacaklarýný kararlaþtýrma
	std::vector<Enemy> enemies;
	enemies.push_back(Enemy(sf::Vector2f(200, 150)));
	enemies.push_back(Enemy(sf::Vector2f(600, 200)));
	enemies.push_back(Enemy(sf::Vector2f(300, 450)));

	// Balýk Sürüsü
	std::vector<Fish> school;
	for (int i = 0; i < 6; i++) {
		school.push_back(Fish());
	}

	// Durum Metni
	sf::Font font;
	if (!font.loadFromFile("arial.ttf")) {
		std::cout << "Failed to load font" << std::endl;
	}
	sf::Text statusText;
	statusText.setFont(font);
	statusText.setCharacterSize(24);
	statusText.setPosition(20, 20);
	statusText.setFillColor(sf::Color::Green);
	statusText.setString("System: Initializing...");

	// Ana Döngü
	while (window.isOpen()) {
		sf::Event event;
		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();
		}
		// Fiziksel Çarpýþma ve Hareket
		sf::Vector2f eskiKonum = sub.sprite.getPosition();
		sub.handleInput();

		bool captiMi = false;
		for (auto& rock : enemies) {
			if (sub.sprite.getGlobalBounds().intersects(rock.sprite.getGlobalBounds())) {
				captiMi = true;
				sub.sprite.setPosition(eskiKonum);
				break;
			}
		}

		// Durum mesajý Güncelleme
		std::string statusMessage;
		if (captiMi) {
			statusMessage = "System:Collision Detected!\n";
			statusText.setFillColor(sf::Color::Red);
		}
		else {
			statusMessage = "System: Scanning...\n";
			statusText.setFillColor(sf::Color::Green);
		}
		// Koordinat eklenmesi
		statusMessage += "Coordinates: X:" + std::to_string((int)sub.sprite.getPosition().x) +
		" Y:" + std::to_string((int)sub.sprite.getPosition().y);
		statusText.setString(statusMessage);

		//Sonar ve Balýklar
		sonar.update(sub.sprite.getPosition(), enemies, school);
		for (auto& fish : school) {
			fish.update();
		}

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
