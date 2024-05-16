#include <SFML/System.hpp>
#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>
#include <cassert>

struct Point {
  sf::Vector2f position;
  sf::Vector2f velocity;
  float mass;

  Point(float x, float y, float m) : position(x, y), mass(m) {}

  Point(sf::Vector2f const& pos, sf::Vector2f const& vel, float m)
      : position(pos), velocity(vel), mass(m) {}

  Point() = default;
};

std::ostream& operator<<(std::ostream& os, Point const& v_) {
  os << "pos = (" << v_.position.x << ',' << v_.position.y << "), vel = ("
     << v_.velocity.x << ',' << v_.velocity.y << ")";
  return os;
}

std::vector<Point> operator+(std::vector<Point> const& v1,
                             std::vector<Point> const& v2) {
  std::cout << v1.size() << " " << v1.size() << '\n';
  // assert(v1.size() == v2.size());
  std::vector<Point> res(v1.size());

  for (size_t i = 0; i < v1.size(); ++i) {
    sf::Vector2f temp_pos(v1[i].position.x + v2[i].position.x,
                          v1[i].position.y + v2[i].position.y);

    sf::Vector2f temp_vel(v1[i].velocity.x + v2[i].velocity.x,
                          v1[i].velocity.y + v2[i].velocity.y);

    Point temp_P = Point(temp_pos, temp_vel, v1[0].mass);
    res[i] = temp_P;
    std::cout << "temp_P: " << temp_P << '\n';
    std::cout << "current size = " << res.size() << '\n';
    assert(res[i].position == temp_P.position);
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

int main() {
  /*std::vector<int> v1{1, 2, 3, 4, 5};
  std::vector<int> v2{6, 7, 8, 9, 10};
  std::vector<int> res_somma(5);
  */
  std::vector<Point> res_multiply;

  std::vector<Point> v1{Point(2, 2, 1), Point(6, 7, 1),
                        Point(sf::Vector2f(21, 11), sf::Vector2f(10, 90), 1)};
  std::vector<Point> v2{Point(21, 3, 1), Point(45, 69, 0),
                        Point(sf::Vector2f(69, 214), sf::Vector2f(110, 81), 1)};
  std::vector<Point> res_somma;

  for (size_t i = 0; i < v1.size(); i++) {
    std::cout << "v1[" << i << "]: " << v1[i] << '\n';
  };

  for (size_t i = 0; i < v2.size(); i++) {
    std::cout << "v2[" << i << "]: " << v2[i] << '\n';
  };

  for (size_t i = 0; i < res_somma.size(); i++) {
    std::cout << "res_somma[" << i << "]: " << res_somma[i] << '\n';
  };
  std::cout << "\n";

  res_somma = v1 + v2;
  /*std::transform(v1.begin(), v1.end(), v2.begin(), res_somma.begin(),
                 std::plus<int>());*/

  std::cout << "  DOPO TRANSFORM somma \n";

  for (size_t i = 0; i < v1.size(); i++) {
    std::cout << "v1[" << i << "]: " << v1[i] << '\n';
  };

  for (size_t i = 0; i < v2.size(); i++) {
    std::cout << "v2[" << i << "]: " << v2[i] << '\n';
  };

  for (size_t i = 0; i < res_somma.size(); i++) {
    std::cout << "res_somma[" << i << "]: " << res_somma[i] << '\n';
  };
  std::cout << "\n";

  res_multiply = v1 * 3;
  /*std::transform(v1.begin(), v1.end(), res_multiply.begin(),
                 std::bind(std::multiplies<float>(), std::placeholders::_1,
     3));*/
  std::cout << "  DOPO TRANSFORM moltiplicazione\n";

  for (size_t i = 0; i < v1.size(); i++) {
    std::cout << "v1[" << i << "]: " << v1[i] << '\n';
  };

  for (size_t i = 0; i < v2.size(); i++) {
    std::cout << "v2[" << i << "]: " << v2[i] << '\n';
  };

  for (size_t i = 0; i < res_multiply.size(); i++) {
    std::cout << "res_multiply[" << i << "] = " << res_multiply[i] << '\n';
  };
}