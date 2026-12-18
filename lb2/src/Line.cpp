#include <sstream>
#include "Line.hpp"

Line::Line(double x1_, double y1_, double x2_, double y2_) : x1(x1_), y1(y1_), x2(x2_), y2(y2_){}

void Line::set_x1(double x1_){
    x1 = x1_;
}

void Line::set_y1(double y1_){
    y1 = y1_;
}

void Line::set_x2(double x2_){
    x2 = x2_;
}

void Line::set_y2(double y2_){
    y2 = y2_;
}

std::string Line::render(size_t indent) const{
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<line"
        << " x1=\"" << x1 << "\""
        << " y1=\"" << y1 << "\""
        << " x2=\"" << x2 << "\""
        << " y2=\"" << y2 << "\"";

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

std::unique_ptr<SVGElement> Line::clone() const{
    return std::make_unique<Line>(*this);
}
