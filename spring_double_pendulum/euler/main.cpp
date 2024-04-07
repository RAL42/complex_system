#include <cassert>
#include <numeric>
#include <sstream>

#include "chain.hpp"
/*
  Fonte della funzione std::string to_string_with_precision:
  https://stackoverflow.com/questions/16605967/set-precision-of-stdto-string-when-converting-doubleing-point-values
*/

auto evolve(Chain& chain, int steps_per_evolution, const double h) {
  for (int i{0}; i != steps_per_evolution; ++i) {
    chain.evolve(h);
  }
  return chain.state();
}

std::string to_string_with_precision(const double a_value, const int n = 1) {
  // converte un double in string con n cifre decimali
  std::ostringstream out;
  out.precision(n);
  out << std::fixed << a_value;
  return std::move(out).str();
}

int main() {
  double mass{};
  // massa dei punti materiali
  double k{};
  // costante elastica della molla
  int NoPM{};
  // numero di elementi della chain
  double total_length{300};
  // lunghezza totale della corda
  double rest_length{};
  // raggio della chain nella posizione iniziale

  // chiedo in input i parametri principali
  std::cout << "Inserisci massa dei Punti Materiali \n";
  std::cin >> mass;
  if (std::cin.fail()) {
    throw std::runtime_error{"Incorrect Input"};
  };

  std::cout << "Inserisci la costante elastica k\n";
  std::cin >> k;
  if (std::cin.fail()) {
    throw std::runtime_error{"Incorrect Input"};
  };

  std::cout << "Inserisci un numero maggiore di 0 di punti materiali\n";
  std::cin >> NoPM;
  if (std::cin.fail()) {
    throw std::runtime_error{"Incorrect Input"};
  };

  /*std::cout << "Inserisci la lunghezza a riposo\n";
  std::cin >> rest_length;
  assert(rest_length >= 0.);
  if (std::cin.fail()) {
    throw std::runtime_error{"Incorrect Input"};
  };*/

  rest_length = total_length / NoPM;

  Hooke spring{k, rest_length};

  Chain chain{spring, mass, NoPM};

  std::cout << "m=" << mass << " k=" << k << " NoPM=" << NoPM << '\n';
  std::cout << "lunghezza a riposo : " << rest_length << '\n';

  // auto const h{2 * 3.14 / (3 * k)};
  auto const h{0.001};
  // incremento
  std::cout << "h = " << h << '\n';
  auto steps_per_evolution{50};
  std::cout << "steps_per_evolution = " << steps_per_evolution << '\n';
  // parametro che permette di disegnare la chain dopo un tot di steps

  unsigned const display_width = 0.5 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.5 * sf::VideoMode::getDesktopMode().height;

  // crea le varie stringhe delle variabili da stampare a schermo
  sf::Font font;
  font.loadFromFile("./font/04B_30__.TTF");
  sf::Text string_steps;
  sf::Text string_NoPM;
  sf::Text string_k;
  sf::Text string_Kinetic_Energy;
  sf::Text string_Potential_Energy;
  sf::Text string_Total_Energy;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "Chain Evolution");
  // creo la finestra di SFML
  window.setFramerateLimit(60);

  sf::Vector2f window_size(window.getSize());
  // getsize prende width e height della window
  window.setPosition(sf::Vector2i(600, 300));

  sf::View view{sf::Vector2f{0, 0}, window_size};
  window.setView(view);
  // sf::View permette di cambiare l'origine del sistema di riferimento, il
  // primo vettore è l'origine, il secondo è la size della window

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

  string_Kinetic_Energy.setFont(font);
  string_Kinetic_Energy.setCharacterSize(window_size.y * 0.03);
  string_Kinetic_Energy.setFillColor(sf::Color::White);
  string_Kinetic_Energy.setPosition(-window_size.x * .40, -window_size.y * .38);

  string_Potential_Energy.setFont(font);
  string_Potential_Energy.setCharacterSize(window_size.y * 0.03);
  string_Potential_Energy.setFillColor(sf::Color::White);
  string_Potential_Energy.setPosition(-window_size.x * .40,
                                      -window_size.y * .33);

  string_Total_Energy.setFont(font);
  string_Total_Energy.setCharacterSize(window_size.y * 0.03);
  string_Total_Energy.setFillColor(sf::Color::White);
  string_Total_Energy.setPosition(-window_size.x * .40, -window_size.y * .27);

  // creo gli assi cartesiani
  sf::Vertex x_axis[] = {sf::Vertex(sf::Vector2f(-window_size.x, 0)),
                         sf::Vertex(sf::Vector2f(window_size.x, 0))};
  sf::Vertex y_axis[] = {sf::Vertex(sf::Vector2f(0, -window_size.y / 2)),
                         sf::Vertex(sf::Vector2f(0, window_size.y / 2))};

  bool start = false;
  // per far partire l'evoluzione
  bool first = true;
  // per far stampare a schermo la condizione iniziale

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
          event.key.code == sf::Keyboard::Q) {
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
        chain.add_point();
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::R && chain.size() > 2)
        chain.rem_point();
    }

    if (first) {
      // disegno la condizione iniziale e le varie stringhe finche non premo
      // invio

      window.clear(sf::Color::Black);

      string_k.setString("k is " + to_string_with_precision(k));
      window.draw(string_k);

      string_NoPM.setString("NoPM is " + to_string_with_precision(NoPM));
      window.draw(string_NoPM);

      string_steps.setString("steps are " +
                             to_string_with_precision(steps_per_evolution));
      window.draw(string_steps);

      // calcolo le varie energie, le riscalo, e poi le stampo a schermo
      double Total_Kinetic_Energy{};
      Total_Kinetic_Energy = chain.kin_energy() * .000001;
      string_Kinetic_Energy.setString(
          "Kinetic energy is " +
          to_string_with_precision(Total_Kinetic_Energy));
      window.draw(string_Kinetic_Energy);

      double Total_Potential_Energy{};
      Total_Potential_Energy = chain.pot_energy() * .000001;
      string_Potential_Energy.setString(
          "Potential energy is " +
          to_string_with_precision(Total_Potential_Energy));
      window.draw(string_Potential_Energy);

      auto Total_energy = Total_Kinetic_Energy + Total_Potential_Energy;
      string_Total_Energy.setString("Total energy is " +
                                    to_string_with_precision(Total_energy));
      window.draw(string_Total_Energy);

      sf::Vertex seg0[] = {
          sf::Vertex(sf::Vector2f(chain[0].pos().x(), -chain[0].pos().y())),
          sf::Vertex(sf::Vector2f(chain[1].pos().x(), -chain[1].pos().y()))};
      // vertice che collega il fixed con il primo punto del pendolo

      window.draw(seg0, 2, sf::Lines);

      for (int i = 0; i != chain.size(); ++i) {
        if (i != chain.size() - 1) {
          sf::Vertex seg[] = {
              sf::Vertex(sf::Vector2f(chain[i].pos().x(), -chain[i].pos().y())),
              sf::Vertex(sf::Vector2f(chain[i + 1].pos().x(),
                                      -chain[i + 1].pos().y()))};
          window.draw(seg, 2, sf::Lines);
          chain[i].draw(window);
        } else {
          chain[i].draw(window);
        }
      }

      for (size_t i = 0; i != chain.size(); ++i) {
        chain[i].draw(window);
      }

      window.draw(x_axis, 2, sf::Lines);
      window.draw(y_axis, 2, sf::Lines);

      window.display();
    }
    if (start) {
      // se premo invio parte la simulazione
      window.clear(sf::Color::Black);

      string_NoPM.setString("k is " + to_string_with_precision(k));
      window.draw(string_k);

      string_NoPM.setString("NoPM is " + to_string_with_precision(NoPM));
      window.draw(string_NoPM);

      string_steps.setString("steps are " +
                             to_string_with_precision(steps_per_evolution));
      window.draw(string_steps);

      // calcolo le varie energie, le riscalo, e poi le stampo a schermo
      double Total_Kinetic_Energy{};
      Total_Kinetic_Energy = chain.kin_energy() * .000001;
      string_Kinetic_Energy.setString(
          "Kinetic energy is " +
          to_string_with_precision(Total_Kinetic_Energy));
      window.draw(string_Kinetic_Energy);

      double Total_Potential_Energy{};
      Total_Potential_Energy = chain.pot_energy() * .000001;
      string_Potential_Energy.setString(
          "Potential energy is " +
          to_string_with_precision(Total_Potential_Energy));
      window.draw(string_Potential_Energy);

      auto Total_energy = Total_Kinetic_Energy + Total_Potential_Energy;
      string_Total_Energy.setString("Total energy is " +
                                    to_string_with_precision(Total_energy));
      window.draw(string_Total_Energy);

      auto const state = evolve(chain, steps_per_evolution, h);
      // calcola l'evoluzione della chain e restituisce la chain evoluta dopo
      // steps_per_evolution

      sf::Vertex seg0[] = {
          sf::Vertex(sf::Vector2f(chain[0].pos().x(), -chain[0].pos().y())),
          sf::Vertex(sf::Vector2f(chain[1].pos().x(), -chain[1].pos().y()))};
      // vertice che collega il fixed con il primo punto del pendolo

      window.draw(seg0, 2, sf::Lines);

      for (int i = 0; i != chain.size(); ++i) {
        if (i != chain.size() - 1) {
          sf::Vertex seg[] = {
              sf::Vertex(sf::Vector2f(chain[i].pos().x(), -chain[i].pos().y())),
              sf::Vertex(sf::Vector2f(chain[i + 1].pos().x(),
                                      -chain[i + 1].pos().y()))};
          window.draw(seg, 2, sf::Lines);
          chain[i].draw(window);
        } else {
          chain[i].draw(window);
        }
      }

      for (size_t i = 0; i != chain.size(); ++i) {
        chain[i].draw(window);
      }

      window.draw(x_axis, 2, sf::Lines);
      window.draw(y_axis, 2, sf::Lines);

      window.display();
    }
  }
}