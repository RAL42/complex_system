// #include <iostream>

#include <sstream>
#include <vector>

#include "SFML/Graphics.hpp"
#include "SFML/System.hpp"
#include "SFML/Window.hpp"
#include "chain-copia.hpp"

std::string to_string_with_precision(const double a_value, const int n = 3) {
  // converte un double in string con n cifre decimali
  std::ostringstream out;
  out.precision(n);
  out << std::fixed << a_value;
  return std::move(out).str();
}

auto evolve(Chain& chain, Point& fixed, int steps, double const h) {
  for (int i{0}; i != steps; ++i) {
    print("inizio ciclo evolve", 2);
    chain.evolve(fixed, h);
    print("fine ciclo evolve", 2);
  }
  return chain.state();
}

int main() {
  auto const h = 0.00001;
  // incremento
  double const mass = 10.;
  // massa dei punti del pendolo
  int const NoPoint = 3;
  // Numero di punti
  double k = 100000.;
  // costante elastica
  int const fps{60};
  int steps{fps / fps};

  Hooke hooke(k, l);

  Point fixed(0., 0., 0., 0., mass);
  // punto fisso

  Chain pendulum(hooke, mass, NoPoint);

  std::cout << "size of pendulum = " << pendulum.size() << "\n";

  sf::Font font;
  font.loadFromFile("./font/fresco_stamp.ttf");
  sf::Text en_string;
  en_string.setFont(font);
  en_string.setCharacterSize(25);
  en_string.setFillColor(sf::Color::White);
  en_string.setPosition(200, -250);

  unsigned const display_width = 0.6 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.6 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "Spring n-Pendulum");
  // creo la finestra di SFML
  window.setFramerateLimit(fps);
  window.setPosition(sf::Vector2i(700, 200));

  sf::Vector2f window_size(window.getSize());
  // getsize prende width e height della window

  sf::View view{sf::Vector2f{0., 0.}, window_size};
  window.setView(view);
  // sf::View permette di cambiare l'origine del sistema di riferimento, il
  // primo vettore è l'origine, il secondo è la size della window

  // creo gli assi cartesiani
  sf::Vertex x_axis[] = {sf::Vertex(sf::Vector2f(-10000, 0.)),
                         sf::Vertex(sf::Vector2f(10000, 0.))};
  sf::Vertex y_axis[] = {sf::Vertex(sf::Vector2f(0., -10000)),
                         sf::Vertex(sf::Vector2f(0, 10000))};

  bool start = false;
  // per far partire l'evoluzione
  bool first = true;
  // per far stampare a schermo la condizione iniziale

  std::cout << "----------------- fine init ----------------- \n";

  while (window.isOpen()) {
    window.setKeyRepeatEnabled(true);
    // permette di "ripremere" il pulsante tenendolo premuto

    sf::Event event;
    while (window.pollEvent(event)) {
      // comandi per variare alcune grandezze in real-time

      if (event.type == sf::Event::Closed) window.close();
      /*if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Space)
        window.close();
        */
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Enter) {
        start = true;
        first = false;
        std::cout << "partito\n";
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Escape) {
        start = false;
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::D)
        ++steps;
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::A && steps != 0)
        --steps;
    }

    // ---------------- FIRST ----------------

    if (first) {
      // disegno la condizione iniziale e le varie stringhe finche non premo
      // invio
      window.clear(sf::Color::Black);

      sf::Vertex seg0[] = {
          sf::Vertex(sf::Vector2f(fixed.pos().x(), -fixed.pos().y())),
          sf::Vertex(
              sf::Vector2f(pendulum[0].pos().x(), -pendulum[0].pos().y()))};
      // vertice che collega il fixed con il primo punto del pendolo

      window.draw(seg0, 2, sf::Lines);

      for (int i = 0; i != pendulum.size(); ++i) {
        if (i != pendulum.size() - 1) {
          sf::Vertex seg[] = {
              sf::Vertex(
                  sf::Vector2f(pendulum[i].pos().x(), -pendulum[i].pos().y())),
              sf::Vertex(sf::Vector2f(pendulum[i + 1].pos().x(),
                                      -pendulum[i + 1].pos().y()))};
          window.draw(seg, 2, sf::Lines);
          pendulum[i].draw(window);
        } else {
          pendulum[i].draw(window);
        }
      }

      window.draw(x_axis, 2, sf::Lines);
      window.draw(y_axis, 2, sf::Lines);

      fixed.setFillColor(sf::Color::Magenta);
      fixed.setRadius(6);
      fixed.draw(window);

      window.display();
    }

    //---------------- START ----------------

    if (start) {
      // se premo invio parte la simulazione
      window.clear(sf::Color::Black);

      print("chiamata evolve nel main", 2);
      auto evolved_pendulum = evolve(pendulum, fixed, steps, h);

      sf::Vertex seg0[] = {
          sf::Vertex(sf::Vector2f(fixed.pos().x(), -fixed.pos().y())),
          sf::Vertex(
              sf::Vector2f(pendulum[0].pos().x(), -pendulum[0].pos().y()))};
      // vertice che collega il fixed con il primo punto del pendolo
      window.draw(seg0, 2, sf::Lines);

      for (int i = 0; i != evolved_pendulum.size(); ++i) {
        if (i != evolved_pendulum.size() - 1) {
          sf::Vertex seg[] = {
              sf::Vertex(sf::Vector2f(evolved_pendulum[i].pos().x(),
                                      -evolved_pendulum[i].pos().y())),
              sf::Vertex(sf::Vector2f(evolved_pendulum[i + 1].pos().x(),
                                      -evolved_pendulum[i + 1].pos().y()))};

          window.draw(seg, 2, sf::Lines);
          evolved_pendulum[i].draw(window);

          /*
             std::cout << "\nnel main \n";
            std::cout << "m1_xy = (" << pendulum[i].pos().x() << ", "
                      << pendulum[i].pos().y() / 100 << ") \n";
            std::cout << "m2_xy = (" << pendulum[i].pos().x() / 100 << ", "
                      << pendulum[i].pos().y() / 100 << ") \n";
          */
        } else {
          evolved_pendulum[i].draw(window);
        }
      }

      fixed.setFillColor(sf::Color::Magenta);
      fixed.setRadius(6);

      window.draw(x_axis, 2, sf::Lines);
      window.draw(y_axis, 2, sf::Lines);
      fixed.draw(window);

      window.display();
      start = !start;
    }
  }
}