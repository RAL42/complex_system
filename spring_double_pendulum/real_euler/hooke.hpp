#ifndef HOOKE_HPP
#define HOOKE_HPP

#include "pm.hpp"
#include "vec.hpp"

/*
vec x(PM const &, PM const &);
// vettore che collega i due PM
*/

class Hooke {
  const double k_;
  // costante elastica
  const double l_;
  // lunghezza a riposo scalare

 public:
  Hooke(const double k, const double l) : k_(k), l_(l) {
    if (k_ <= 0.) {
      throw std::runtime_error{"La costante elastica deve essere >0"};
    }
    if (l_ < 0.) {
      throw std::runtime_error{"La lunghezza a riposo deve essere >=0"};
    }
  }  // parametrized constructor

  bool operator==(Hooke const &);
  // true se k_ e l_ sono uguali

  double k() const;
  // restituisce la costante elastica
  double l() const;
  // restituisce la lunghezza a riposo
  //  vec hooke_term(PM const &, PM const &);
};

#endif