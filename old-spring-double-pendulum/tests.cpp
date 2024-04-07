#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "point.hpp"

TEST_CASE("Testing point") {
  SUBCASE("testing update and get") {
    Point p1(1, 2, 3, 4, 5);
    Point p2(6, 7, 8, 9, 9);

    p1.update_x(23);
    p2.update_y(42);

    CHECK(p1.get_pos().x() == 23);
    CHECK(p2.get_pos().y() == 42);
  }
}