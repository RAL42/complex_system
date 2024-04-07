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
    // sign = 0;
    // throw std::runtime_error{"cross_product_z = 0"};
  }
  return sign;
}

vec x(PM const& pm1, PM const& pm2) { return pm2.pos() - pm1.pos(); }
// vettore che esce da pm1 e indica pm2

vec apply_hooke(PM const& pm1, PM const& pm2, Hooke const& hooke) {
  auto temp_x = x(pm1, pm2);
  std::cout << "temp_x = " << temp_x << '\n';
  std::cout << temp_x.norm() << '\n';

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
  double const factor = 1000;  // fattore moltiplicativo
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

vec f_0(PM const& prev, PM const& it, PM const& next, Hooke const& hooke) {
  std::cout << "dentro f_0\n";

  return apply_hooke(it, next, hooke) + apply_hooke(it, prev, hooke) +
         apply_gravity(it);
}
vec f_for(PM const& prevv, PM const& prev, PM const& it, PM const& next,
          Hooke const& hooke) {
              std::cout << "dentro f_for\n";

  return apply_hooke(it, next, hooke) + apply_hooke(it, prev, hooke) +
         apply_gravity(it) + apply_ext(prevv, prev, it);
  //+ random_term(it);
}
vec f_last(PM const& prevv, PM const& prev, PM const& it, Hooke const& hooke) {
    std::cout << "dentro f_last\n";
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

  if (i == 0) {
    //-------------------------
    std::cout << "nel rk i = " << i << "\n";

    //------------------------

    vec k1 = h * it_vel;
    vec l1 = h * f_0(prev, it, next, hooke_);

    PM kl1_prev(prev_pos + k1, prev_vel + l1, it.m());
    PM kl1_it(it_pos + k1, it_vel + l1, it.m());
    PM kl1_next(next_pos + k1, next_vel + l1, it.m());

    //-----------------------

    vec k2 = h * (it_vel + k1 * 0.5);
    vec l2 = h * f_0(prev + kl1_prev * 0.5, it + kl1_it * 0.5,
                     next + kl1_next * 0.5, hooke_);

    PM kl2_prevv(prevv_pos + k2, prevv_vel + l2, it.m());
    PM kl2_prev(prev_pos + k2, prev_vel + l2, it.m());
    PM kl2_it(it_pos + k2, it_vel + l2, it.m());
    PM kl2_next(next_pos + k2, next_vel + l2, it.m());

    //------------------------

    vec k3 = h * (it_vel + k2 * 0.5);
    vec l3 = h * f_0(prev + kl2_prev * 0.5, it + kl2_it * 0.5,
                     next + kl2_next * 0.5, hooke_);

    PM kl3_prevv(prevv_pos + k3, prevv_vel + l3, it.m());
    PM kl3_prev(prev_pos + k3, prev_vel + l3, it.m());
    PM kl3_it(it_pos + k3, it_vel + l3, it.m());
    PM kl3_next(next_pos + k3, next_vel + l3, it.m());

    //-------------------------

    vec k4 = h * (it_vel + k3);
    vec l4 = h * f_0(prev + kl3_prev, it + kl3_it, next + kl3_next, hooke_);

    it_pos += (k1 + 2 * k2 + 2 * k3 + k4) / 6;
    it_vel += (l1 + 2 * l2 + 2 * l3 + l4) / 6;

    return_pm = PM(it_pos, it_vel, it.m());

    // per il primo elemento (no f_ext)
    /*
    std::cout << "nel rk i = " << i << "\n";
        vec k1 = h * vel;
        vec l1 = h * f_0(prev, it, next, hooke_);

        vec k2 = h * (vel + l1 * 0.5);
        PM KL2(pos + k1 * 0.5, vel + l1 * 0.5, it.m());
        //     std::cout << "KL2.pos() = " << KL2.pos() << "KL2.vel() = " <<
        //     KL2.vel()<< '\n';
        //    std::cout << "(it+KL2).pos() = " << (it + KL2).pos() << "\n";

        vec l2 = h * f_0(prev + KL2, it + KL2, next + KL2, hooke_);

        vec k3 = h * (vel + l2 * 0.5);
        PM KL3(pos + k2 * 0.5, vel + l2 * 0.5, it.m());
        vec l3 = h * f_0(prev + KL3, it + KL3, next + KL3, hooke_);
        // std::cout << "Dopo l3\n";

        vec k4 = h * (vel + l3);
        PM KL4(pos + k3, vel + l3, it.m());
        vec l4 = h * f_0(prev + KL4, it + KL4, next + KL4, hooke_);
        // std::cout << "Dopo l4\n";

        pos += (k1 + 2 * k2 + 2 * k3 + k4) / 6;
        vel += (l1 + 2 * l2 + 2 * l3 + l4) / 6;
        // std::cout << "Dopo pos e vel\n";

        return_pm = PM(pos, vel, it.m());
        // std::cout << "PM\n";
    */

  } else if (i != 0 && i != ch_.size() - 2) {
    // per gli elementi nel ciclo for (F1 + F2 + F3 + F4)

    std::cout << "nel rk i = " << i << "\n";

    vec prevv_pos = prevv.pos();
    vec prevv_vel = prevv.vel();

    vec prev_pos = prev.pos();
    vec prev_vel = prev.vel();

    vec it_pos = it.pos();
    vec it_vel = it.vel();

    vec next_pos = next.pos();
    vec next_vel = next.vel();
    //------------------------

    vec k1 = h * it_vel;
    vec l1 = h * f_for(prevv, prev, it, next, hooke_);

    PM kl1_prevv(prevv_pos + k1, prevv_vel + l1, it.m());
    PM kl1_prev(prev_pos + k1, prev_vel + l1, it.m());
    PM kl1_it(it_pos + k1, it_vel + l1, it.m());
    PM kl1_next(next_pos + k1, next_vel + l1, it.m());

    //-----------------------

    vec k2 = h * (it_vel + k1 * 0.5);
    vec l2 = h * f_for(prevv + kl1_prevv * 0.5, prev + kl1_prev * 0.5,
                       it + kl1_it * 0.5, next + kl1_next * 0.5, hooke_);

    PM kl2_prevv(prevv_pos + k2, prevv_vel + l2, it.m());
    PM kl2_prev(prev_pos + k2, prev_vel + l2, it.m());
    PM kl2_it(it_pos + k2, it_vel + l2, it.m());
    PM kl2_next(next_pos + k2, next_vel + l2, it.m());

    //------------------------

    vec k3 = h * (it_vel + k2 * 0.5);
    vec l3 = h * f_for(prevv + kl2_prevv * 0.5, prev + kl2_prev * 0.5,
                       it + kl2_it * 0.5, next + kl2_next * 0.5, hooke_);

    PM kl3_prevv(prevv_pos + k3, prevv_vel + l3, it.m());
    PM kl3_prev(prev_pos + k3, prev_vel + l3, it.m());
    PM kl3_it(it_pos + k3, it_vel + l3, it.m());
    PM kl3_next(next_pos + k3, next_vel + l3, it.m());

    //-------------------------

    vec k4 = h * (it_vel + k3);
    vec l4 = h * f_for(prevv + kl3_prevv, prev + kl3_prev, it + kl3_it,
                       next + kl3_next, hooke_);

    it_pos += (k1 + 2 * k2 + 2 * k3 + k4) / 6;
    it_vel += (l1 + 2 * l2 + 2 * l3 + l4) / 6;

    return_pm = PM(it_pos, it_vel, it.m());

    /*
        std::cout << "nel rk i = " << i << "\n";

        vec k1 = h * vel;
        vec l1 = h * f_for(prevv, prev, it, next, hooke_);

        vec k2 = h * (vel + l1 * 0.5);
        PM KL2(pos + k1 * 0.5, vel + l1 * 0.5, it.m());
        vec l2 = h * f_for(prevv + KL2, prev + KL2, it + KL2, next + KL2,
       hooke_);

        vec k3 = h * (vel + l2 * 0.5);
        PM KL3(pos + k2 * 0.5, vel + l2 * 0.5, it.m());
        vec l3 = h * f_for(prevv + KL3, prev + KL3, it + KL3, next + KL3,
       hooke_);

        vec k4 = h * (vel + l3);
        PM KL4(pos + k3, vel + l3, it.m());
        vec l4 = h * f_for(prevv + KL4, prev + KL4, it + KL4, next + KL4,
       hooke_);

        pos += (k1 + 2 * k2 + 2 * k3 + k4) / 6;
        vel += (l1 + 2 * l2 + 2 * l3 + l4) / 6;

        PM return_pm(pos, vel, it.m());
    */
  } else {
    std::cout << "nel rk i = " << i << "\n";

    vec prevv_pos = prevv.pos();
    vec prevv_vel = prevv.vel();

    vec prev_pos = prev.pos();
    vec prev_vel = prev.vel();

    vec it_pos = it.pos();
    vec it_vel = it.vel();

    vec next_pos = next.pos();
    vec next_vel = next.vel();
    //------------------------

    vec k1 = h * it_vel;
    vec l1 = h * f_last(prevv, prev, it, hooke_);

    PM kl1_prevv(prevv_pos + k1, prevv_vel + l1, it.m());
    PM kl1_prev(prev_pos + k1, prev_vel + l1, it.m());
    PM kl1_it(it_pos + k1, it_vel + l1, it.m());
    PM kl1_next(next_pos + k1, next_vel + l1, it.m());

    //-----------------------

    vec k2 = h * (it_vel + k1 * 0.5);
    vec l2 = h * f_last(prevv + kl1_prevv * 0.5, prev + kl1_prev * 0.5,
                        it + kl1_it * 0.5, hooke_);

    PM kl2_prevv(prevv_pos + k2, prevv_vel + l2, it.m());
    PM kl2_prev(prev_pos + k2, prev_vel + l2, it.m());
    PM kl2_it(it_pos + k2, it_vel + l2, it.m());
    PM kl2_next(next_pos + k2, next_vel + l2, it.m());

    //------------------------

    vec k3 = h * (it_vel + k2 * 0.5);
    vec l3 = h * f_last(prevv + kl2_prevv * 0.5, prev + kl2_prev * 0.5,
                        it + kl2_it * 0.5, hooke_);

    PM kl3_prevv(prevv_pos + k3, prevv_vel + l3, it.m());
    PM kl3_prev(prev_pos + k3, prev_vel + l3, it.m());
    PM kl3_it(it_pos + k3, it_vel + l3, it.m());
    PM kl3_next(next_pos + k3, next_vel + l3, it.m());

    //-------------------------

    vec k4 = h * (it_vel + k3);
    vec l4 =
        h * f_last(prevv + kl3_prevv, prev + kl3_prev, it + kl3_it, hooke_);

    it_pos += (k1 + 2 * k2 + 2 * k3 + k4) / 6;
    it_vel += (l1 + 2 * l2 + 2 * l3 + l4) / 6;

    return_pm = PM(it_pos, it_vel, it.m());

    // per l'ultimo elemento (f_ext data dal penultimo elemento e no F3)

    /*std::cout << "nel rk last \n";

    vec k1 = h * vel;
    vec l1 = h * f_last(prevv, prev, it, hooke_);

    vec k2 = h * (vel + l1 * 0.5);
    PM KL2(pos + k1 * 0.5, vel + l1 * 0.5, it.m());
    vec l2 = h * f_last(prevv + KL2, prev + KL2, it + KL2, hooke_);

    vec k3 = h * (vel + l2 * 0.5);
    PM KL3(pos + k2 * 0.5, vel + l2 * 0.5, it.m());
    vec l3 = h * f_last(prevv + KL3, prev + KL3, it + KL3, hooke_);

    vec k4 = h * (vel + l3);
    PM KL4(pos + k3, vel + l3, it.m());
    vec l4 = h * f_last(prevv + KL4, prev + KL4, it + KL4, hooke_);

    pos += (k1 + 2 * k2 + 2 * k3 + k4) / 6;
    vel += (l1 + 2 * l2 + 2 * l3 + l4) / 6;

    PM return_pm(pos, vel, it.m());
    */
  }
  std::cout << "Prima del return\n";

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

   *state_it = solve(*state_it_copy, *(state_it_copy - 1), *state_it_copy,
                     *(state_it_copy + 1), dt, i);

   ++state_it;
   ++state_it_copy;
   ++i;
   assert(i == 2);
   assert((*state_it_copy).pos() == ch_copy[i + 1].pos());
   assert((*(state_it_copy - 1)).pos() == ch_copy[i].pos());

   *state_it = solve(*state_it_copy, *(state_last_copy - 1), *state_last_copy,
                     *(state_it_copy), dt, i);
 */
  for (; state_it != state_last; ++state_it, ++state_it_copy) {
    int i = std::distance(ch_.begin() + 1, state_it);

    std::cout << "\ni = " << i << '\n';
    std::cout << "it = " << (*state_it_copy).pos() << '\n';
    std::cout << "prev = " << (*(state_it_copy - 1)).pos() << '\n';

    *state_it = solve(*state_it_copy, *(state_it_copy - 1), *state_it_copy,
                      *(state_it_copy + 1), dt, i);
    // NOTA: GLI PASSO *STATE_IT_copy COME prevv GIUSTO PER PASSARGLI QUALCOSA,
    // NELLA FUNZIONE POI (CHIAMERà LA f_for) NON GLIELO FACCIO USARE
  }
  int i = ch_.size() - 2;
  std::cout << "i = " << i << '\n';
  std::cout << "it = " << (*state_last_copy).pos() << '\n';
  std::cout << "prev = " << (*(state_last_copy - 1)).pos() << '\n';

  *state_it = solve(*state_it_copy, *(state_last_copy - 1), *state_last_copy,
                    *(state_it_copy), dt, i);
  // NOTA: ANCHE QUI GLI PASSO *STATE_IT_COPY COME PREVV E COME NEXT GIUSTO PER
  // PASSARGLI QUALCOSA, NELLA FUNZIONE POI (CHIAMERà LA f_last) NON GLIELO
  // FACCIO USARE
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
  for (size_t i = 1; i < ch_.size(); i++) {
    ch_[i] = PM(hooke_.l() * i, 0., 0., 0., ch_[i].m());
  }
}