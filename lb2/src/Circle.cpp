#include <stdexcept>
#include <sstream>
#include "Circle.hpp"

Circle::Circle(double cx_, double cy_, double r_) : cx(cx_), cy(cy_), r(r_){
    if (r_ <= 0){
        throw std::invalid_argument("Радиус должен быть больше нуля");
    }
}

void Circle::set_cx(double cx_){
    cx = cx_;
}

void Circle::set_cy(double cy_){
    cy = cy_;
}

void Circle::set_r(double r_){
    if (r_ <= 0){
        throw std::invalid_argument("Радиус должен быть больше нуля");
    }
    r = r_;
}

std::string Circle::render(size_t indent) const{
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<circle"
        << " cx=\"" << cx << "\""
        << " cy=\"" << cy << "\""
        << " r=\"" << r << "\"";

    if (!id.empty()) out << " id=\"" << id << "\"";
    if (!className.empty()) out << " class=\"" << className << "\"";
    if (!fill.empty()) out << " fill=\"" << fill << "\"";
    if (!stroke.empty()) out << " stroke=\"" << stroke << "\"";
    if (strokeWidth) out << " stroke-width=\"" << *strokeWidth << "\"";
    if (opacity) out << " opacity=\"" << *opacity << "\"";

    if (!transform.empty()) {
        out << " transform=\"" << transform;
        out << "\"";
    }

    out << "/>\n";
    return out.str();
}

std::unique_ptr<SVGElement> Circle::clone() const{
    return std::make_unique<Circle>(*this);
}
