#pragma once
#include <optional>
#include "SVGElement.hpp"

class Rect : public SVGElement{
    private:
        double cx;
        double cy;
        double w;
        double h;
        std::optional<double> rx;
        std::optional<double> ry;
        std::optional<double> angle;

    public:
        Rect(double cx_, double cy_, double w_, double h_);

        void set_cx(double cx_);
        void set_cy(double cy_);
        void set_w(double w_);
        void set_h(double h_);
        void set_rx(double rx_);
        void set_ry(double ry_);
        void set_angle(double angle_);

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};