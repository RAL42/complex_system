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
  int NoPM = 1;
  srand(time(NULL));

  std::cout << "h = " << h << ' ';
  auto steps_per_evolution = 2;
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

  unsigned const display_width = 0.6 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.6 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "ENERGY of RK4 Spring double pendulum");
  // creo la finestra di SFML
  window.setFramerateLimit(60);

  sf::Vector2f window_size(window.getSize());
  // getsize prende width e height della window
  window.setPosition(sf::Vector2i(600, 300));

  sf::View view{sf::Vector2f{static_cast<float>(window_size.x * 0.5 - 20),
                             -(static_cast<float>(window_size.y * 0.5 - 20))},
                window_size};
  window.setView(view);

  // creo gli assi cartesiani
  sf::RectangleShape x_axis(sf::Vector2f(1000000, 2));
  x_axis.setOrigin(sf::Vector2f(1000000 * 0.5, 1));
  x_axis.setPosition(sf::Vector2f(0, 0));
  x_axis.setFillColor(sf::Color::Red);

  sf::RectangleShape y_axis(sf::Vector2f(2, 1000));
  y_axis.setOrigin(sf::Vector2f(1, 1000 * 0.5));
  y_axis.setPosition(sf::Vector2f(0, 0));
  y_axis.setFillColor(sf::Color::Cyan);
  //

  bool start = false;
  // per far partire l'evoluzione
  bool first = true;
  // per far stampare a schermo la condizione iniziale
  auto Grey = sf::Color(50, 50, 50);

  int counter = 0;
  float time = 0;

  float R2medio = 0;
  int n = 0;
  std::ofstream out("energies.txt");

  //---------------------        INIZIO LOOP        ---------------------

  while (window.isOpen()) {
    window.setKeyRepeatEnabled(true);
    // permette di "ripremere" il pulsante tenendolo premuto

    sf::Event event;
    while (window.pollEvent(event)) {
      // comandi per variare alcune grandezze in real-time

      if (event.type == sf::Event::Closed) window.close();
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
          event.key.code == sf::Keyboard::Right) {
        view.move(sf::Vector2f(50, 0));
        window.setView(view);
        window.clear(Grey);
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Left) {
        view.move(sf::Vector2f(-50, 0));
        window.setView(view);
        window.clear(Grey);
      }
    }

    if (first) {
      // disegno la condizione iniziale e le varie stringhe finche non premo
      // invio

      window.clear(Grey);

      window.draw(x_axis);
      // window.draw(x_arrow);
      window.draw(y_axis);
      //  window.draw(y_arrow);
      window.display();
    }

    if (start && counter < 50000) {
      // se premo invio parte la simulazione
      // window.clear(Grey);

      // disegno la griglia
      {
        // griglia verticale
        for (int i = 0; i < 2 * window_size.x; i += 50) {
          sf::Vertex x_grid[] = {sf::Vertex(sf::Vector2f(i, -10000 / 2)),
                                 sf::Vertex(sf::Vector2f(i, 10000 / 2))};
          window.draw(x_grid, 2, sf::Lines);
        }
        for (int i = 0; i > -2 * window_size.x; i -= 50) {
          sf::Vertex x_grid[] = {sf::Vertex(sf::Vector2f(i, -10000 / 2)),
                                 sf::Vertex(sf::Vector2f(i, 10000 / 2))};
          window.draw(x_grid, 2, sf::Lines);
        }

        // griglia orizzontale
        for (int i = 0; i < 2 * window_size.y; i += 50) {
          sf::Vertex y_grid[] = {sf::Vertex(sf::Vector2f(-10000, i)),
                                 sf::Vertex(sf::Vector2f(10000, i))};
          window.draw(y_grid, 2, sf::Lines);
        }
        for (int i = 0; i > -2 * window_size.y; i -= 50) {
          sf::Vertex y_grid[] = {sf::Vertex(sf::Vector2f(-10000, i)),
                                 sf::Vertex(sf::Vector2f(10000, i))};
          window.draw(y_grid, 2, sf::Lines);
        }
      }

      std::cout << "\ncounter" << counter << '\n';

      // Aggiorno le posizioni
      for (int i{0}; i != steps_per_evolution; ++i) {
        points.update(h);
        ++counter;
      }

      // Disegno i punti e i segmenti

      time += h;

      double Total_Kinetic_Energy{};
      for (auto& point : points) {
        Total_Kinetic_Energy += point.kineticEnergy();
      };
      sf::CircleShape kin_point;
      kin_point.setRadius(1.5);
      kin_point.setFillColor(sf::Color::Red);
      kin_point.setOrigin(kin_point.getRadius(), kin_point.getRadius());
      kin_point.setPosition(
          sf::Vector2f(time * 15, -Total_Kinetic_Energy * 0.1));
      window.draw(kin_point);
      std::cout << "(t, kin en) = (" << time << ", " << Total_Kinetic_Energy
                << ") \n";

      double Total_Potential_Energy{};
      for (auto& point : points) {
        Total_Potential_Energy += point.potentialEnergy(points.state());
      };
      sf::CircleShape pot_point;
      pot_point.setRadius(1.5);
      pot_point.setFillColor(sf::Color::Cyan);
      pot_point.setOrigin(pot_point.getRadius(), pot_point.getRadius());
      pot_point.setPosition(
          sf::Vector2f(time * 15, -Total_Potential_Energy * 0.0001));
      window.draw(pot_point);
      std::cout << "(t, pot en) = (" << time << ", " << Total_Potential_Energy
                << ") \n";

      /*double Total_Extensive_Energy{};
      for (int i = 0; i < points.size(); ++i) {
        Total_Potential_Energy += points[i].extensiveEnergy(points, i);
      };

      sf::CircleShape ext_point;
      ext_point.setRadius(1.5);
      ext_point.setFillColor(sf::Color::Cyan);
      ext_point.setOrigin(ext_point.getRadius(), ext_point.getRadius());
      ext_point.setPosition(
          sf::Vector2f(time * 25, -Total_Extensive_Energy * 0.1));
      window.draw(pot_point);
      std::cout << "(t, ext en) = (" << time << ", " << Total_Extensive_Energy
                << ") \n";
*/

      auto Total_energy = Total_Kinetic_Energy +
                          Total_Potential_Energy;  //+ Total_Extensive_Energy;
      sf::CircleShape tot_point;
      tot_point.setRadius(1.5);
      tot_point.setFillColor(sf::Color::White);
      tot_point.setOrigin(tot_point.getRadius(), tot_point.getRadius());
      tot_point.setPosition(sf::Vector2f(time * 15, -Total_energy));
      window.draw(tot_point);

      std::cout << "(t, tot en) = (" << time << ", " << Total_energy << ") \n";

      if (std::isfinite(Total_energy)) {
        if (out.is_open()) out << time << ' ' << Total_energy << '\n';
      }

      window.draw(x_axis);
      // window.draw(x_arrow);
      window.draw(y_axis);
      //  window.draw(y_arrow);

      window.display();

      //  start = false;
    }
  }
}