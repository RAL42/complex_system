#include "chain-copia.hpp"

#include <numeric>
// --------------------- FREE FUNCTION ---------------------

double d(Point const& Point1, Point const& Point2) {
  return (Point1.pos() - Point2.pos()).norm();
}

// vec gravity_term(Point const& p) { return vec(0., -9.81 * p.m()); }

// --------------------- CHAIN MEMBER CLASS ---------------------

Point Chain::solve(Point& prev, Point& it, Point& next, double const h) const {
  // rk4 per le x

  double const w2 = hooke_.k() / it.m();

  double dx1 = it.pos().x() - prev.pos().x();
  double dx2 = next.pos().x() - it.pos().x();
  double dy1 = it.pos().y() - prev.pos().y();
  double dy2 = next.pos().y() - it.pos().y();

  double norm1 = std::sqrt(dx1 * dx1 + dy1 * dy1);
  double lx1 = l * dx1 / norm1;
  double norm2 = std::sqrt(dx2 * dx2 + dy2 * dy2);
  double lx2 = l * dx2 / norm2;

  double x = dx1 - lx1 + dx2 - lx2;
  double vx = it.vel().x();

  print("dx1 = ", 1);
  print(dx1, 2);
  print("dx2 = ", 1);
  print(dx2, 2);
  print("dy1 = ", 1);
  print(dy1, 2);
  print("dy2 = ", 1);
  print(dy2, 2);
  print("norm1 = ", 1);
  print(norm1, 2);
  print("norm2 = ", 1);
  print(norm2, 2);
  print("lx1 = ", 1);
  print(lx1, 2);
  print("lx2 = ", 1);
  print(lx2, 2);

  double k1x = h * (-w2 * x);
  double l1x = h * vx;
  double k2x = h * (-w2 * (x + k1x * 0.5));
  double l2x = h * (vx + l1x * 0.5);
  double k3x = h * (-w2 * (x + k2x * 0.5));
  double l3x = h * (vx + l2x * 0.5);
  double k4x = h * (-w2 * (x + k3x));
  double l4x = h * (vx + l3x);

  print("k1 = ", 1);
  print(k1x, 2);
  print("k2 = ", 1);
  print(k2x, 2);
  print("k3 = ", 1);
  print(k3x, 2);
  print("k4 = ", 1);
  print(k4x, 2);

  x += (k1x + 2 * k2x + 2 * k3x + k4x) / 6;
  vx += (l1x + 2 * l2x + 2 * l3x + l4x) / 6;

  // rk4 per le y

  double ly1 = l * dy1 / norm1;
  double ly2 = l * dy2 / norm2;

  print("ly1 = ", 1);
  print(ly1, 2);
  print("ly2 = ", 1);
  print(ly2, 2);

  double y = dy1 - ly1 + dy2 - ly2;
  double vy = it.vel().y();

  double k1y = h * (-w2 * y - 9.81);
  double l1y = h * vy;
  double k2y = h * (-w2 * (y + k1y * 0.5) - 9.81);
  double l2y = h * (vx + l1y * 0.5);
  double k3y = h * (-w2 * (x + k2y * 0.5) - 9.81);
  double l3y = h * (vx + l2y * 0.5);
  double k4y = h * (-w2 * (x + k3y) - 9.81);
  double l4y = h * (vx + l3y);

  y += (k1y + 2 * k2y + 2 * k3y + k4y) / 6;
  vy += (l1y + 2 * l2y + 2 * l3y + l4y) / 6;

  std::cout << "(x,y) = (" << x << ", " << y << ")\n";
  std::cout << "(vx,vy) = (" << vx << ", " << vy << ")\n";

  return Point(x, y, vx, vy, it.m());
}

//

Point Chain::solve1(Point& prev, Point& it, double const h) const {
  // rk4 per le x

  double const w2 = hooke_.k() / it.m();

  double dx = it.pos().x() - prev.pos().x();
  double dy = it.pos().y() - prev.pos().y();

  double norm = std::sqrt(dx * dx + dy * dy);
  double lx = l * dx / norm;

  double x = dx - lx;
  double vx = it.vel().x();

  print("dx = ", 1);
  print(dx, 2);
  print("dy = ", 1);
  print(dy, 2);
  print("norm = ", 1);
  print(norm, 2);

  double k1x = h * (-w2 * x);
  double l1x = h * vx;
  double k2x = h * (-w2 * (x + k1x * 0.5));
  double l2x = h * (vx + l1x * 0.5);
  double k3x = h * (-w2 * (x + k2x * 0.5));
  double l3x = h * (vx + l2x * 0.5);
  double k4x = h * (-w2 * (x + k3x));
  double l4x = h * (vx + l3x);

  print("k1 = ", 1);
  print(k1x, 2);
  print("k2 = ", 1);
  print(k2x, 2);
  print("k3 = ", 1);
  print(k3x, 2);
  print("k4 = ", 1);
  print(k4x, 2);

  x += (k1x + 2 * k2x + 2 * k3x + k4x) / 6;
  vx += (l1x + 2 * l2x + 2 * l3x + l4x) / 6;

  // rk4 per le y

  double ly = l * dy / norm;

  print("lx = ", 1);
  print(lx, 2);

  print("ly = ", 1);
  print(ly, 2);

  double y = dy - ly;
  double vy = it.vel().y();

  double k1y = h * (-w2 * y - 9.81);
  double l1y = h * vy;
  double k2y = h * (-w2 * (y + k1y * 0.5) - 9.81);
  double l2y = h * (vx + l1y * 0.5);
  double k3y = h * (-w2 * (x + k2y * 0.5) - 9.81);
  double l3y = h * (vx + l2y * 0.5);
  double k4y = h * (-w2 * (x + k3y) - 9.81);
  double l4y = h * (vx + l3y);

  y += (k1y + 2 * k2y + 2 * k3y + k4y) / 6;
  vy += (l1y + 2 * l2y + 2 * l3y + l4y) / 6;

  std::cout << "(x,y) = (" << x << ", " << y << ")\n";
  std::cout << "(vx,vy) = (" << vx << ", " << vy << ")\n";

  return Point(x, y, vx, vy, it.m());
}

//

void Chain::evolve(Point& fixed, double const h) {
  std::vector<Point> chain_copy = chain_;

  auto state_it = chain_.begin();
  auto state_it_next = std::next(state_it);
  auto state_last = std::prev(chain_.end());

  auto state_it_copy = chain_copy.begin();
  auto state_it_next_copy = std::next(state_it_copy);
  auto state_last_copy = std::prev(chain_copy.end());

  for (; state_it != state_last;
       ++state_it, ++state_it_next, ++state_it_copy, ++state_it_next_copy) {
    if (std::distance(chain_.begin(), state_it) == 0) {
      print("\nelemento=", 1);
      print(std::distance(chain_.begin(), state_it), 2);

      *state_it = solve(fixed, *state_it_copy, *state_it_next_copy, h);
    } else {
      print("\nelemento=", 1);
      print(std::distance(chain_.begin(), state_it), 2);

      *state_it =
          solve(*(state_it_copy - 1), *state_it_copy, *state_it_next_copy, h);
    }
  }

  print("\nelemento=", 1);
  print(std::distance(chain_.begin(), state_it), 2);
  *state_last = solve1(*(state_last_copy - 1), *state_last_copy, h);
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
