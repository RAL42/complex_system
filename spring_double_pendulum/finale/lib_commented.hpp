#include <SFML/Graphics.hpp>
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>

// Definizione della costante di gravità e costante elastica della molla
const float gravity = 9.81f;
auto const h = 0.05;
const float k = 1000;

/*int sgn(sf::Vector2f const& x1, sf::Vector2f const& x2) {
  double sign{};
  // può essere +1 o -1
  double const cross_product_z = x1.x * x2.y - x1.y * x2.x;
  if (cross_product_z < 0) {
    sign = 1;
  } else if (cross_product_z > 0) {
    sign = -1;
  } else if (cross_product_z == 0) {
    sign = 0;
    // throw std::runtime_error{"cross_product_z = 0"};
  }
  // std::cout << "cross_product_z = " << cross_product_z << '\n';
  // std::cout << "sign = " << sign << '\n';
  return sign;
}*/

// Definizione della classe per un punto materiale
struct Point {
  sf::Vector2f position;
  sf::Vector2f velocity;
  float mass;
  // sf::Vector2f f_ext_prev;
  // Lunghezza di riposo della molla
  static constexpr float ropeLength = 30.f;

  Point(float x, float y, float m) : position(x, y), mass(m) {
    // f_ext_prev = sf::Vector2f(0, 0);
  }

  // Metodo per calcolare l'accelerazione in base alla posizione
  sf::Vector2f acceleration(const sf::Vector2f& pos,
                            const std::vector<Point>& points) {
    // -------------- Forza di gravità -------------
    sf::Vector2f gravityForce(0.f, -mass * gravity);

    // -------------- Forze elastiche -------------

    // Forza elastica con il punto precedente
    sf::Vector2f springForcePrev(0.f, 0.f);
    // std::cout << "\nDentro PREV \n";
    sf::Vector2f x = ((this - 1)->position) - pos;
    /*      std::cout << "pos = (" << pos.x << ", " << pos.y << ") \n";
          std::cout << "(this)->position = (" << (this)->position.x << ", "
                    << (this)->position.y << ") \n";
          std::cout << "(this -1)->position = (" << (this - 1)->position.x <<
       ", "
                    << (this - 1)->position.y << ") \n";
    */

    float x_norm = std::sqrt(x.x * x.x + x.y * x.y);
    sf::Vector2f x_versor = x / x_norm;

    springForcePrev = k / mass * x_versor * (x_norm - ropeLength);
    /*std::cout << "x_norm = " << x_norm << "  &&  x_versor = (" << x_versor.x
              << ", " << x_versor.y << ") "
              << " \n";
*/
    // Forza elastica con il punto successivo
    sf::Vector2f springForceNext(0.f, 0.f);
    if ((*this).position != (points.back()).position && points.size() > 1) {
      // std::cout << "\nDentro NEXT \n";
      sf::Vector2f x = ((this + 1)->position) - pos;
      /*std::cout << "pos = (" << pos.x << ", " << pos.y << ") \n";
      std::cout << "(this)->position = (" << (this)->position.x << ", "
                << (this)->position.y << ") \n";
      std::cout << "(points.back())->position = ("
                << (&points.back())->position.x << ", "
                << (&points.back())->position.y << ") \n";
*/
      float x_norm = std::sqrt(x.x * x.x + x.y * x.y);
      sf::Vector2f x_versor = x / x_norm;

      springForceNext = k / mass * x_versor * (x_norm - ropeLength);
      /*      std::cout << "x_norm = " << x_norm << "  &&  x_versor = (" <<
         x_versor.x
                      << ", " << x_versor.y << ") "
                      << " \n";
        */
    } /*else {
       std::cout << "(this)->position = (" << (this)->position.x << ", "
                 << (this)->position.y << ") \n";
       std::cout << "(points.back())->position = (" <<
     (points.back()).position.x
                 << ", " << (points.back()).position.y << ") \n";
       assert((*this).position == points.back().position);
     }*/
    /*   std::cout << "spring_force_PREV = (" << springForcePrev.x << ", "
                 << springForcePrev.y << ") "
                 << "spring_force_NEXT = (" << springForceNext.x << ", "
                 << springForceNext.y << ") \n";
   */
    // -------------- Forza estensiva -------------

    // sf::Vector2f f_ext(0.f, 0.f);

    // // se NON sono all'utlimo punto
    // if ((*this).position != (points.end() - 1)->position) {
    //   std::cout << "\nDentro EXT \n";
    //   sf::Vector2f x1 = pos - (this - 1)->position;
    //   sf::Vector2f x2 = pos - (this + 1)->position;

    //   float x1_norm = std::sqrt(x1.x * x1.x + x1.y * x1.y);
    //   float x2_norm = std::sqrt(x2.x * x2.x + x2.y * x2.y);

    //   float cos_theta = (x1.x * x2.x + x1.y * x2.y) / (x1_norm * x2_norm);
    //   float cos_theta_mezzi = sgn(x1, x2) * std::sqrt((1 + cos_theta) * .5);

    //   // vettore ortogonale a x1, ruotato di 90 gradi in senso orario
    //   sf::Vector2f ort_v1(-x1.y, x1.x);
    //   float ort_v_norm = std::sqrt(ort_v1.x * ort_v1.x + ort_v1.y *
    //   ort_v1.y);

    //   float factor = 100;
    //   // modulo della forza
    //   float f = factor * cos_theta_mezzi * 0.5;
    //   sf::Vector2f F = f * ort_v1 / ort_v_norm;

    //   // forza agente sul punto this
    //   f_ext = F + f_ext_prev;
    //   /*
    //         // passo la forza al punto successivo
    //         sf::Vector2f ort_v2(-x2.y, x2.x);
    //         // ricorda che è ruotato di 90 gradi in senso orario
    //         float ort_v2_norm = std::sqrt(ort_v2.x * ort_v2.x + ort_v2.y *
    //      ort_v2.y); (this + 1)->f_ext_prev = f * ort_v2 / ort_v2_norm;

    //       } else {
    //         f_ext = f_ext_prev;
    //   */

    /*
          std::cout << "cos_theta = " << cos_theta
                  << "; (1 + cos_theta)/2= " << (1 + cos_theta) * .5
                  << "; cos_theta_mezzi = " << cos_theta_mezzi
                  << "; f_ext_prev = (" << f_ext_prev.x << ", " << f_ext_prev.y
                  << ") ; f = " << f << '\n';
        // std::cout << "cos_mezzi = " << std::cos() << "; x2 = " << x2 << '\n';
        // std::cout << "ort_v = " << ort_v << '\n';

        std::isnan(cos_theta) ? throw std::runtime_error{"cos_theta"} : 0;
        std::isnan((1 + cos_theta) * .5)
            ? throw std::runtime_error{"(1 + cos_theta) * .5"}
            : 0;

        std::isnan(cos_theta_mezzi)
            ? throw std::runtime_error{"cos_theta_mezzi"}
            : 0;
        std::isnan(f) ? throw std::runtime_error{"f"} : 0;
        std::isnan(ort_v1.x) ? throw std::runtime_error{"ort_v1.x"} : 0;
        std::isnan(ort_v1.y) ? throw std::runtime_error{"ort_v1.y"} : 0;

    */
    // }

    // -------------- Forza random -------------

    return gravityForce + springForcePrev + springForceNext;
  }

  // Metodo per aggiornare la posizione utilizzando l'algoritmo di Runge-Kutta 4
  void update(float dt, std::vector<Point>& points) {
    sf::Vector2f l1 = acceleration(position, points) * dt;
    sf::Vector2f k1 = velocity * dt;
    std::cout << "k1 = (" << k1.x << ", " << k1.y << ") & l1 = (" << l1.x
              << ", " << l1.y << ") \n";

    sf::Vector2f l2 = acceleration(position + k1 / 2.f, points) * dt;
    sf::Vector2f k2 = (velocity + l1 / 2.f) * dt;
    std::cout << "k2 = (" << k2.x << ", " << k2.y << ") & l2 = (" << l2.x
              << ", " << l2.y << ") \n";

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
  }
};