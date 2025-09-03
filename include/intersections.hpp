#pragma once
#include "geometry.hpp"
#include <optional>
#include <variant>

namespace geometry::intersections {

using Intersection = std::variant<std::monostate, Point2D>;

class IntersectionVisitor {
public:
    Intersection operator()(const Line &l1, const Line &l2) const {
        const auto p1 = l1.start;
        const auto p2 = l1.end;
        const auto p3 = l2.start;
        const auto p4 = l2.end;

        const auto dir_12 = p1 - p2;
        const auto dir_42 = p4 - p2;
        const auto dir_43 = p4 - p3;

        // u * dir_12 + v * dir_43 = dir_42
        const auto det = dir_12.Cross(dir_43);
        if (is_equal_zero(det)) {  // параллельны или на одной прямой
            // TODO возможно нужно найти отрезок, если перекрываются?
            return std::monostate{};
        } else {  // пересекаются или нет
            // метод Крамера
            const auto det_u = dir_42.Cross(dir_43);
            const auto det_v = dir_12.Cross(dir_42);
            const auto u = det_u / det;
            const auto v = det_v / det;
            bool is_segments_intersect = ((0.0 <= u) && (u <= 1.0)) && ((0.0 <= v) && (v <= 1.0));
            if (is_segments_intersect) {
                const auto p = p1 * u + p2 * (1 - u);
                // const auto p = p3 * v + p4 * (1 - v);
                return p;
            }
        }
        return std::monostate{};
    }

    Intersection operator()(const Line &l, const Circle &c) const { return std::monostate{}; }

    Intersection operator()(const Circle &c1, const Circle &c2) const { return std::monostate{}; }

    Intersection operator()(auto &&, auto &&) const {
        throw std::logic_error{"search intersection for these shapes is not supported"};
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    const Intersection result = std::visit(IntersectionVisitor{}, shape1, shape2);
    return std::visit(
        [](auto &&arg) -> std::optional<Point2D> {
            using T = std::decay_t<decltype(arg)>;

            if constexpr (std::is_same_v<T, Point2D>) {
                return arg;
            }
            if constexpr (std::is_same_v<T, Line>) {
                return arg.start;
            }
            return std::nullopt;
        },
        result);
}

}  // namespace geometry::intersections