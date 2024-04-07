#include <SFML/Graphics.hpp>

int main() {
  unsigned const display_width = 0.5 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.5 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "Prova cambio SDR");

  sf::Vector2f window_size(window.getSize());
  window.setPosition(sf::Vector2i(600, 300));

  sf::View view{sf::Vector2f{0, 0}, window_size};
  window.setView(view);

  sf::Vertex x_axis[] = {sf::Vertex(sf::Vector2f(-window_size.x, 0)),
                         sf::Vertex(sf::Vector2f(window_size.x, 0))};
  sf::Vertex y_axis[] = {sf::Vertex(sf::Vector2f(0, -window_size.y / 2)),
                         sf::Vertex(sf::Vector2f(0, window_size.y / 2))};

  sf::RectangleShape rect(sf::Vector2f(200, 1));
  rect.setOrigin(sf::Vector2f(100., 50.));
  rect.setPosition(sf::Vector2f(0., 100));

  while (window.isOpen()) {
    window.setKeyRepeatEnabled(true);
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window.close();
    }
    //
    //
    //

    window.clear(sf::Color::Black);

    window.draw(x_axis, 2, sf::Lines);
    window.draw(y_axis, 2, sf::Lines);

    window.draw(rect);

    window.display();
  }
}