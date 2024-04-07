#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>

int main() {
  sf::RenderWindow window(sf::VideoMode(1280, 720), "cacca merda porcoddio");
  window.setFramerateLimit(60);

  double x = 200;
  double y = 200;

  sf::CircleShape s;
  s.setPosition(sf::Vector2f(x, y));
  s.setRadius(20);

  while (window.isOpen()) {
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window.close();

      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) window.close();

      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::W) {
        y -= 10;
        
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::S) {
        y += 10;
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::D) {
        x += 10;
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::A) {
        x -= 10;
      }
    }

    window.clear(sf::Color::Black);
    window.draw(s);

    window.display();
  }
}