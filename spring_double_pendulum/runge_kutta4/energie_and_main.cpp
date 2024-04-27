#include <sstream>

#include "lib.hpp"

std::string to_string_with_precision(const double a_value, const int n = 1) {
  // converte un double in string con n cifre decimali
  std::ostringstream out;
  out.precision(n);
  out << std::fixed << a_value;
  return std::move(out).str();
}

int main() {
  const float ropeLength = 50.f;

  auto const h{0.01};
  int NoPM = 3;

  std::cout << "h = " << h << ' ';
  auto steps_per_evolution{1};
  std::cout << "steps_per_evolution = " << steps_per_evolution << '\n';

  std::vector<Point> points;

  points.emplace_back(0, 0, 1.f);
  std::cout << "punto 0 = (" << points[0].position.x << ", "
            << points[0].position.y << ")\n";

  for (int i = 0; i < NoPM; ++i) {
    points.emplace_back((i + 1) * ropeLength, 0, 1.f);
    std::cout << "punto " << i + 1 << " = (" << points[i + 1].position.x << ", "
              << points[i].position.y << ")\n";
  }

  std::cout << "size = " << points.size() << '\n';

  //---------------------    COSE SFML GENERICHE    ---------------------

  unsigned const display_width = 0.6 * sf::VideoMode::getDesktopMode().width;
  unsigned const display_height = 0.6 * sf::VideoMode::getDesktopMode().height;

  sf::RenderWindow window(sf::VideoMode(display_width, display_height),
                          "ENERGY of RK4 Spring double pendulum");
  // creo la finestra di SFML
  window.setFramerateLimit(60);

  sf::Vector2f window_size(window.getSize());
  // getsize prende width e height della window
  window.setPosition(sf::Vector2i(600, 300));

  //---------------------    COSE SFML finestra PENDOLO    ---------------------

  sf::View view_main{sf::Vector2f{0, 0}, window_size};
  window.setView(view_main);

  // creo gli assi cartesiani
  sf::Vertex x_axis_main[] = {sf::Vertex(sf::Vector2f(-window_size.x, 0)),
                              sf::Vertex(sf::Vector2f(window_size.x, 0))};
  sf::Vertex y_axis_main[] = {sf::Vertex(sf::Vector2f(0, -window_size.y / 2)),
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

  //---------------------     COSE SFML finestra GRAFICI   ---------------------

  sf::View view_energie{
      sf::Vector2f{static_cast<float>(window_size.x * 0.5 - 20),
                   -(static_cast<float>(window_size.y * 0.5 - 20))},
      window_size};

  window.setView(view_energie);
  view_energie.setViewport(sf::FloatRect(0.65f, 0.f, 0.25f, 0.25f));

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
        view_energie.move(sf::Vector2f(50, 0));
        window.setView(view_energie);
        window.clear(Grey);
      }
      if (event.type == sf::Event::KeyPressed &&
          event.key.code == sf::Keyboard::Left) {
        view_energie.move(sf::Vector2f(-50, 0));
        window.setView(view_energie);
        window.clear(Grey);
      }
    }

    if (first) {
      window.clear(Grey);

      // prima disegno sul main
      window.setView(view_main);

      string_k.setString("k is " + to_string_with_precision(k));
      window.draw(string_k);

      string_NoPM.setString("NoPM is " + to_string_with_precision(NoPM));
      window.draw(string_NoPM);

      string_steps.setString("steps are " +
                             to_string_with_precision(steps_per_evolution));
      window.draw(string_steps);

      for (int i = 0; i < points.size(); ++i) {
        if (i != points.size() - 1) {
          sf::Vertex line[] = {
              sf::Vertex(
                  sf::Vector2f(points[i].position.x, -points[i].position.y)),
              sf::Vertex(sf::Vector2f(points[i + 1].position.x,
                                      -points[i + 1].position.y))};
          window.draw(line, 2, sf::Lines);
          sf::CircleShape s;
          s.setRadius(5);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));

          window.draw(s);
        } else {
          sf::CircleShape s;
          s.setRadius(5);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));

          window.draw(s);
        };
      }

      window.draw(x_axis_main, 2, sf::Lines);
      window.draw(y_axis_main, 2, sf::Lines);

      // -----
      // dissegno le cose dei grafici
      window.setView(view_energie);
      window.draw(x_axis);
      // window.draw(x_arrow);
      window.draw(y_axis);
      //  window.draw(y_arrow);
      window.display();
    }

    if (start && counter < 2000) {
      // prima disegno sul main
      window.setView(view_main);
      window.clear(Grey);

      string_NoPM.setString("k is " + to_string_with_precision(k));
      window.draw(string_k);

      string_NoPM.setString("NoPM is " + to_string_with_precision(NoPM));
      window.draw(string_NoPM);

      string_steps.setString("steps are " +
                             to_string_with_precision(steps_per_evolution));
      window.draw(string_steps);

      std::cout << "\ncounter" << counter << '\n';
      ++counter;

      // Aggiorno le posizioni
      for (int i{0}; i != steps_per_evolution; ++i) {
        for (auto it = std::next(points.begin()); it != points.end(); ++it) {
          std::cout << "it = (" << it->position.x << ", " << it->position.y
                    << ") \n";

          it->update(h, points);
          std::cout << "dopo it->update\n\n";
        }
      }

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
          s.setRadius(5);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));

          window.draw(s);
        } else {
          //  std::cout << "fuori dall'if, nell'else \n";
          sf::CircleShape s;
          s.setRadius(5);
          s.setOrigin(s.getRadius(), s.getRadius());
          s.setPosition(
              sf::Vector2f(points[i].position.x, -points[i].position.y));

          window.draw(s);
        };
      }
      window.draw(x_axis_main, 2, sf::Lines);
      window.draw(y_axis_main, 2, sf::Lines);

      // ------
      // dissegno le cose dei grafici
      window.setView(view_energie);

      std::cout << "\ncounter" << counter << '\n';
      ++counter;

      // Aggiorno le posizioni
      for (int i{0}; i != steps_per_evolution; ++i) {
        for (auto it = std::next(points.begin()); it != points.end(); ++it) {
          std::cout << "it = (" << it->position.x << ", " << it->position.y
                    << ") \n";

          it->update(h, points);
          std::cout << "dopo it->update\n\n";
        }
      }

      double Total_Kinetic_Energy{};
      for (auto& point : points) {
        Total_Kinetic_Energy += point.kineticEnergy();
      };
      sf::CircleShape kin_point;
      kin_point.setRadius(1.5);
      kin_point.setFillColor(sf::Color::Red);
      kin_point.setOrigin(kin_point.getRadius(), kin_point.getRadius());
      kin_point.setPosition(
          sf::Vector2f(time * 50, -Total_Kinetic_Energy * 0.1));
      window.draw(kin_point);
      std::cout << "(t, kin en) = (" << time << ", " << Total_Kinetic_Energy
                << ") \n";

      double Total_Potential_Energy{};
      for (auto& point : points) {
        Total_Potential_Energy += point.potentialEnergy(points);
      };
      sf::CircleShape pot_point;
      pot_point.setRadius(1.5);
      pot_point.setFillColor(sf::Color::Cyan);
      pot_point.setOrigin(pot_point.getRadius(), pot_point.getRadius());
      pot_point.setPosition(
          sf::Vector2f(time * 50, -Total_Potential_Energy * 0.1));
      window.draw(pot_point);
      std::cout << "(t, pot en) = (" << time << ", " << Total_Potential_Energy
                << ") \n";

      auto Total_energy = Total_Kinetic_Energy + Total_Potential_Energy;
      sf::CircleShape tot_point;
      tot_point.setRadius(1.5);
      tot_point.setFillColor(sf::Color::White);
      tot_point.setOrigin(tot_point.getRadius(), tot_point.getRadius());
      tot_point.setPosition(sf::Vector2f(time * 50, -Total_energy));
      window.draw(tot_point);
      std::cout << "(t, tot en) = (" << time << ", " << Total_energy << ") \n";

      time += h;

      window.draw(x_axis);
      // window.draw(x_arrow);
      window.draw(y_axis);
      //  window.draw(y_arrow);

      window.display();

      //  start = false;
    }
  }
}