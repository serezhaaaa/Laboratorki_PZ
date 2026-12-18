#include <sstream>
#include <stdexcept>
#include "Rect.hpp"

Rect::Rect(double cx_, double cy_, double w_, double h_):cx(cx_), cy(cy_), w(w_), h(h_){
    if (w_ <= 0){
        throw std::invalid_argument("Ширина не может быть меньше или равна 0");
    }
    if (h_ <= 0){
        throw std::invalid_argument("Высота не может быть меньше или равна 0");
    }
}

void Rect::set_cx(double cx_){
    cx = cx_;
}

void Rect::set_cy(double cy_){
    cy = cy_;
}

void Rect::set_w(double w_){
    if (w_ <= 0){
        throw std::invalid_argument("Ширина не может быть меньше или равна 0");
    }
    w = w_;
}

void Rect::set_h(double h_){
    if (h_ <= 0){
        throw std::invalid_argument("Высота не может быть меньше или равна 0");
    }
    h = h_;
}

void Rect::set_rx(double rx_){
    if (rx_ < 0 || rx_ > (w / 2)){
        throw std::invalid_argument("Некорректное значение горизонтального радиуса скругления");
    }
    rx = rx_;
}

void Rect::set_ry(double ry_){
    if (ry_ < 0 || ry_ > (h / 2)){
        throw std::invalid_argument("Некорректное значение вертикального радиуса скругления");
    }
    ry = ry_;
}

void Rect::set_angle(double angle_){
    angle = angle_;
}

std::string Rect::render(size_t indent) const {
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<rect"
        << " x=\"" << cx - w / 2 << "\""
        << " y=\"" << cy - h / 2 << "\""
        << " width=\"" << w << "\""
        << " height=\"" << h << "\"";

    if (rx) out << " rx=\"" << *rx << "\"";
    if (ry) out << " ry=\"" << *ry << "\"";

    if (!id.empty()) out << " id=\"" << id << "\"";
    if (!className.empty()) out << " class=\"" << className << "\"";
    if (!fill.empty()) out << " fill=\"" << fill << "\"";
    if (!stroke.empty()) out << " stroke=\"" << stroke << "\"";
    if (strokeWidth) out << " stroke-width=\"" << *strokeWidth << "\"";
    if (opacity) out << " opacity=\"" << *opacity << "\"";

    if (!transform.empty() || angle) {
        out << " transform=\"" << transform;
        if (angle) {
            if (!transform.empty()) out << " ";
            out << "rotate(" << *angle << ", " << cx << ", " << cy << ")";
        }
        out << "\"";
    }

    out << "/>\n";
    return out.str();
}

std::unique_ptr<SVGElement> Rect::clone() const{
    return std::make_unique<Rect>(*this);
}
