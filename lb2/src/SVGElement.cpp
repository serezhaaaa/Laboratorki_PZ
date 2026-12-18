#include <string>
#include <optional>
#include <stdexcept>
#include "SVGElement.hpp"

void SVGElement::set_id(const std::string& id_){
    if (!id_.empty() &&
        (std::string("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_").find(id_[0]) == std::string::npos ||
        id_.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") != std::string::npos)){
            throw std::invalid_argument("Некорректный id");
    }
    id = id_;
}

void SVGElement::set_className(const std::string& className_){
    if (className_.find_first_of("\"'<>#&") != std::string::npos){
        throw std::invalid_argument("Некорректное имя класса");
    }
    className = className_;
}

void SVGElement::set_fill(const std::string& fill_){
    fill = fill_;
}

void SVGElement::set_stroke(const std::string& stroke_){
    stroke = stroke_;
}

void SVGElement::set_strokeWidth(double strokeWidth_){
    if (strokeWidth_<0){
        throw std::invalid_argument("Ширина не может быть отрицательной");
    }
    strokeWidth = strokeWidth_;
}

void SVGElement::set_opacity(double opacity_){
    if (opacity_<0 || opacity_>1){
        throw std::invalid_argument("Прозрачность должна быть в интервале [0;1]");
    }
    opacity = opacity_;
}

void SVGElement::set_transform(const std::string& transform_){
    transform = transform_;
}


const std::string& SVGElement::get_id() const{
    return id;
}

const std::string& SVGElement::get_className() const{
    return className;
}

const std::string& SVGElement::get_fill() const{
    return fill;
}

const std::string& SVGElement::get_stroke() const{
    return stroke;
}

std::optional<double> SVGElement::get_strokeWidth() const{
    return strokeWidth;
}

std::optional<double> SVGElement::get_opacity() const{
    return opacity;
}

const std::string& SVGElement::get_transform() const{
    return transform;
}

std::string SVGElement::strspace(size_t level) const{
    return std::string (level * 2, ' ');
}
