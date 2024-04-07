#include "chain.hpp"

#include <numeric>
// --------------------- FREE FUNCTION ---------------------

double d(Point const& Point1, Point const& Point2) {
  return (Point1.pos() - Point2.pos()).norm();
}

vec gravity_term(Point const& p) { return vec(0., -9.81 * p.m()); }

// --------------------- CHAIN MEMBER CLASS ---------------------

Point Chain::solve(Point point, vec f, double const h) const {

  double k1 = h * (-w2 * point.pos().x());
  double l1 = h * 
  double k2;
  double k3;
  double k4;

  // point += ;

  return point;
}

void Chain::evolve(Point const& fixed, double const h, double const w) {
  std::vector<Point> chain_copy = chain_;

  auto state_it = chain_.begin();
  auto state_it_next = std::next(state_it);
  auto state_last = std::prev(chain_.end());

  auto state_it_copy = chain_copy.begin();
  auto state_it_next_copy = std::next(state_it_copy);
  auto state_last_copy = std::prev(chain_copy.end());

  vec f_prev = f(*state_it_copy, fixed);
  // forza esercitata dal punto fisso sul primo della catena

  for (; state_it != state_last;
       ++state_it, ++state_it_next, ++state_it_copy, ++state_it_next_copy) {
    vec F = f(*state_it_copy, *state_it_next_copy);
    // forza esercitata dall'elemento successivo su quello
    // corrente, più la forza peso

    *state_it = solve(*state_it_copy, F + f_prev, h);
    // aggiorna posizione e velocità del punto materiale date le forze appena
    // calcolate

    f_prev = f(*state_it_next_copy, *state_it_copy);

    // calcolo la forza esercitata dala primo punto sul successivo, per il
    // calcolo successivo al prossimo ciclo
  }

  vec F = gravity_term(*state_last_copy);
  // forza esercitata dal primo punto della chain sull'ultimo

  *state_last = solve(*state_last_copy, F + f_prev, h);
};

Hooke Chain::get_hooke() { return hooke_; };

double Chain::kin_energy() const {
  auto kin_en = 0.;
  for (auto const& i : chain_) {
    kin_en += 0.5 * i.m() * pow(i.vel().norm(), 2);
  }
  std::accumulate(chain_.begin(), chain_.end(), 0,
                  [](const double& sum, const Point& point) {
                    return sum + 0.5 * point.m() * point.vel().norm() *
                                     point.vel().norm();
                  });

  return kin_en;
}

double Chain::pot_energy() const {
  auto pot_en = 0.;
  for (auto it = chain_.begin(); it != std::prev(chain_.end()); ++it) {
    auto temp_x = (x(*it, *(it + 1)).norm() - hooke_.l()) * x(*it, *(it + 1)) /
                  x(*it, *(it + 1)).norm();
    auto const dx = temp_x.norm();
    pot_en += 0.5 * hooke_.k() * dx * dx;
  }
  auto temp = x(*(std::prev(chain_.end())), *(chain_.begin()));
  auto temp_x = (temp.norm() - hooke_.l()) * temp / temp.norm();
  auto const dx = temp_x.norm();

  pot_en += 0.5 * hooke_.k() * dx * dx;
  return pot_en;
}

std::size_t Chain::size() const { return chain_.size(); }

void Chain::push_back(Point const& point) { chain_.push_back(point); }

std::vector<Point> const& Chain::state() const { return chain_; }

Point Chain::operator[](int i) { return chain_[i]; }
