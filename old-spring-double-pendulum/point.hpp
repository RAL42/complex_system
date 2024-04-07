#ifndef POINT_HPP
#define POINT_HPP

#include "vec.hpp"

class Point {
  vec pos_;
  vec vel_;
  double m_;
  sf::CircleShape s;

 public:
  Point(double const x, double const y, double const vx, double const vy,
        double const mass)
      : pos_{x, y}, vel_{vx, vy}, m_{mass} {
    s.setRadius(6);
    s.setOrigin(s.getRadius(), s.getRadius());
    s.setPosition(pos_.x(), pos_.y());
    s.setFillColor(sf::Color::White);
  };

  Point(vec x, vec y, double m) : pos_(x), vel_(y), m_(m) {
    s.setRadius(4);
    s.setOrigin(s.getRadius(), s.getRadius());
    s.setPosition(pos_.x(), pos_.y());
    s.setFillColor(sf::Color::White);
  }

  void draw(sf::RenderWindow &);

  void update_x(double);
  void update_y(double);
  void update_vx(double);
  void update_vy(double);

  vec pos() const;
  // restituisce il vettore posizione
  vec vel() const;

  double m() const;

  void setFillColor(sf::Color);
  void setRadius(int);

  Point &operator+=(Point const &);
};

#endif
