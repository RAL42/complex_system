#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include "chain.hpp"

void print_stuff(double const cos_theta, vec const& prev, vec const& it,
                 vec const& next, vec const& z, vec const& ort_z) {
  std::cout << "cos theta =  " << cos_theta << "\n";
  std::cout << "prev = " << prev << "\n";
  // std::cout << "it = " << it << "\n";
  std::cout << "next = " << next << "\n";
  std::cout << "z = " << z << '\n';
  std::cout << "ort_z = " << ort_z << "\n";
  std::cout << "ort_z.norm() = " << ort_z.norm() << "\n \n";
}

int main() {
  unsigned const display_width = 0.6 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.6 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "Prova cambio SDR");
  window.setFramerateLimit(60);

  sf::Vector2f window_size(window.getSize());
  window.setPosition(sf::Vector2i(600, 300));

  sf::View view{sf::Vector2f{0, 0}, window_size};
  window.setView(view);

  // CREAZIONE ASSI X E Y COME LINEE CON SPESSORE
  //
  sf::RectangleShape x_axis(sf::Vector2f(window_size.x, 3));
  x_axis.setOrigin(sf::Vector2f(window_size.x * 0.5, 1));
  x_axis.setPosition(sf::Vector2f(0., 0.));
  x_axis.setFillColor(sf::Color::Red);

  sf::CircleShape x_arrow(10, 3);
  x_arrow.setOrigin(sf::Vector2f(x_arrow.getRadius(), x_arrow.getRadius()));
  x_arrow.setPosition(
      sf::Vector2f(window_size.x * 0.5 - x_arrow.getRadius(), 0));
  x_arrow.setFillColor(sf::Color::Red);
  x_arrow.rotate(90);

  sf::RectangleShape y_axis(sf::Vector2f(3, window_size.y));
  y_axis.setOrigin(sf::Vector2f(1, window_size.y * 0.5));
  y_axis.setPosition(sf::Vector2f(0., 0.));
  y_axis.setFillColor(sf::Color::Cyan);

  sf::CircleShape y_arrow(10, 3);
  y_arrow.setOrigin(sf::Vector2f(y_arrow.getRadius(), y_arrow.getRadius()));
  y_arrow.setPosition(
      sf::Vector2f(0., -(window_size.y * 0.5 - y_arrow.getRadius())));
  y_arrow.setFillColor(sf::Color::Cyan);
  //
  // FINE CREAZIONE ASSI X E Y

  PM prev(0, 0, 0, 0, 1);
  PM it(-100, -100, 0, 0, 1);
  PM next(-50, -300, 0, 0, 1);

  vec x1 = x(it, prev);
  vec x2 = x(it, next);
  auto cos_theta = x1 * x2 / (x1.norm() * x2.norm());
  // std::cout << "cos theta =  " << cos_theta << "\n";

  vec z = -1 * x1 + x1 / x1.norm() * x2.norm() * cos_theta;
  PM Z(z.x(), z.y(), 0, 0, 1);
  Z.setFillColor(sf::Color::Cyan);

  PM ort_Z(z.x(), -z.y(), 0., 0., 1);
  ort_Z.setFillColor(sf::Color::Magenta);

  while (window.isOpen()) {
    window.setKeyRepeatEnabled(true);
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window.close();

      //
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::W) {
        next += PM(0, 2, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }

      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::S) {
        next += PM(0, -2, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }

      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::D) {
        next += PM(2, 0, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }

      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::A) {
        next += PM(-2, 0, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Up) {
        it += PM(0, 2, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Down) {
        it += PM(0, -2, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Right) {
        it += PM(2, 0, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Left) {
        it += PM(-2, 0, 0, 0, 1);
        print_stuff(cos_theta, prev.pos(), it.pos(), next.pos(), z,
                    ort_Z.pos());
      }

      /*if (event.type == sf::Event::MouseButtonPressed &&
          event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2i localPosition =
            sf::Mouse::getPosition(window) ;  // window is a sf::Window

        if (localPosition.x <= it.pos().x() + it.getRadius() &&
            localPosition.x >= it.pos().x() - it.getRadius() &&
            localPosition.y <= it.pos().y() + it.getRadius() &&
            localPosition.y <= it.pos().y() - it.getRadius()) {
          std::cout << "PRESO!" << '\n';
        }
      }*/
    }
    //
    //
    //
    //

    auto grey = sf::Color(50, 50, 50);
    window.clear(grey);

    // disegno la griglia
    {
      // griglia verticale
      for (int i = 0; i < 2 * window_size.x; i += 100) {
        sf::Vertex x_grid[] = {sf::Vertex(sf::Vector2f(i, -window_size.y / 2)),
                               sf::Vertex(sf::Vector2f(i, window_size.y / 2))};
        window.draw(x_grid, 2, sf::Lines);
      }
      for (int i = 0; i > -2 * window_size.x; i -= 100) {
        sf::Vertex x_grid[] = {sf::Vertex(sf::Vector2f(i, -window_size.y / 2)),
                               sf::Vertex(sf::Vector2f(i, window_size.y / 2))};
        window.draw(x_grid, 2, sf::Lines);
      }

      // griglia orizzontale
      for (int i = 0; i < 2 * window_size.y; i += 100) {
        sf::Vertex y_grid[] = {sf::Vertex(sf::Vector2f(-window_size.x, i)),
                               sf::Vertex(sf::Vector2f(window_size.x, i))};
        window.draw(y_grid, 2, sf::Lines);
      }
      for (int i = 0; i > -2 * window_size.y; i -= 100) {
        sf::Vertex y_grid[] = {sf::Vertex(sf::Vector2f(-window_size.x, i)),
                               sf::Vertex(sf::Vector2f(window_size.x, i))};
        window.draw(y_grid, 2, sf::Lines);
      }
    }

    x1 = x(it, prev);
    x2 = x(it, next);
    cos_theta = (x1 * x2) / (x1.norm() * x2.norm());

    z = -1 * x1 + x1 / x1.norm() * x2.norm() * cos_theta;
    Z = PM(z.x(), z.y(), 0, 0, 1);
    Z.setFillColor(sf::Color::Green);

    auto versore_ort_z = vec(-z.y(), z.x());
    auto ort_z = (versore_ort_z / versore_ort_z.norm()) + z;
    ort_Z = PM(ort_z.x(), ort_z.y(), 0., 0., 1);
    ort_Z.setFillColor(sf::Color::Magenta);
    //ort_Z.setRadius(2);

    sf::Vertex seg0[] = {sf::Vertex(sf::Vector2f(0, 0)),
                         sf::Vertex(sf::Vector2f(it.pos().x(), -it.pos().y()))};

    sf::Vertex seg1[] = {
        sf::Vertex(sf::Vector2f(it.pos().x(), -it.pos().y())),
        sf::Vertex(sf::Vector2f(next.pos().x(), -next.pos().y()))};

    sf::Vertex seg2[] = {sf::Vertex(sf::Vector2f(it.pos().x(), -it.pos().y())),
                         sf::Vertex(sf::Vector2f(Z.pos().x(), -Z.pos().y()))};

    sf::Vertex seg3[] = {
        sf::Vertex(sf::Vector2f(Z.pos().x(), -Z.pos().y())),
        sf::Vertex(sf::Vector2f(ort_Z.pos().x(), -ort_Z.pos().y()))};

    window.draw(x_axis);
    window.draw(x_arrow);
    window.draw(y_axis);
    window.draw(y_arrow);

    prev.draw(window);
    it.draw(window);
    next.draw(window);
    Z.draw(window);
    ort_Z.draw(window);
    window.draw(seg0, 2, sf::Lines);
    window.draw(seg1, 2, sf::Lines);
    window.draw(seg2, 2, sf::Lines);
    window.draw(seg3, 2, sf::Lines);

    window.display();
  }
}
