#include "hooke.hpp"

/*
vec x(PM const& PM1, PM const& PM2) {
  return PM2.pos() - PM1.pos();
}
// vettore che esce da PM1 e indica PM2
*/

double Hooke::k() const { return k_; }

double Hooke::l() const { return l_; }

bool Hooke::operator==(Hooke const& k1) { return k_ == k1.k() && l_ == k1.l(); }

/*vec Hooke::compute_hooke(PM const& p1, PM const& p2) {
  vec temp_x = p1.pos() - p2.pos();
  vec f = k_ * (temp_x.norm() - l_) * temp_x / temp_x.norm();
  return f;
}*/

/*
vec Hooke::hooke_term(PM const& p1, PM const& p2) {
  vec temp_x = x(p1, p2);
  return -k_ * temp_x / temp_x.norm();
}  // sta per "termine di hooke", riferito all'ODE
*/