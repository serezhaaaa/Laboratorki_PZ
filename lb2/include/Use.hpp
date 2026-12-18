#pragma once
#include <string>
#include "SVGElement.hpp"

class Use : public SVGElement{
    private:
        std::string ref;
        double x = 0;
        double y = 0;
    public:
        Use(const std::string& ref_);

        void set_ref(const std::string& ref_);
        void set_x(double x_);
        void set_y(double y_);

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};