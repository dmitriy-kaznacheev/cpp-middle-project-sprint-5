#include "geometry.hpp"
#include "intersections.hpp"
#include <gtest/gtest.h>
#include <optional>

using namespace geometry;
using namespace geometry::intersections;

TEST(intersections, line_vs_line) {
    Line l1{{-20., -20.}, {+20., +20.}};
    Line l2{{-20., +20.}, {+20., -20.}};
    Line l3{{+30., +30.}, {+40., +40.}};

    {
        auto actual = Point2D{0., 0.};
        auto expected = GetIntersectPoint(l1, l2);
        EXPECT_EQ(actual, expected);
    }

    {
        // TODO возможно нужно отобразить весь отрезок?
        auto actual = std::nullopt;
        auto expected = GetIntersectPoint(l1, l1);
        EXPECT_EQ(actual, expected);
    }

    {
        auto actual = std::nullopt;
        auto expected = GetIntersectPoint(l1, l3);
        EXPECT_EQ(actual, expected);
    }
}