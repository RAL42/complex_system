#include <SFML/Graphics.hpp>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>

// Definizione della costante di gravità e costante elastica della molla
const float gravity = 9.81f;
auto const h = 0.05;
const float k = 1000;

// Definizione della classe per un punto materiale
struct Point {
  sf::Vector2f position;
  sf::Vector2f velocity;
  float mass;
  // sf::Vector2f f_ext_prev;
  //  Lunghezza di riposo della molla
  static constexpr float ropeLength = 50.f;

  Point(float x, float y, float m) : position(x, y), mass(m) {
    // f_ext_prev = sf::Vector2f(0, 0);
  }

  // Metodo per calcolare l'accelerazione in base alla posizione
  sf::Vector2f acceleration(const sf::Vector2f& pos,
                            const std::vector<Point>& points) const {
    // -------------- Forza di gravità -------------
    sf::Vector2f gravityForce(0.f, -gravity);

    // -------------- Forze elastiche -------------

    // Forza elastica con il punto precedente
    sf::Vector2f x_prev = ((this - 1)->position) - pos;
    float x_prev_norm = std::sqrt(x_prev.x * x_prev.x + x_prev.y * x_prev.y);
    sf::Vector2f x_prev_versor = x_prev / x_prev_norm;

    sf::Vector2f springForcePrev =
        k / mass * x_prev_versor * (x_prev_norm - ropeLength);

    // Forza elastica con il punto successivo
    sf::Vector2f springForceNext(0.f, 0.f);
    if ((*this).position != points.back().position) {
      sf::Vector2f x_next = ((this + 1)->position) - pos;
      float x_next_norm = std::sqrt(x_next.x * x_next.x + x_next.y * x_next.y);
      sf::Vector2f x_next_versor = x_next / x_next_norm;

      springForceNext = k / mass * x_next_versor * (x_next_norm - ropeLength);
      std::cout << "spring_force_NEXT = (" << springForceNext.x << ", "
                << springForceNext.y << ") \n";

    } /* else {
       std::cout << "(this)->position = (" << (this)->position.x << ", "
                 << (this)->position.y << ") \n";
       std::cout << "(points.back())->position = (" <<
     (points.back()).position.x
                 << ", " << (points.back()).position.y << ") \n";

       std::cout << "spring_force_NEXT = (" << springForceNext.x << ", "
                 << springForceNext.y << ") \n";

       assert((*this).position != points.back().position);
     }*/

    // -------------- Forza estensiva -------------

    // -------------- Forza random -------------

    return gravityForce + springForcePrev + springForceNext;
  }

  // Metodo per aggiornare la posizione utilizzando l'algoritmo di
  // Runge-Kutta 4
  void update(float dt, const std::vector<Point>& points) {
    sf::Vector2f l1 = acceleration(position, points) * dt;
    sf::Vector2f k1 = velocity * dt;
    std::cout << "k1 = (" << k1.x << ", " << k1.y << ") & l1 = (" << l1.x
              << ", " << l1.y << ") \n";
    
    auto step1_pos = position + k1;
    auto step1_vel = velocity + l1;

    sf::Vector2f l2 = acceleration(position + k1 / 2.f, points) * dt;
    sf::Vector2f k2 = (velocity + l1 / 2.f) * dt;
    std::cout << "k2 = (" << k2.x << ", " << k2.y << ") & l2 = (" << l2.x
              << ", " << l2.y << ") \n";

    auto step2_pos = position + k2;
    auto step2_vel = velocity + l2;

    sf::Vector2f l3 = acceleration(position + k2 / 2.f, points) * dt;
    sf::Vector2f k3 = (velocity + l2 / 2.f) * dt;
    std::cout << "k3 = (" << k3.x << ", " << k3.y << ") & l3 = (" << l3.x
              << ", " << l3.y << ") \n";

    sf::Vector2f l4 = acceleration(position + k3, points) * dt;
    sf::Vector2f k4 = (velocity + l3) * dt;
    std::cout << "k4 = (" << k4.x << ", " << k4.y << ") & l4 = (" << l4.x
              << ", " << l4.y << ") \n";

    velocity += (l1 + 2.f * l2 + 2.f * l3 + l4) / 6.f;
    position += (k1 + 2.f * k2 + 2.f * k3 + k4) / 6.f;
  }
  /*
    float kineticEnergy() {
      auto kin_en = 0.5 * mass *
                    (this->velocity.x * this->velocity.x +
                     this->velocity.y * this->velocity.y);

      return kin_en;
    }

    float potentialEnergy(const std::vector<Point>& points) {
      float pot_en = 0;
      sf::Vector2f x;
      float x_norm;

      // Energia potenziale data dal punto successivo
      if ((*this).position != (points.back()).position && points.size() > 1) {
        x = (this + 1)->position - (this)->position;
        x_norm = std::sqrt(x.x * x.x + x.y * x.y);
        pot_en = 0.5 * k * (x_norm - ropeLength);
      };
      // Energia potenziale data dal punto precedente
      x = (this - 1)->position - (this)->position;
      x_norm = std::sqrt(x.x * x.x + x.y * x.y);
      pot_en += 0.5 * k * (x_norm - ropeLength);

      return pot_en;
    }*/
};