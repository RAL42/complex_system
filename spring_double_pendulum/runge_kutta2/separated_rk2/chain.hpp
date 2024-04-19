#ifndef CHAIN_HPP
#define CHAIN_HPP

#include <cassert>
#include <iostream>

#include "hooke.hpp"
#include "pm.hpp"
//--------------------- FREE FUNCTION ---------------------

double d(vec const &, vec const &);
// distanza tra due PM

int sgn(vec const&,vec const&);

vec x(vec const &, vec const &);
// vettore che collega i due PM

vec apply_hooke(vec const &, vec const &, Hooke &);
// calcola la forza elastica

vec apply_gravity(vec const &);
// calcola la forza centrifuga

vec apply_ext(vec const &, vec const &, vec const &);
// forza che fa estendere la catena (proporzionale al coseno dell'angolo in un
// punto)

vec f_0(vec const &, vec const &, vec const &, Hooke const &);

vec f_for(vec const &, vec const &, vec const &, vec const &, Hooke const &);

vec f_last(vec const &, vec const &, vec const &, Hooke const &);

//--------------------- CHAIN CLASS ---------------------

class Chain {
  Hooke hooke_;
  // molla che collega gli elementi della chain
  std::vector<PM> ch_;
  // vettore contenente i punti materiali

  PM solve(PM const &, PM const &, PM const &, PM const &, double const,
           int const i) const;
  // risolve le equazioni del moto e aggiorna la posizione e velocità del punto
  // materiale

 public:
  Chain(Hooke const &hooke, double const m, int const NoPM) : hooke_(hooke) {
    assert(m >= 0.);
    assert(NoPM > 0);

    PM fixed(0., 0., 0., 0., m);
    ch_.push_back(fixed);
    // il punto vincolato fa parte della catena

    for (int i = 0; i != NoPM; ++i) {
      PM pm_temp(hooke.l() * (i + 1), 0., 0., 0., m);
      ch_.push_back(pm_temp);
    };
  }

  double kin_energy() const;
  // restituisce l'energia cinetica totale della corda
  double pot_energy() const;
  // restituisce l'energia potenziale totale della corda

  size_t size() const;
  // restituisce il numero di elementi della chain

  void push_back(PM const &);
  // richiama la funzione push_back dei std::vector

  std::vector<PM> const &state() const;
  // restituisce il vettore contenente gli elementi della chain

  PM operator[](int);
  // per selezionare l'elemento i-esimo della chain

  void evolve(double const);
  // calcola le varie forze per ogni punto della chain e aggiorna le posizione
  // chiamando la funzione evolve

  void add_point();

  void rem_point();

  void restart();
};

#endif