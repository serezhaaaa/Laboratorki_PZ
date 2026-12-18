#pragma once
#include "SVGElement.hpp"

class Circle : public SVGElement{
    private:
        double cx;
        double cy;
        double r;
    public:
        Circle(double cx_, double cy_, double r_);

        void set_cx(double cx_);
        void set_cy(double cy_);
        void set_r(double r_);

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};
