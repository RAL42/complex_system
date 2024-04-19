#ifndef PM_HPP
#define PM_HPP

#include "vec.hpp"

class PM {  // Punto Materiale
  vec pos_;
  // vettore posizione
  vec vel_;
  // vettore velocità
  double m_;
  // massa

  sf::CircleShape s;
  // al punto materiale viene assegnata la forma di un cerchio

 public:
  PM(double p_x, double p_y, double v_x, double v_y, double m)
      : pos_{p_x, p_y}, vel_{v_x, v_y}, m_(m) {
    // aggiorna le caratteristiche del punto materiale
    s.setRadius(6);
    s.setOrigin(s.getRadius(), s.getRadius());
    s.setPosition(pos_.x(), pos_.y());
    s.setFillColor(sf::Color::White);
  }
  PM(vec x, vec y, double m) : pos_(x), vel_(y), m_(m) {
    s.setRadius(6);
    s.setOrigin(s.getRadius(), s.getRadius());
    s.setPosition(pos_.x(), pos_.y());
    s.setFillColor(sf::Color::White);
  }

  PM() = default;
  // default constructor

  bool operator==(PM const &);
  // true se le posizioni sono uguali
  PM &operator+=(PM const&);

  void draw(sf::RenderWindow &);
  // per disegnare il punto materiale

  double m() const;
  // restituisce la massa del punto

  void update_x(double const);
  // aggiorna la componente x
  void update_y(double const);
  // aggiorna la componente y

  vec pos() const;
  // restituisce il vettore posizione
  vec vel() const;
  // restituisce il vettore velocità

  void setFillColor(sf::Color);
  void setRadius(int);
  double getRadius();

};

PM operator+(PM const &, PM const &);
PM operator*(PM const &, double const);
PM operator*(double const, PM const &);

#endif