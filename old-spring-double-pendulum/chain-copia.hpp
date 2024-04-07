#ifndef CHAIN_copia_HPP
#define CHAIN_copia_HPP

#include <cassert>
#include <iostream>

#include "hooke.hpp"
#include "print_num.hpp"
//--------------------- FREE FUNCTION ---------------------

double const l = 100.;
// lunghezza dell'asta

constexpr double pi = 3.1415926535897932;

double d(Point const &, Point const &);
// distanza tra due Point

// vec gravity_term(Point const &);
//  calcola la forza centrifuga

//--------------------- CHAIN CLASS ---------------------

class Chain {
  std::vector<Point> chain_;
  // vettore contenente i punti materiali
  Hooke hooke_;
  // molla che collega gli elementi della chain

  Point solve(Point &, Point &, Point &, double const) const;
  // risolve le equazioni del moto e aggiorna la posizione e velocità del punto
  // materiale

  Point solve1(Point &, Point &, double const) const;


 public:
  Chain(Hooke &hooke, double const m, int const NoPoint) : hooke_(hooke) {
    assert(m >= 0.);
    assert(NoPoint > 0);

    std::cout << "initially: \n";

    for (int i = 0; i != NoPoint; ++i) {
      Point point_temp(l *(i), -(i + 1) * l * .5, 0., 0., m);

      chain_.push_back(point_temp);
      std::cout << "chain [" << i << "] = " << chain_[i].pos() << '\n';
    };
  }

  Chain() = default;

  Hooke get_hooke();

  double kin_energy() const;
  // restituisce l'energia cinetica totale della corda
  double pot_energy() const;
  // restituisce l'energia potenziale totale della corda

  size_t size() const;
  // restituisce il numero di elementi della chain

  void push_back(Point const &);
  // richiama la funzione push_back dei std::vector

  std::vector<Point> const &state() const;
  // restituisce il vettore contenente gli elementi della chain

  Point operator[](int);
  // per selezionare l'elemento i-esimo della chain

  void evolve(Point &, double const);
  // calcola le varie forze per ogni punto della chain e aggiorna le posizione
  // chiamando la funzione evolve
};

/*class f : Chain {
  Hooke hk = Chain::get_hooke();

 public:
  vec operator()(Point const &p1, Point const &p2) {
    return hk.hooke_term(p1, p2) + gravity_term(p1);
  };
};*/

#endif