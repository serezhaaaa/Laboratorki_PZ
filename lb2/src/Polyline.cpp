#include <sstream>
#include <stdexcept>
#include "Polyline.hpp"

void Polyline::add_point(Point point_){
    points.push_back(point_);
}

std::string Polyline::render(size_t indent) const{
    if (points.size() < 2) {
        throw std::invalid_argument("Для ломаной необходимо как минимум 2 точки");
    }
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<polyline points=\"";
        for (size_t i = 0; i < points.size(); ++i) {
            if (i > 0) {
                out << ' ';
            }
            out << points[i].x << ',' << points[i].y;
    }

    out << "\"";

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

std::unique_ptr<SVGElement> Polyline::clone() const{
    return std::make_unique<Polyline>(*this);
}
