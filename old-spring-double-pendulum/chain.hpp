#ifndef CHAIN_HPP
#define CHAIN_HPP

#include <cassert>
#include <iostream>

#include "hooke.hpp"
#include "point.hpp"
//--------------------- FREE FUNCTION ---------------------

double const l = 100.;
// lunghezza dell'asta
double const w2 = 9.81 / l;
// omega al quadrato

double d(Point const &, Point const &);
// distanza tra due Point

vec gravity_term(Point const &);
// calcola la forza centrifuga

//--------------------- CHAIN CLASS ---------------------

class Chain {
  std::vector<Point> chain_;
  // vettore contenente i punti materiali
  Hooke hooke_;
  // molla che collega gli elementi della chain

  Point solve(Point, vec, double const) const;
  // risolve le equazioni del moto e aggiorna la posizione e velocità del punto
  // materiale

  auto f(Point const &, Point const &);
  auto g(Point const &, Point const &);

 public:
  Chain(Hooke &hooke, double const m, int const NoPoint) : hooke_(hooke) {
    assert(m >= 0.);
    assert(NoPoint > 1);

    for (int i = 1; i != NoPoint; ++i) {
      Point point_temp(hooke.l() * (i + 1), 0., 0., 0., m);

      chain_.push_back(point_temp);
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

  void evolve(Point const &, double const, double const);
  // calcola le varie forze per ogni punto della chain e aggiorna le posizione
  // chiamando la funzione evolve
};

class f : Chain {
  Hooke hk = Chain::get_hooke();

 public:
  vec operator()(Point const &p1, Point const &p2) {
    return hk.hooke_term(p1, p2) + gravity_term(p1);
  };
};

#endif