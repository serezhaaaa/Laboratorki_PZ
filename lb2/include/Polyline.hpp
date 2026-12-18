#pragma once
#include <vector>
#include "SVGElement.hpp"

struct Point{
    double x;
    double y;
};

class Polyline : public SVGElement{
    private:
        std::vector<Point> points;
    public:
        Polyline() = default;

        void add_point(Point point_);

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};
