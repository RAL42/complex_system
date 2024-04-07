#include "pm.hpp"

bool PM::operator==(PM const& pm1) { return pos_ == pm1.pos(); }

PM& PM::operator+=(PM const& other) {
  pos_ += other.pos();
  vel_ += other.vel();
  return *this;
}

void PM::draw(sf::RenderWindow& wind) {
  s.setPosition(sf::Vector2f(pos_.x(), -pos_.y()));
  wind.draw(s);
}

double PM::m() const { return m_; }

void PM::update_x(double const z) { pos_.update_x(z); }
void PM::update_y(double const z) { pos_.update_y(z); }

vec PM::pos() const { return pos_; }
vec PM::vel() const { return vel_; }

void PM::setFillColor(sf::Color col) { s.setFillColor(col); };
void PM::setRadius(int r) { s.setRadius(r); };
double PM::getRadius() { return s.getRadius(); };

PM operator+(PM const& pm1, PM const& pm2) {
  return {PM(pm1.pos() + pm2.pos(), pm1.vel() + pm2.vel(), pm1.m())};
}

PM operator*(PM const &a, double const b) {
  return PM(b * a.pos().x(), b * a.pos().y(), b * a.vel().x(), b * a.vel().y(), a.m());
}

PM operator*(double const b, PM const &a) {
  return PM(b * a.pos().x(), b * a.pos().y(), b * a.vel().x(), b * a.vel().y(), a.m());
}