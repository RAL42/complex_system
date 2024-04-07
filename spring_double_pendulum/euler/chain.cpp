#include "chain.hpp"

#include <cassert>
#include <numeric>
// --------------------- FREE FUNCTION ---------------------

double d(PM const& pm1, PM const& pm2) {
  return (pm1.pos() - pm2.pos()).norm();
}

int sgn(vec const& x1, vec const& x2) {
  double sign{};
  // può essere +1 o -1
  double const cross_product_z = x1.x() * x2.y() - x1.y() * x2.x();
  if (cross_product_z < 0) {
    sign = -1;
  } else if (cross_product_z > 0) {
    sign = 1;
  } else if (cross_product_z == 0) {
    //sign = 0;
    //throw std::runtime_error{"cross_product_z = 0"};
  }
  return sign;
}

vec x(PM const& pm1, PM const& pm2) { return pm2.pos() - pm1.pos(); }
// vettore che esce da pm1 e indica pm2

vec apply_hooke(PM const& pm1, PM const& pm2, Hooke& hooke) {
  auto temp_x = x(pm1, pm2);
  return 1 * hooke.k() * (temp_x.norm() - hooke.l()) * temp_x / temp_x.norm();
}  // calcola la forza elastica esercitata da pm2 su pm1

vec apply_gravity(PM const& pm1) { return vec(0., -pm1.m() * 9.81); }

vec apply_ext(PM const& prev, PM const& it, PM const& next) {
  vec x1 = x(it, prev);
  vec x2 = x(it, next);
  auto const cos_theta = (x1 * x2) / (x1.norm() * x2.norm());
  auto cos_theta_mezzi = sgn(x1, x2) * std::sqrt((1 + cos_theta) * .5);
  vec ort_v(-x2.y(), x2.x());
  // vettore ortogonale a x2. Lo faccio perchè applico questa forza
  // perpendicolarmente a NEXT
  double const factor = 100;  // fattore moltiplicativo
  auto f = factor * cos_theta_mezzi * ort_v / ort_v.norm();
  

  /*
  auto const a = x(next, prev).norm();
  auto const b = x(next, it).norm();
  auto const c = x(it, prev).norm();
  auto const cos_theta = (b * b + c * c - a * a) / (2 * b * c);
  std::cout<< "(a, b, c) = (" << a << ", " << b << ", " << c << ") \n";
  //auto const cos_theta_mezzi = std::sqrt((1 + cos_theta) * 0.5);
  // formula di bisezione del coseno
  vec v = x(it, next);
  vec ort_v(v.y(), -v.x());
  // vettore ortonormale a v. Lo faccio perchè applico questa forza
  // perpendicolarmente a NEXT
  double const factor = 100000;  // fattore moltiplicativo
  auto f = factor * cos_theta * ort_v / ort_v.norm();
  std::cout<< "cos_theta = " << cos_theta << "  f = " << f << '\n';


  */
  return f;
}

// --------------------- CHAIN MEMBER CLASS ---------------------

PM Chain::solve(PM pm, vec f, double const delta_t) const {
  auto const a = f / pm.m();
  auto const v = pm.vel() + a * delta_t;
  auto const x = pm.pos() + (v + 0.5 * a * delta_t) * delta_t;

  return PM(x.x(), x.y(), v.x(), v.y(), pm.m());
}

void Chain::evolve(double const dt) {
  bool anticlock = false;

  std::vector<PM> ch_copy = ch_;
  // copia della chain

  auto state_it = ch_.begin() + 1;
  auto state_it_next = std::next(state_it);
  auto state_last = std::prev(ch_.end());

  auto state_it_copy = ch_copy.begin() + 1;
  auto state_it_next_copy = std::next(state_it_copy);
  auto state_last_copy = std::prev(ch_copy.end());

  vec f_prev(apply_hooke(*state_it_copy, *(state_it_copy - 1), hooke_));
  // forza esercitata dall'ultimo punto della catena sul primo

  for (; state_it != state_last;
       ++state_it, ++state_it_next, ++state_it_copy, ++state_it_next_copy) {
    // si noti che il ciclo fa diminuire la posizione degli iteratori

    vec f = apply_hooke(*state_it_copy, *state_it_next_copy, hooke_) +
            apply_gravity(*state_it_copy);
    // forza esercitata dall'elemento successivo su quello
    // corrente, più la forza centrifuga

    *state_it = solve(*state_it_copy, f + f_prev, dt);
    // aggiorna posizione e velocità del punto materiale date le forze appena
    // calcolate

    f_prev =
        apply_hooke(*state_it_next_copy, *state_it_copy, hooke_) +
        apply_gravity(*state_it_copy) +
        apply_ext(*(state_it_copy - 1), *state_it_copy, *state_it_next_copy);
    // calcolo la forza esercitata dala primo punto sul successivo, per il
    // calcolo successivo al prossimo ciclo
  }

  vec f = apply_hooke(*state_last_copy, *(state_last_copy - 1), hooke_) +
          apply_gravity(*state_last_copy);
  // forza esercitata dal primo punto della chain sull'ultimo

  *state_last = solve(*state_last_copy, f + f_prev, dt);
};

//
//
//
//
//
//
//
//

double Chain::kin_energy() const {
  auto kin_en = 0.;
  for (auto const& i : ch_) {
    kin_en += 0.5 * i.m() * pow(i.vel().norm(), 2);
  }
  std::accumulate(
      ch_.begin(), ch_.end(), 0, [](const double& sum, const PM& pm) {
        return sum + 0.5 * pm.m() * pm.vel().norm() * pm.vel().norm();
      });

  return kin_en;
}
// calcola l'energia cinetica totale della corda come somma di tutti i
// contributi di tutti gli elementi dati da K=0.5*m*v^2

double Chain::pot_energy() const {
  auto pot_en = 0.;
  for (auto it = ch_.begin(); it != std::prev(ch_.end()); ++it) {
    vec temp_x = x(*it, *(it + 1));
    pot_en += 0.5 * hooke_.k() * pow((temp_x.norm() - hooke_.l()), 2);
  }
  vec temp_x = x(*(std::prev(ch_.end())), *(ch_.begin()));
  pot_en += 0.5 * hooke_.k() * pow(temp_x.norm() - hooke_.l(), 2);
  return pot_en;
}

// calcola l'energia cinetica totale della corda come somma di tutti i
// contributi di tutti gli elementi dati da U=0.5*k*dx^2

std::size_t Chain::size() const { return ch_.size(); }

void Chain::push_back(PM const& pm) { ch_.push_back(pm); }

std::vector<PM> const& Chain::state() const { return ch_; }

PM Chain::operator[](int i) { return ch_[i]; }

void Chain::add_point() {
  double dx = ch_[ch_.size() - 1].pos().x() - ch_[ch_.size() - 2].pos().x();
  double x = ch_[ch_.size() - 1].pos().x() + dx;
  double dy = ch_[ch_.size() - 1].pos().y() - ch_[ch_.size() - 2].pos().y();
  double y = ch_[ch_.size() - 1].pos().y() + dy;
  // aggiungo il punto sulla retta congiungente gli ultimi due punti
  ch_.push_back(PM(x, y, 0., 0., ch_[1].m()));
}

void Chain::rem_point() { ch_.erase(ch_.end()); }

void Chain::restart() {
  for (size_t i = 1; i < ch_.size(); ++i) {
    ch_[i] = PM(hooke_.l() * i , 0., 0., 0., ch_[i].m());
  }
}