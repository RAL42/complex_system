#include <time.h>  // So we can use time() function

#include <fstream>  // Include the file stream library
#include <sstream>

#include "lib_finale.hpp"

std::string to_string_with_precision(const double a_value, const int n = 1) {
  // converte un double in string con n cifre decimali
  std::ostringstream out;
  out.precision(n);
  out << std::fixed << a_value;
  return std::move(out).str();
}

int main() {
  int NoPM = 10;
  srand(time(NULL));

  std::cout << "h = " << h << ' ';
  auto steps_per_evolution = 1;
  std::cout << "steps_per_evolution = " << steps_per_evolution << '\n';

  Points points;

  points.push_back(Point(0, 0, 1.f));
  std::cout << "punto 0 = (" << points[0].position.x << ", "
            << points[0].position.y << ")\n";

  for (int i = 0; i < NoPM; ++i) {
    points.push_back(Point((i + 1) * points[0].ropeLength, 0, 1.f));
    std::cout << "punto " << i + 1 << " = (" << points[i + 1].position.x << ", "
              << points[i].position.y << ")\n";
  }

  /*float rand_x = rand() % 2;
  float rand_y = rand() % 2;
  float sign_x;
  float sign_y;

  if (rand_x == 1) {
    sign_x = 1;
  } else if (rand_x == 0) {
    sign_x = -1;
  }

  if (rand_y == 1) {
    sign_y = 1;
  } else if (rand_y == 0) {
    sign_y = -1;
  }

  for (int i = 0; i < NoPM; ++i) {
    points.push_back(Point((i + 1) * (sign_x)*points[0].ropeLength / sqrt(2),
                           (i + 1) * sign_y * points[0].ropeLength / sqrt(2),
                           1.f));
    std::cout << "punto " << i + 1 << " = (" << points[i + 1].position.x << ", "
              << points[i].position.y << ")\n";
  }*/

  std::cout << "size = " << points.size() << '\n';

  //---------------------        COSE SFML        ---------------------

  unsigned const display_width = 0.7 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.7 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "RK4 Spring double pendulum");
  // creo la finestra di SFML
  window.setVerticalSyncEnabled(true);
  window.setFramerateLimit(60);

  sf::Vector2f window_size(window.getSize());
  // getsize prende width e height della window
  window.setPosition(sf::Vector2i(600, 300));

  sf::View view{sf::Vector2f{0, 0}, window_size};
  window.setView(view);

  // creo gli assi cartesiani
  sf::Vertex x_axis[] = {sf::Vertex(sf::Vector2f(-window_size.x, 0)),
                         sf::Vertex(sf::Vector2f(window_size.x, 0))};
  sf::Vertex y_axis[] = {sf::Vertex(sf::Vector2f(0, -window_size.y / 2)),
                         sf::Vertex(sf::Vector2f(0, window_size.y / 2))};

  sf::Text string_steps;
  sf::Text string_NoPM;
  sf::Text string_k;

  sf::Font font;
  font.loadFromFile("./font/04B_30__.TTF");

  string_NoPM.setFont(font);
  string_NoPM.setCharacterSize(window_size.y * 0.03);
  string_NoPM.setFillColor(sf::Color::White);
  string_NoPM.setPosition(window_size.x * .21, -window_size.y * .35);

  string_steps.setFont(font);
  string_steps.setCharacterSize(window_size.y * 0.03);
  string_steps.setFillColor(sf::Color::White);
  string_steps.setPosition(window_size.x * .21, -window_size.y * .38);

  string_k.setFont(font);
  string_k.setCharacterSize(window_size.y * 0.03);
  string_k.setFillColor(sf::Color::White);
  string_k.setPosition(window_size.x * .21, -window_size.y * .41);

  bool start = false;
  // per far partire l'evoluzione
  bool first = true;
  // per far stampare a schermo la condizione iniziale
  auto Grey = sf::Color(50, 50, 50);

  int counter = 0;

  float R2medio = 0;
  int n = 0;

  std::ofstream out("R2.txt");

  //---------------------        INIZIO LOOP        ---------------------

  while (window.isOpen()) {
    window.setKeyRepeatEnabled(true);
    // permette di "ripremere" il pulsante tenendolo premuto

    sf::Event event;
    while (window.pollEvent(event)) {
      // comandi per variare alcune grandezze in real-time

      if (event.type == sf::Event::Closed) {
        window.close();
        out.close();
      };
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Enter) {
        start = true;
        first = false;
        std::cout << "Partito \n";
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Escape) {
        start = false;
      }
      //
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::D)
        ++steps_per_evolution;
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::A && steps_per_evolution != 1)
        --steps_per_evolution;
      //
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Up)
        steps_per_evolution += 100;
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Down && steps_per_evolution > 100)
        steps_per_evolution -= 100;
      //
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::P) {
        ++NoPM;
        double dx = points[points.size() - 1].position.x -
                    points[points.size() - 2].position.x;
        double x = points[points.size() - 1].position.x + dx;
        double dy = points[points.size() - 1].position.y -
                    points[points.size() - 2].position.y;
        double y = points[points.size() - 1].position.y + dy;
        points.push_back(Point(x, y, 1.f));

        std::cout << "chain size = " << points.size() << '\n';
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::O && points.size() > 2) {
        --NoPM;
        points.rem_point();
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::L) {
        start = false;
        first = true;
        points.clear();
        points.push_back(Point(0, 0, 1.f));
        std::cout << "punto 0 = (" << points[0].position.x << ", "
                  << points[0].position.y << ")\n";

        for (int i = 0; i < NoPM; ++i) {
          points.push_back(Point((i + 1) * points[0].ropeLength, 0, 1.f));
          std::cout << "punto " << i + 1 << " = (" << points[i + 1].position.x
                    << ", " << points[i].position.y << ")\n";
        }
      }
    }

    if (first) {
      // disegno la condizione iniziale e le varie stringhe finche non premo
      // invio

      {
        window.clear(Grey);

        string_k.setString("k is " + to_string_with_precision(k));
        window.draw(string_k);

        string_NoPM.setString("NoPM is " + to_string_with_precision(NoPM));
        window.draw(string_NoPM);

        string_steps.setString("steps are " +
                               to_string_with_precision(steps_per_evolution));
        window.draw(string_steps);
      }

      for (int i = 0; i < points.size(); ++i) {
        if (i != points.size() - 1) {
          sf::Vertex line[] = {
              sf::Vertex(
                  sf::Vector2f(points[i].position.x, -points[i].position.y)),
              sf::Vertex(sf::Vector2f(points[i + 1].position.x,
                                      -points[i + 1].position.y))};
          window.draw(line, 2, sf::Lines);

          sf::CircleShape s;
          s.setRadius(radius);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));
          window.draw(s);

        } else {
          sf::CircleShape s;
          s.setRadius(radius);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));
          window.draw(s);
        };
      }

      window.draw(x_axis, 2, sf::Lines);
      window.draw(y_axis, 2, sf::Lines);

      window.display();
    }

    if (start) {
      window.clear(Grey);

      {
        string_NoPM.setString("k is " + to_string_with_precision(k));
        window.draw(string_k);

        string_NoPM.setString("NoPM is " + to_string_with_precision(NoPM));
        window.draw(string_NoPM);

        string_steps.setString("steps are " +
                               to_string_with_precision(steps_per_evolution));
        window.draw(string_steps);
      }

      ++counter;

      // Aggiorno le posizioni
      for (int i{0}; i != steps_per_evolution; ++i) {
        points.update(h);
        ++n;
        R2medio += (points.R2() - R2medio) / n;
        // if (out.is_open())
        //     out << n << ' ' << points.R2() << '\n';
      }
      std::cout << "\ncounter" << counter << '\n';
      std::cout << "<R^2> = " << R2medio << '\n';

      // Disegno i punti e i segmenti
      for (int i = 0; i < points.size(); ++i) {
        // std::cout << "i = " << i << '\n';
        if (i != points.size() - 1) {
          //  std::cout << "nell'if(i != size -1) \n";
          sf::Vertex line[] = {
              sf::Vertex(
                  sf::Vector2f(points[i].position.x, -points[i].position.y)),
              sf::Vertex(sf::Vector2f(points[i + 1].position.x,
                                      -points[i + 1].position.y))};
          window.draw(line, 2, sf::Lines);
          sf::CircleShape s;
          s.setRadius(radius);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));

          window.draw(s);
        } else {
          //  std::cout << "fuori dall'if, nell'else \n";
          sf::CircleShape s;
          s.setRadius(radius);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));

          window.draw(s);
        };
      }

      window.draw(x_axis, 2, sf::Lines);
      window.draw(y_axis, 2, sf::Lines);

      window.display();

      //   start = false;
    }
  }
}