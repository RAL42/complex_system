#include <cassert>
#include <numeric>
#include <sstream>

#include "chain.hpp"
/*
  Fonte della funzione std::string to_string_with_precision:
  https://stackoverflow.com/questions/16605967/set-precision-of-stdto-string-when-converting-doubleing-point-values
*/

// E' un main con i parametri già iniziati, così ogni volta non devo rimetterli

void evolve(Chain& chain, int steps_per_evolution, const double h) {
  for (int i{0}; i != steps_per_evolution; ++i) {
    chain.evolve(h);
  }
}

std::string to_string_with_precision(const double a_value, const int n = 1) {
  // converte un double in string con n cifre decimali
  std::ostringstream out;
  out.precision(n);
  out << std::fixed << a_value;
  return std::move(out).str();
}

int main() {
  double mass{1};
  // massa dei punti materiali
  double k{1};
  // costante elastica della molla
  int NoPM{1};
  // numero di elementi della chain
  double rest_length{70};
  // raggio della chain nella posizione iniziale

  Hooke spring{k, rest_length};

  Chain chain{spring, mass, NoPM};

  std::cout << "m=" << mass << " k=" << k << " NoPM=" << NoPM << '\n';
  std::cout << "lunghezza a riposo : " << rest_length << '\n';

  // auto const h{2 * 3.14 / (4 * k)};
  auto const h{0.01};
  //    incremento
  std::cout << "h = " << h << '\n';
  auto steps_per_evolution{1};
  std::cout << "steps_per_evolution = " << steps_per_evolution << '\n';
  // parametro che permette di disegnare la chain dopo un tot di steps

  float const display_width = 0.5 * sf::VideoMode::getDesktopMode().width;
  float const display_height = 0.5 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "RK4 Spring double pendulum");
  // creo la finestra di SFML
  window.setFramerateLimit(60);

  sf::Vector2f window_size(window.getSize());
  // getsize prende width e height della window
  window.setPosition(sf::Vector2i(600, 300));

  sf::View view{sf::Vector2f{static_cast<float>(window_size.x * 0.5 - 20),
                             -(static_cast<float>(window_size.y * 0.5 - 20))},
                window_size};
  window.setView(view);
  // sf::View permette di cambiare l'origine del sistema di riferimento, il
  // primo vettore è l'origine, il secondo è la size della window

  // creo gli assi cartesiani
  sf::RectangleShape x_axis(sf::Vector2f(10000, 2));
  x_axis.setOrigin(sf::Vector2f(10000 * 0.5, 1));
  x_axis.setPosition(sf::Vector2f(0, 0));
  x_axis.setFillColor(sf::Color::Red);

  sf::RectangleShape y_axis(sf::Vector2f(2, 10000));
  y_axis.setOrigin(sf::Vector2f(1, 10000 * 0.5));
  y_axis.setPosition(sf::Vector2f(0, 0));
  y_axis.setFillColor(sf::Color::Cyan);
  //

  bool start = true;
  // per far partire l'evoluzione
  bool first = true;
  // per far stampare a schermo la condizione iniziale
  auto Grey = sf::Color(50, 50, 50);

  int counter = 0;
  float time = 0;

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
          event.key.code == sf::Keyboard::L) {
        start = false;
        first = true;
        chain.restart();
        std::cout << "Restarted \n";
      }  // RESTART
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
          event.key.code == sf::Keyboard::Down && steps_per_evolution > 101)
        steps_per_evolution -= 100;
      //
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::P) {
        std::cout << "prima di aggiungere" << '\n';
        chain.add_point();
        std::cout << "dopo averlo aggiunto" << '\n';
        // start = false;
        std::cout << "chain size = " << chain.size() << '\n';
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::O && chain.size() > 2)
        chain.rem_point();
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Right) {
        view.move(sf::Vector2f(50, 0));
        window.setView(view);
        window.clear(Grey);
      }
    }

    if (first) {
      time = 0;
      counter = 0;
      window.clear(Grey);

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
      // calcolo le varie energie, le riscalo, e poi le stampo a schermo

      window.draw(x_axis);
      //  window.draw(x_arrow);
      window.draw(y_axis);
      //  window.draw(y_arrow);

      window.display();
      first = false;
    }
    //
    //
    //
    if (start && counter < 50000) {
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
      ++counter;

      evolve(chain, steps_per_evolution, h);
      // calcola l'evoluzione della chain e restituisce la chain evoluta dopo
      // steps_per_evolution

      double Total_Kinetic_Energy{};
      Total_Kinetic_Energy = chain.kin_energy();
      sf::CircleShape kin_point;
      kin_point.setRadius(1.5);
      kin_point.setFillColor(sf::Color::Red);
      kin_point.setOrigin(kin_point.getRadius(), kin_point.getRadius());
      kin_point.setPosition(sf::Vector2f(time * 50, -Total_Kinetic_Energy * 0.5));
      window.draw(kin_point);
      std::cout << "(t, kin en) = (" << time << ", " << Total_Kinetic_Energy
                << ") \n";

      double Total_Potential_Energy{};
      Total_Potential_Energy = chain.pot_energy();
      sf::CircleShape pot_point;
      pot_point.setRadius(1.5);
      pot_point.setFillColor(sf::Color::Cyan);
      pot_point.setOrigin(pot_point.getRadius(), pot_point.getRadius());
      pot_point.setPosition(sf::Vector2f(time * 50, -Total_Potential_Energy* 0.5));
      window.draw(pot_point);
      std::cout << "(t, pot en) = (" << time << ", " << Total_Potential_Energy
                << ") \n";

      auto Total_energy = Total_Kinetic_Energy + Total_Potential_Energy;
      sf::CircleShape tot_point;
      tot_point.setRadius(1.5);
      tot_point.setFillColor(sf::Color::White);
      tot_point.setOrigin(tot_point.getRadius(), tot_point.getRadius());
      tot_point.setPosition(sf::Vector2f(time * 50, -Total_energy* 0.5));
      window.draw(tot_point);
      std::cout << "(t, tot en) = (" << time << ", " << Total_energy << ") \n";

      time += h;

      window.draw(x_axis);
      // window.draw(x_arrow);
      window.draw(y_axis);
      //  window.draw(y_arrow);

      window.display();
    }
  }
}