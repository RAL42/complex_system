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
    sign = 0;
    // throw std::runtime_error{"cross_product_z = 0"};
  }
  // std::cout << "cross_product_z = " << cross_product_z << '\n';
  // std::cout << "sign = " << sign << '\n';
  return sign;
}

vec x(PM const& pm1, PM const& pm2) { return pm2.pos() - pm1.pos(); }
// vettore che esce da pm1 e indica pm2

vec apply_hooke(PM const& pm1, PM const& pm2, Hooke const& hooke) {
  // std::cout << "    hooke \n";
  auto temp_x = x(pm1, pm2);
  //  std::cout << "temp_x = " << temp_x << '\n';
  // std::cout << temp_x.norm() << '\n';
  vec temp_x_versor = temp_x / temp_x.norm();
  return hooke.k() * (temp_x.norm() - hooke.l()) * temp_x_versor;

}   // calcola la forza elastica esercitata da pm2 su pm1

vec apply_gravity(PM const& pm1) {
  // std::cout << "    gravity \n";
  return vec(0., -pm1.m() * 9.81);
}

vec apply_ext(PM const& prev, PM const& it, PM const& next) {
  // std::cout << "    ext \n";

  vec x1 = x(it, prev);
  vec x2 = x(it, next);
  auto const cos_theta = (x1 * x2) / (x1.norm() * x2.norm());
  auto cos_theta_mezzi = sgn(x1, x2) * std::sqrt((1 + cos_theta) * .5);
  vec ort_v(-x2.y(), x2.x());
  // vettore ortogonale a x2. Lo faccio perchè applico questa forza
  // perpendicolarmente a NEXT
  double const factor = 10;  // fattore moltiplicativo
  auto f = factor * cos_theta_mezzi * ort_v / ort_v.norm();
  //std::cout << "f_ext = " << f << '\n';
  //std::cout << "cos_theta = " << cos_theta
  //          << "; cos_theta_mezzi = " << cos_theta_mezzi << '\n';
  //std::cout << "x1 = " << x1 << "; x2 = " << x2 << '\n';
  //  std::cout<<"ort_v = " << ort_v << '\n';

  return f;
}


vec f_0(PM const& prev, PM const& it, PM const& next, Hooke const& hooke) {
  // std::cout << "   f_0\n";

  return apply_hooke(it, next, hooke) + apply_hooke(it, prev, hooke) +
         apply_gravity(it);
}
vec f_for(PM const& prevv, PM const& prev, PM const& it, PM const& next,
          Hooke const& hooke) {
  // std::cout << "   f_for\n";

  return apply_hooke(it, next, hooke) + apply_hooke(it, prev, hooke) +
         apply_gravity(it)+ apply_ext(prevv, prev, it);
  //+ random_term(it);
}
vec f_last(PM const& prevv, PM const& prev, PM const& it, Hooke const& hooke) {
  // std::cout << "   f_last\n";
  return apply_hooke(it, prev, hooke) + apply_gravity(it) + apply_ext(prevv, prev, it);
};

// --------------------- CHAIN MEMBER CLASS ---------------------

std::vector<PM> Chain::euler(std::vector<PM> const& state, double const h,
                             int const i) const {
  std::vector<PM> increment;

  if (i == 0) {
    increment = state + f_0(state, hooke_);
  };

  if (i > 0 && i < state.size() - 2) {
    increment = state + f_for(state, hooke_);
  };

  if (i == state.size() - 2) {
    increment = state + f_for(state, hooke_);
  };

  return increment;
}

//
//
//
//

void Chain::rk4(double const dt) {
  auto const ch_copy = ch_;

  auto* state = &ch_;

  auto* state1 = &euler(*state, dt, 0);

  auto* state2 = &euler(*state + (*state1 * dt * 0.5), dt, 0);

  auto* state3 = &euler(*state + (*state2 * dt * 0.5), dt, 0);

  auto* state4 = &euler(*state + *state3 * dt, dt, 0);

  *state = (*state1 + 2 * *state2 + 2 * *state3 + *state4) *
           0.1666666666666666666666667;
};

/*







*/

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

std::vector<PM> const& Chain::state() { return ch_; }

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
  for (size_t i = 1; i < ch_.size(); i++) {
    ch_[i] = PM(hooke_.l() * i, 0., 0., 0., ch_[i].m());
  }
}

std::vector<PM> operator+(std::vector<PM>& vec1, std::vector<PM>& vec2) {
  if (vec1.size() >= vec2.size()) {
    for (int i = 0; i != vec2.size(); ++i) {
      vec1[i] += vec2[i];
    }
  } else {
    for (int i = 0; i != vec1.size(); ++i) {
      vec2[i] += vec1[i];
    }
  }
}

std::vector<PM> operator*(std::vector<PM>& vec, double const a) {
  for (int i = 0; i < vec.size(); ++i) {
    vec[i] = vec[i] * a;
  }
}

std::vector<PM> operator*(double const a, std::vector<PM>& vec) {
  for (int i = 0; i < vec.size(); ++i) {
    vec[i] = vec[i] * a;
  }
}
