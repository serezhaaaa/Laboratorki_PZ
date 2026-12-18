#include <sstream>
#include <stdexcept>
#include "Path.hpp"

Path& Path::moveTo(double x_, double y_){
    std::ostringstream out;
    out << std::fixed;
    out.precision(6); 
    out << "M " << x_ << ' ' << y_;

    if (!d.empty()){
        d += ' ';
    }
    d += out.str();
    flag = true;
    return *this;
}

Path& Path::lineTo(double x_, double y_){
    if (!flag){
        throw std::invalid_argument("Path должен начинаться с moveTo");
    }

    std::ostringstream out;
    out << std::fixed;
    out.precision(6);
    out << "L " << x_ << ' ' << y_;

    if (!d.empty()){
        d += ' ';
    }
    d += out.str();
    return *this;
}

Path& Path::quadTo(double x1_, double y1_, double x_, double y_){
    if (!flag){
        throw std::invalid_argument("Path ещё не начат");
    }

    std::ostringstream out;
    out << std::fixed;
    out.precision(6);
    out << "Q " << x1_ << ' ' << y1_ << ' ' << x_ << ' ' << y_;

    if (!d.empty()){
        d += ' ';
    }
    d += out.str();

    return *this;
}

Path& Path::cubicTo(double x1_, double y1_, double x2_, double y2_, double x_, double y_) {
    if (!flag){
        throw std::invalid_argument("Path ещё не начат");
    }

    std::ostringstream out;
    out << std::fixed;
    out.precision(6);
    out << "C " << x1_ << ' ' << y1_ << ' ' << x2_ << ' ' << y2_ << ' ' << x_ << ' ' << y_;

    if (!d.empty()){
        d += ' ';
    }
    d += out.str();

    return *this;
}

Path& Path::closePath() {
    if (!flag){
        throw std::invalid_argument("Path ещё не начат");
    }

    if (!d.empty()){
        d += ' ';
    }
    d += 'Z';

    return *this;
}

void Path::set_dasharray(const std::string& dasharray_){
    if ((dasharray_ == "") || (dasharray_.find_first_of("\"\'<>&") != std::string::npos)){
        throw std::invalid_argument("Некорректное значение");
    }
    dasharray = dasharray_;
}

void Path::set_linecap(const std::string& linecap_){
    if (!(linecap_ == "butt" || linecap_ == "round" || linecap_ == "square")){
        throw std::invalid_argument("Некорректное значение");
    }
    linecap = linecap_;
}

void Path::set_linejoin(const std::string& linejoin_){
    if (!(linejoin_ == "miter" || linejoin_ == "round" || linejoin_ == "bevel")){
        throw std::invalid_argument("Некорректное значение");
    }
    linejoin = linejoin_;
}

std::string Path::render(size_t indent) const{
    if (d.empty()) {
        throw std::invalid_argument("Строка пустая");
    }
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<path"
    << " d=\"" << d << "\"";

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

    if (!dasharray.empty()){
        out << " stroke-dasharray=\"" << dasharray << "\"";
    }
    if (!linecap.empty()){
        out << " stroke-linecap=\"" << linecap << "\"";
    }
    if (!linejoin.empty()){
        out << " stroke-linejoin=\"" << linejoin << "\"";
    }

    out << "/>\n";
    return out.str();
}

std::unique_ptr<SVGElement> Path::clone() const{
    return std::make_unique<Path>(*this);
}
