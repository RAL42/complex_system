#include "vec.hpp"

sf::Vector2<double> vec::state() const { return v_; };

vec &vec::operator+=(vec const &other) {
  v_.x += other.v_.x;
  v_.y += other.v_.y;
  return *this;
}

vec &vec::operator-=(vec const &other) {
  v_.x -= other.v_.x;
  v_.y -= other.v_.y;
  return *this;
}

vec &vec::operator*=(double const scalar) {
  v_.x *= scalar;
  v_.y *= scalar;
  return *this;
}

vec &vec::operator/=(double const scalar) {
  if (scalar == 0.) {
    throw std::runtime_error{"Cannot divide by zero."};
  }
  v_.x /= scalar;
  v_.y /= scalar;
  return *this;
}

double vec::x() const { return v_.x; };

double vec::y() const { return v_.y; };

double vec::norm() const { return sqrt(v_.x * v_.x + v_.y * v_.y); }

void vec::update_x(double const z) { v_.x = z; }

void vec::update_y(double const z) { v_.y = z; }

std::ostream &operator<<(std::ostream &os, vec const &v_) {
  os << '(' << v_.x() << ',' << v_.y() << ')';
  return os;
}

vec operator+(vec const &a, vec const &b) {
  return vec{a.x() + b.x(), a.y() + b.y()};
}

vec operator-(vec const &a, vec const &b) {
  return vec{a.x() - b.x(), a.y() - b.y()};
}

vec operator*(vec const &a, double const b) {
  return vec{b * a.x(), b * a.y()};
}

vec operator*(double const b, vec const &a) {
  return vec{b * a.x(), b * a.y()};
}

vec operator/(vec const &a, double const b) {
  if (b == 0.) {
    throw std::runtime_error{"Cannot divide by zero."};
  }
  return vec{a.x() / b, a.y() / b};
}

bool operator==(vec const &a, vec const &b) {
  return a.x() == b.x() && a.y() == b.y();
}

double operator*(vec const& v1, vec const& v2){
  return (v1.x() * v2.x() + v1.y() * v2.y());
};