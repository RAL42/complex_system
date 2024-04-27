#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>

// Definizione della costante di gravità e costante elastica della molla
const float gravity = 9.81f;
const float k = 100;

// Definizione della classe per un punto materiale
class Point {
 public:
  sf::Vector2f position;
  sf::Vector2f velocity;
  float mass;

  Point(float x, float y, float m) : position(x, y), mass(m) {}

  // Metodo per aggiornare la posizione utilizzando l'algoritmo di Runge-Kutta 4
  void update(float dt, const std::vector<Point>& points) {
    sf::Vector2f k1v = acceleration(position, points) * dt;
    sf::Vector2f k2v = acceleration(position + k1v / 2.f, points) * dt;
    sf::Vector2f k3v = acceleration(position + k2v / 2.f, points) * dt;
    sf::Vector2f k4v = acceleration(position + k3v, points) * dt;

    velocity += (k1v + 2.f * k2v + 2.f * k3v + k4v) / 6.f;

    sf::Vector2f k1x = velocity * dt;
    sf::Vector2f k2x = (velocity + k1v / 2.f) * dt;
    sf::Vector2f k3x = (velocity + k2v / 2.f) * dt;
    sf::Vector2f k4x = (velocity + k3v) * dt;

    position += (k1x + 2.f * k2x + 2.f * k3x + k4x) / 6.f;
  }

 private:
  // Metodo per calcolare l'accelerazione in base alla posizione
  sf::Vector2f acceleration(const sf::Vector2f& pos,
                            const std::vector<Point>& points) const {
    // Simulazione della forza di gravità
    sf::Vector2f gravityForce(0.f, mass * gravity);

    // Forza elastica con il punto precedente
    sf::Vector2f springForcePrev(0.f, 0.f);
    if (this != &points.front()) {
      sf::Vector2f prevPos = (this - 1)->position;
      sf::Vector2f delta =
          pos - prevPos;  // Calcola il vettore differenza tra le posizioni
      float springLength = std::hypot(
          delta.x, delta.y);  // Calcola la lunghezza attuale della molla
      float displacement =
          springLength - ropeLength;  // Calcola la deformazione della molla
      sf::Vector2f springForce = -k * (delta / springLength) *
                                 displacement;  // Calcola la forza elastica
    }

    // Forza elastica con il punto successivo
    sf::Vector2f springForceNext(0.f, 0.f);
    if (this != &points.back()) {
      sf::Vector2f nextPos = (this + 1)->position;
      sf::Vector2f delta =
          pos - nextPos;  // Calcola il vettore differenza tra le posizioni
      float springLength = std::hypot(
          delta.x, delta.y);  // Calcola la lunghezza attuale della molla
      float displacement =
          springLength - ropeLength;  // Calcola la deformazione della molla
      sf::Vector2f springForce = -k * (delta / springLength) *
                                 displacement;  // Calcola la forza elastica
    }

    return gravityForce + springForcePrev + springForceNext;
  }

  // Lunghezza di riposo della molla
  static constexpr float ropeLength = 50.f;
};

int main() {
  // Dichiarazione della finestra di rendering
  sf::RenderWindow window(sf::VideoMode(800, 600), "Rope Simulation");
  window.setPosition(sf::Vector2i(600, 300));

  sf::Vector2f window_size(window.getSize());
  sf::View view{sf::Vector2f{0, 0}, window_size};
  window.setView(view);
  // Numero di punti nella corda
  const int numPoints = 5;

  // Lunghezza della corda
  const float ropeLength = 50.f;

  // Inizializzazione dei punti della corda
  std::vector<Point> points;
  for (int i = 0; i < numPoints; ++i) {
    points.emplace_back(50.f, i * ropeLength, 1.f);
    std::cout << "punto " << i << " = (" << points[i].position.x << ", "
              << points[i].position.y << ")\n";
  }

  // Fisso il primo punto
  points[0].mass = std::numeric_limits<float>::infinity();

  // Ciclo di gioco
  sf::Clock clock;
  while (window.isOpen()) {
    // Calcolo del tempo trascorso dall'ultimo frame
    float dt = clock.restart().asSeconds();

    // Gestione degli eventi
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) window.close();
    }

    // Aggiornamento della posizione dei punti
    for (auto& point : points) {
      point.update(dt, points);
    }

    // Disegno della corda
    window.clear();

    for (int i = 0; i < numPoints; ++i) {
      sf::Vertex line[] = {sf::Vertex(points[i].position),
                           sf::Vertex(points[i + 1].position)};
      window.draw(line, 2, sf::Lines);
      sf::CircleShape s;
      s.setRadius(8);
      s.setOrigin(s.getRadius(), s.getRadius());
      s.setPosition(points[i].position);

      window.draw(s);
    }

    sf::CircleShape s;
    s.setRadius(8);
    s.setFillColor(sf::Color::Green);
    s.setOrigin(s.getRadius(), s.getRadius());
    s.setPosition(sf::Vector2f(0, 0));
    window.draw(s);

    window.display();
  }

  return 0;
}
