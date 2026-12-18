#pragma once
#include <string>
#include "SVGElement.hpp"

class Path : public SVGElement{
    private:
        std::string d;
        bool flag = false;
        std::string dasharray;
        std::string linecap;
        std::string linejoin;
    public:
        Path() = default;
        
        Path& moveTo(double x_, double y_);
        Path& lineTo(double x_, double y_);
        Path& quadTo(double x1_, double y1_, double x_, double y_);
        Path& cubicTo(double x1_, double y1_, double x2_, double y2_, double x_, double y_);
        Path& closePath();

        void set_dasharray(const std::string& dasharray_);
        void set_linecap(const std::string& linecap_);
        void set_linejoin(const std::string& linejoin_);

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};
