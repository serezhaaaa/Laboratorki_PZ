#pragma once
#include "SVGElement.hpp"

class Line : public SVGElement{
    private:
        double x1;
        double y1;
        double x2;
        double y2;
    public:
        Line(double x1_, double y1_, double x2_, double y2_);

        void set_x1(double x1_);
        void set_y1(double y1_);
        void set_x2(double x2_);
        void set_y2(double y2_);

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};
