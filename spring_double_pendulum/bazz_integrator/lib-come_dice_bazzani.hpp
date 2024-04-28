#pragma once

#include <SFML/Graphics.hpp>
#include <cassert>
#include <cmath>
// #include <functional>
// #include <algorithm>
#include <iostream>
#include <numeric>

// Definizione della costante di gravità e costante elastica della molla
const float gravity = 9.81f;
auto const h = 0.01;
const float k = 2 * 3 * 3.1414 / (h);
const float one_sixth = 1.f / 6.f;

int sgn(sf::Vector2f const& x1, sf::Vector2f const& x2) {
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
}

// Definizione della classe per un punto materiale
struct Point {
  sf::Vector2f position;
  sf::Vector2f velocity;
  float mass;
  sf::Vector2f f_ext_prev;
  //  Lunghezza di riposo della molla
  static constexpr float ropeLength = 50.f;

  Point(float x, float y, float m) : position(x, y), mass(m) {
    // f_ext_prev = sf::Vector2f(0, 0);
  }

  Point(sf::Vector2f const& pos, sf::Vector2f const& vel, float m)
      : position(pos), velocity(vel), mass(m) {
    // f_ext_prev = sf::Vector2f(0, 0);
  }

  Point() = default;

  // Metodo per calcolare l'accelerazione in base alla posizione
  sf::Vector2f acceleration(const sf::Vector2f& pos, std::vector<Point>& points,
                            int const i) {
    // -------------- Forza di gravità -------------
    sf::Vector2f gravityForce(0.f, -gravity);

    // -------------- Forze elastiche -------------

    // Forza elastica con il punto precedente
    sf::Vector2f x_prev = points[i - 1].position - pos;
    float x_prev_norm = std::sqrt(x_prev.x * x_prev.x + x_prev.y * x_prev.y);
    sf::Vector2f x_prev_versor = x_prev / x_prev_norm;

    sf::Vector2f springForcePrev =
        k / mass * x_prev_versor * (x_prev_norm - ropeLength);

    // Forza elastica con il punto successivo
    sf::Vector2f springForceNext(0.f, 0.f);
    if (i != points.size() - 1) {
      sf::Vector2f x_next = points[i + 1].position - pos;
      float x_next_norm = std::sqrt(x_next.x * x_next.x + x_next.y * x_next.y);
      sf::Vector2f x_next_versor = x_next / x_next_norm;

      springForceNext = k / mass * x_next_versor * (x_next_norm - ropeLength);
      // std::cout << "spring_force_NEXT = (" << springForceNext.x << ", "
      //           << springForceNext.y << ") \n";
    }

    // -------------- Forza estensiva -------------

    sf::Vector2f f_ext(0.f, 0.f);

    // se NON sono all'utlimo punto
    if (i != points.size() - 1) {
      std::cout << "\nDentro EXT \n";
      sf::Vector2f x1 = points[i - 1].position - pos;
      sf::Vector2f x2 = points[i + 1].position - pos;

      float x1_norm = std::sqrt(x1.x * x1.x + x1.y * x1.y);
      float x2_norm = std::sqrt(x2.x * x2.x + x2.y * x2.y);

      float cos_theta =
          std::abs((x1.x * x2.x + x1.y * x2.y) / (x1_norm * x2_norm));
      float cos_theta_mezzi = sgn(x1, x2) * std::sqrt((1 + cos_theta) * .5);

      // vettore ortogonale a x1, ruotato di 90 gradi in senso orario
      sf::Vector2f ort_v1(x1.y, -x1.x);
      float ort_v_norm = std::sqrt(ort_v1.x * ort_v1.x + ort_v1.y * ort_v1.y);

      float factor = 5;
      // modulo della forza
      float f = factor * cos_theta_mezzi * 0.5;
      sf::Vector2f F = f * ort_v1 / ort_v_norm;
      std::cout << "f_ext_prev = (" << f_ext_prev.x << ", " << f_ext_prev.y
                << ") \n";

      /*      std::cout << "f_ext = " << f << '\n';
            std::cout << "cos_theta = " << cos_theta
                      << "; cos_theta_mezzi = " << cos_theta_mezzi <<
                      '\n';
            std::cout << "x1 = " << x1 << "; x2 = " << x2 << '\n';
              std::cout<<"ort_v = " << ort_v << '\n';
      */

      // forza agente sul punto this
      f_ext = F;  //+ f_ext_prev;

      // passo la forza al punto successivo
    /*      sf::Vector2f ort_v2(x2.y, -x2.x);
          // ricorda che è ruotato di 90 gradi in senso orario
          float ort_v2_norm = std::sqrt(ort_v2.x * ort_v2.x + ort_v2.y *
          ort_v2.y); points[i + 1].f_ext_prev = f * ort_v2 / ort_v2_norm;

        } else {
          f_ext = f_ext_prev;
    */    }

    // -------------- Forza random -------------

    // direzione data da:
    sf::Vector2f x1 = points[i - 1].position - pos;
    sf::Vector2f x2 = points[i + 1].position - pos;

    float x1_norm = std::sqrt(x1.x * x1.x + x1.y * x1.y);
    float x2_norm = std::sqrt(x2.x * x2.x + x2.y * x2.y);

    sf::Vector2f ort_v1(x1.y, -x1.x);
    float ort_v1_norm = std::sqrt(ort_v1.x * ort_v1.x + ort_v1.y * ort_v1.y);

    sf::Vector2f f_rand(0, 0);

    float dir = rand() % 2;
    float sign;

    if (dir == 1) {
      sign = 1;
    } else if (dir == 0) {
      sign = -1;
    }
    std::cout << " sign = " << sign << '\n';

    float rand_factor = 1000 * sign;
    f_rand = rand_factor * ort_v1 / ort_v1_norm;

    // -------------- Termine Dissipativo -------------

    // -----------------------------------------------
    return gravityForce + springForcePrev + springForceNext +
           f_ext;  //+ f_rand;
  }

  Point kl1(const float dt, std::vector<Point>& points, int const i) {
    sf::Vector2f l1 = acceleration(position, points, i) * dt;
    sf::Vector2f k1 = velocity * dt;

    return Point(k1, l1, mass);
  }

  Point kl2(const float dt, Point kl1, std::vector<Point>& points,
            int const i) {
    sf::Vector2f l2 =
        acceleration(position + kl1.position / 2.f, points, i) * dt;
    sf::Vector2f k2 = (velocity + kl1.velocity / 2.f) * dt;

    return Point(k2, l2, mass);
  }

  Point kl3(const float dt, Point kl2, std::vector<Point>& points,
            int const i) {
    sf::Vector2f l3 =
        acceleration(position + kl2.position / 2.f, points, i) * dt;
    sf::Vector2f k3 = (velocity + kl2.velocity / 2.f) * dt;

    return Point(k3, l3, mass);
  }

  Point kl4(const float dt, Point kl3, std::vector<Point>& points,
            int const i) {
    sf::Vector2f l4 = acceleration(position + kl3.position, points, i) * dt;
    sf::Vector2f k4 = (velocity + kl3.velocity) * dt;

    return Point(k4, l4, mass);
  }
};

std::ostream& operator<<(std::ostream& os, Point const& v_);
std::vector<Point> operator+(std::vector<Point> const& v1,
                             std::vector<Point> const& v2);
std::vector<Point> operator*(float scalar, std::vector<Point> const& v);
std::vector<Point> operator*(std::vector<Point> const& v, float const scalar);

//---------------------        Points STRUCT        ---------------------

struct Points {
  std::vector<Point> points;

  void update(float const dt) {
    // aggiorno TUTTA la catena con il primo passo
    std::vector<Point> step1(points.size());

    for (size_t i = 1; i < points.size(); ++i) {
      step1[i] = points[i].kl1(dt, points, i);
    }

    // ---------------------------------
    std::vector<Point> step2(points.size());

    for (size_t i = 1; i < points.size(); ++i) {
      auto inc_points = points + step1 * 0.5;
      step2[i] = points[i].kl2(dt, step1[i], inc_points, i);
    }

    // ---------------------------------
    std::vector<Point> step3(points.size());

    for (size_t i = 1; i < points.size(); ++i) {
      auto inc_points = points + step2 * 0.5;
      step3[i] = points[i].kl3(dt, step2[i], inc_points, i);
    }

    // ---------------------------------
    std::vector<Point> step4(points.size());

    for (size_t i = 1; i < points.size(); ++i) {
      auto inc_points = points + step3;
      step4[i] = points[i].kl4(dt, step3[i], inc_points, i);
    }

    // ---------------------------------

    points = points + (step1 + 2.f * step2 + 2.f * step3 + step4) * one_sixth;
  }

  void push_back(Point const& p) { points.push_back(p); }
  Point operator[](int i) { return points[i]; }
  std::size_t size() const { return points.size(); }
  void rem_point() { points.erase(points.end() - 1); }
  void clear() { points.clear(); }
  auto begin() { return points.begin(); }
  auto end() { return points.end(); }
};

std::ostream& operator<<(std::ostream& os, Point const& v_) {
  os << "pos = (" << v_.position.x << ',' << v_.position.y << "), vel = ("
     << v_.velocity.x << ',' << v_.velocity.y << ")";
  return os;
}

std::vector<Point> operator+(std::vector<Point> const& v1,
                             std::vector<Point> const& v2) {
  // std::cout << v1.size() << " " << v1.size() << '\n';
  // assert(v1.size() == v2.size());
  std::vector<Point> res(v1.size());

  for (size_t i = 0; i < v1.size(); ++i) {
    sf::Vector2f temp_pos(v1[i].position.x + v2[i].position.x,
                          v1[i].position.y + v2[i].position.y);

    sf::Vector2f temp_vel(v1[i].velocity.x + v2[i].velocity.x,
                          v1[i].velocity.y + v2[i].velocity.y);

    Point temp_P = Point(temp_pos, temp_vel, v1[0].mass);
    res[i] = temp_P;
  }

  /*std::transform(v1.begin(), v1.end(), v2.begin(), res.begin(),
                 std::plus<int>());*/
  return res;
}

std::vector<Point> operator*(float scalar, std::vector<Point> const& v) {
  std::vector<Point> res(v.size());

  for (size_t i = 0; i < v.size(); ++i) {
    sf::Vector2f temp_pos(v[i].position.x * scalar, v[i].position.y * scalar);

    sf::Vector2f temp_vel(v[i].velocity.x * scalar, v[i].velocity.y * scalar);

    res[i] = Point(temp_pos, temp_vel, v[0].mass);
  }

  /*std::transform(
      v.begin(), v.end(), res.begin(),
      std::bind(std::multiplies<float>(), std::placeholders::_1, scalar));*/

  return res;
};

std::vector<Point> operator*(std::vector<Point> const& v, float const scalar) {
  std::vector<Point> res(v.size());

  for (size_t i = 0; i < v.size(); ++i) {
    sf::Vector2f temp_pos(v[i].position.x * scalar, v[i].position.y * scalar);

    sf::Vector2f temp_vel(v[i].velocity.x * scalar, v[i].velocity.y * scalar);

    res[i] = Point(temp_pos, temp_vel, v[0].mass);
  }

  /*std::transform(
      v.begin(), v.end(), res.begin(),
      std::bind(std::multiplies<float>(), std::placeholders::_1, scalar));*/

  return res;
};
