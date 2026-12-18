#include <string>
#include <stdexcept>
#include <sstream>
#include "Use.hpp"

Use::Use(const std::string& ref_){
    set_ref(ref_);
}

void Use::set_ref(const std::string& ref_){
    if ((ref_ == "") || (std::string("_QWERTYUIOPASDFGHJKLZXCVBNMqwertyuiopasdfghjklzxcvbnm").find(ref_[0]) == std::string::npos) || (ref_.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") != std::string::npos)){
        throw std::invalid_argument("Некорректная ссылка на шаблон");
    }
    ref = ref_;
}

void Use::set_x(double x_){
    x = x_;
}

void Use::set_y(double y_){
    y = y_;
}

std::string Use::render(size_t indent) const{
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<use"
        << " href = \"#" << ref << "\""
        << " x=\"" << x << "\""
        << " y=\"" << y << "\"";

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

std::unique_ptr<SVGElement> Use::clone() const{
    return std::make_unique<Use>(*this);
}
