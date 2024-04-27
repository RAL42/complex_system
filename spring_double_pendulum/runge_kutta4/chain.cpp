#include "chain.hpp"

#include <cassert>
#include <numeric>
// --------------------- FREE FUNCTION ---------------------

double d(vec const& vec1, vec const& vec2) { return (vec1 - vec2).norm(); }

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

vec x(vec const& vec1, vec const& vec2) { return vec2 - vec1; }

// vettore che esce da pm1 e indica pm2

vec apply_hooke(vec const& vec1, vec const& vec2, Hooke const& hooke) {
  // std::cout << "    hooke \n";
  auto temp_x = x(vec1, vec2);
  //  std::cout << "temp_x = " << temp_x << '\n';
  // std::cout << temp_x.norm() << '\n';
  vec temp_x_versor = temp_x / temp_x.norm();
  return hooke.k() * (temp_x.norm() - hooke.l()) * temp_x_versor;

}  // calcola la forza elastica esercitata da pm2 su pm1

vec apply_gravity(vec const& pm1) {
  // std::cout << "    gravity \n";
  return vec(0., -9.81);
  // massa = 1
}

vec apply_ext(vec const& prev, vec const& it, vec const& next) {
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
  // std::cout << "f_ext = " << f << '\n';
  // std::cout << "cos_theta = " << cos_theta
  //           << "; cos_theta_mezzi = " << cos_theta_mezzi << '\n';
  // std::cout << "x1 = " << x1 << "; x2 = " << x2 << '\n';
  //   std::cout<<"ort_v = " << ort_v << '\n';

  return f;
}

vec f_0(vec const& prev, vec const& it, vec const& next, Hooke const& hooke) {
  // std::cout << "   f_0\n";

  return apply_hooke(it, next, hooke) + apply_hooke(it, prev, hooke) +
         apply_gravity(it);
}
vec f_for(vec const& prevv, vec const& prev, vec const& it, vec const& next,
          Hooke const& hooke) {
  // std::cout << "   f_for\n";

  return apply_hooke(it, next, hooke) + apply_hooke(it, prev, hooke) +
         apply_gravity(it) + apply_ext(prevv, prev, it);
  //+ random_term(it);
}
vec f_last(vec const& prevv, vec const& prev, vec const& it,
           Hooke const& hooke) {
  // std::cout << "   f_last\n";
  return apply_hooke(it, prev, hooke) + apply_gravity(it) +
         apply_ext(prevv, prev, it);
};

// --------------------- CHAIN MEMBER CLASS ---------------------

PM Chain::solve(PM const& prevv, PM const& prev, PM const& it, PM const& next,
                double const h, int const i) const {
  // poiche la f prende dei PM (e non dei vec) come input, devo "convertire" i
  // "coefficienti" k1, l1, k2, l2 ecc (che sono vec) in dei PM, e poi sommarli
  // al "pos" e "vel", così come faccio in un rk "normale"

  PM return_pm(0, 0, 0, 0, it.m());

  vec prevv_pos = prevv.pos();
  vec prevv_vel = prevv.vel();

  vec prev_pos = prev.pos();
  vec prev_vel = prev.vel();

  vec it_pos = it.pos();
  vec it_vel = it.vel();

  vec next_pos = next.pos();
  vec next_vel = next.vel();

  // std::cout << " solve \n";

  if (i == 0) {
    //-------------------------
    // std::cout << "  i=" << i << "\n";

    //------------------------

    // std::cout<< "  k1/l1 \n";
    vec l1 = h * f_0(prev_pos, it_pos, next_pos, hooke_);
    vec k1 = h * it_vel;

    //-----------------------

    // std::cout<< "  k2/l2 \n";
    vec l2 = h * f_0(prev_pos + (k1 * 0.5), it_pos + (k1 * 0.5),
                     next_pos + (k1 * 0.5), hooke_);
    vec k2 = h * (it_vel + (l1 * 0.5));

    //------------------------

    // std::cout<< "  k3/l3 \n";
    vec l3 = h * f_0(prev_pos + (k2 * 0.5), it_pos + (k2 * 0.5),
                     next_pos + (k2 * 0.5), hooke_);
    vec k3 = h * (it_vel + (l2 * 0.5));

    //-------------------------

    // std::cout<< "  k4/l4 \n";
    vec l4 = h * f_0(prev_pos + k3, it_pos + k3, next_pos + k3, hooke_);
    vec k4 = h * (it_vel + l3);

    it_vel += (l1 + (2 * l2) + (2 * l3) + l4) / 6;
    it_pos += (k1 + (2 * k2) + (2 * k3) + k4) / 6;

    return_pm = PM(it_pos, it_vel, it.m());

  } else if (i != 0 && i != ch_.size() - 2) {
    // per gli elementi nel ciclo for (F1 + F2 + F3 + F4)

    // std::cout << "  i = " << i << "\n";

    //------------------------

    // std::cout<< "  k1/l1 \n";
    vec l1 = h * f_for(prevv_pos, prev_pos, it_pos, next_pos, hooke_);
    vec k1 = h * it_vel;

    //-----------------------

    // std::cout<< "  k2/l2 \n";
    vec l2 = h * f_for(prevv_pos + (k1 * 0.5), prev_pos + (k1 * 0.5),
                       it_pos + (k1 * 0.5), next_pos + (k1 * 0.5), hooke_);
    vec k2 = h * (it_vel + (l1 * 0.5));

    //------------------------

    // std::cout<< "  k3/l3 \n";
    vec l3 = h * f_for(prevv_pos + (k2 * 0.5), prev_pos + (k2 * 0.5),
                       it_pos + (k2 * 0.5), next_pos + (k2 * 0.5), hooke_);
    vec k3 = h * (it_vel + (l2 * 0.5));

    //-------------------------

    // std::cout<< "  k4/l4 \n";
    vec l4 = h * f_for(prevv_pos + k3, prev_pos + k3, it_pos + k3,
                       next_pos + k3, hooke_);
    vec k4 = h * (it_vel + l3);

    it_vel += (l1 + (2 * l2) + (2 * l3) + l4) / 6;
    it_pos += (k1 + (2 * k2) + (2 * k3) + k4) / 6;

    return_pm = PM(it_pos, it_vel, it.m());

  } else {
    // std::cout << "  i = " << i << "\n";

    //------------------------

    // std::cout<< "  k1/l1 \n";
    vec l1 = h * f_last(prevv_pos, prev_pos, it_pos, hooke_);
    vec k1 = h * it_vel;

    //-----------------------

    // std::cout<< "  k2/l2 \n";
    vec l2 = h * f_last(prevv_pos + (k1 * 0.5), prev_pos + (k1 * 0.5),
                        it_pos + (k1 * 0.5), hooke_);
    vec k2 = h * (it_vel + (l1 * 0.5));

    //------------------------

    // std::cout<< "  k3/l3 \n";
    vec l3 = h * f_last(prevv_pos + (k2 * 0.5), prev_pos + (k2 * 0.5),
                        it_pos + (k2 * 0.5), hooke_);
    vec k3 = h * (it_vel + (l2 * 0.5));

    //-------------------------

    // std::cout<< "  k4/l4 \n";
    vec l4 = h * f_last(prevv_pos + k3, prev_pos + k3, it_pos + k3, hooke_);
    vec k4 = h * (it_vel + l3);

    it_vel += (l1 + (2 * l2) + (2 * l3) + l4) / 6;
    it_pos += (k1 + (2 * k2) + (2 * k3) + k4) / 6;

    return_pm = PM(it_pos, it_vel, it.m());

    // per l'ultimo elemento (f_ext data dal penultimo elemento e no F3)
  }
  // std::cout << "Prima del return\n";

  return return_pm;
}

void Chain::evolve(double const dt) {
  bool anticlock = false;

  std::vector<PM> ch_copy = ch_;
  // copia della chain
  auto state_it = ch_.begin() + 1;
  auto state_last = std::prev(ch_.end());

  auto state_it_copy = ch_copy.begin() + 1;
  auto state_last_copy = std::prev(ch_copy.end());

  /* int i = std::distance(ch_.begin() + 1, state_it);
   assert(i == 0);
   assert((*state_it_copy).pos() == ch_copy[i + 1].pos());

   *state_it = solve(*state_it_copy, *(state_it_copy - 1), *state_it_copy,
                     *(state_it_copy + 1), dt, i);
   ++state_it;
   ++state_it_copy;
   ++i;
   assert(i == 1);
   assert((*state_it_copy).pos() == ch_copy[i + 1].pos());

   *state_it = solve(*(state_it_copy - 2), *(state_it_copy - 1), *state_it_copy,
                     *(state_it_copy + 1), dt, i);

   ++state_it;
   ++state_it_copy;
   ++i;
   assert(i == 2);
   assert((*state_it_copy).pos() == ch_copy[i + 1].pos());
   assert((*(state_it_copy - 1)).pos() == ch_copy[i].pos());

   *state_it = solve(*(state_it_copy - 2), *(state_it_copy - 1),
                     *state_it_copy, *(state_it_copy), dt, i);
 */
  ////////////////////

  // per quando ho un solo punto, altrimenti avrei state_it = state_last e non
  // farebbe niente
  if (ch_.size() == 2) {
    int i = std::distance(ch_.begin() + 1, state_it);
    assert(i == 0);

    *state_it = solve(*state_it_copy, *(state_it_copy - 1), *state_it_copy,
                      *(state_it_copy + 1), dt, i);
  }

  for (; state_it != state_last; ++state_it, ++state_it_copy) {
    int i = std::distance(ch_.begin() + 1, state_it);
    // std::cout << "\ni = " << i << '\n';
    // std::cout << "it = " << (*state_it_copy).pos() << '\n';
    // std::cout << "prev = " << (*(state_it_copy - 1)).pos() << '\n';
    if (i == 0) {
      *state_it = solve(*(state_it_copy), *(state_it_copy - 1), *state_it_copy,
                        *(state_it_copy + 1), dt, i);
      // NOTA: GLI PASSO *STATE_IT_copy COME prevv GIUSTO PER PASSARGLI
      // QUALCOSA, NELLA FUNZIONE POI (CHIAMERà LA f_0) NON GLIELO FACCIO
      // USARE
    } else if (i > 0) {
      *state_it = solve(*(state_it_copy - 2), *(state_it_copy - 1),
                        *state_it_copy, *(state_it_copy + 1), dt, i);
    }
  }
  if (ch_.size() > 2) {
    int i = ch_.size() - 2;
    // std::cout << "i = " << i << '\n';
    // std::cout << "it = " << (*state_last_copy).pos() << '\n';
    // std::cout << "prev = " << (*(state_last_copy - 1)).pos() << '\n';

    *state_it = solve(*(state_last_copy - 2), *(state_last_copy - 1),
                      *state_last_copy, *state_it_copy, dt, i);
    // NOTA: ANCHE QUI GLI PASSO *STATE_IT_COPY COME COME NEXT GIUSTO
    // PER PASSARGLI QUALCOSA, NELLA FUNZIONE POI (CHIAMERà LA f_last) NON
    // GLIELO FACCIO USARE
  }
};

/*







*/

double Chain::kin_energy() const {
  auto kin_en = 0.;
  /* for (auto const& i : ch_) {
     kin_en += 0.5 * i.m() * std::sqrt(i.vel().x() * i.vel().x() + i.vel().y() *
   i.vel().y());
   }*/
  kin_en = std::accumulate(
      ch_.begin(), ch_.end(), 0, [](const double& sum, const PM& pm) {
        return sum +
               0.5 * pm.m() *
                   (pm.vel().x() * pm.vel().x() + pm.vel().y() * pm.vel().y());
      });

  return kin_en;
}
// calcola l'energia cinetica totale della corda come somma di tutti i
// contributi di tutti gli elementi dati da K=0.5*m*v^2

double Chain::pot_energy() const {
  auto pot_en = 0.;
  for (auto it = ch_.begin(); it != std::prev(ch_.end()); ++it) {
    vec temp_x = x((*it).pos(), (*(it + 1)).pos());
    pot_en += 0.5 * hooke_.k() * pow((temp_x.norm() - hooke_.l()), 2);
  }
  vec temp_x = x((*(std::prev(ch_.end()))).pos(), (*(ch_.begin())).pos());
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
