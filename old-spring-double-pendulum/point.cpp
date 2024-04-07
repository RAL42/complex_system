#include "point.hpp"

void Point::draw(sf::RenderWindow& wind) {
  s.setOrigin(s.getRadius(), s.getRadius());
  s.setPosition(sf::Vector2f(pos_.x(), -pos_.y()));
  wind.draw(s);
};


void Point::update_x(double const x) { pos_.update_x(x); };
void Point::update_y(double const y) { pos_.update_y(y); };

void Point::update_vx(double const vx) { vel_.update_x(vx); };
void Point::update_vy(double const vy) { vel_.update_y(vy); };

vec Point::pos() const { return pos_; }
vec Point::vel() const { return vel_; }

double Point::m() const { return m_;}

void Point::setFillColor(sf::Color col) { s.setFillColor(col); };
void Point::setRadius(int r) { s.setRadius(r); };

Point &Point::operator+=(Point const &other) {
  pos_ += other.pos();
  vel_ += other.vel();
  return *this;
}