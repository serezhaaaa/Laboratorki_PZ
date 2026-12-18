#include <sstream>
#include <fstream>
#include <stdexcept>
#include "SVGDocument.hpp"

SVGDocument::SVGDocument(double width_, double height_, double vbmin_x_, double vbmin_y_, double vbwidth_, double vbheight_):
    width(width_), 
    height(height_), 
    vbmin_x(vbmin_x_), 
    vbmin_y(vbmin_y_), 
    vbwidth(vbwidth_), 
    vbheight(vbheight_){
        if (width_ <= 0){
            throw std::invalid_argument("Значение ширины должно быть больше нуля");
        }
        if (height_ <= 0){
            throw std::invalid_argument("Значение высоты должно быть больше нуля");
        }
        if (vbwidth_ <= 0){
            throw std::invalid_argument("Значение ширины viewBox должно быть больше нуля");
        }
        if (vbheight_ <= 0){
            throw std::invalid_argument("Значение высоты viewBox должно быть больше нуля");
        }
}

void SVGDocument::add_def(std::unique_ptr<SVGElement> defs_){
    if (!defs_){
        throw std::invalid_argument("Переданный указатель пустой");
    }
    if (defs_->get_id().empty()) {
        throw std::invalid_argument("Пустой id");
    }
    defs.push_back((std::move(defs_)));
}

void SVGDocument::add_element(std::unique_ptr<SVGElement> elements_){
    if (!elements_){
        throw std::invalid_argument("Переданный указатель пустой");
    }
    elements.push_back((std::move(elements_)));
}

std::string SVGDocument::render() const{
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\""
        << " width=\"" << width << "\""
        << " height=\"" << height << "\""
        << " viewBox=\"" << vbmin_x << " " << vbmin_y << " " << vbwidth << " " << vbheight << "\">\n";

    if (!defs.empty()) {
        out << "  <defs>\n";
        for (const auto& def : defs) {
            out << def->render(2);
        }
        out << "  </defs>\n";
    }

    for (const auto& elem : elements) {
        out << elem->render(1);
    }

    out << "</svg>\n";
    return out.str();
}

void SVGDocument::save(const std::string& filename_) const{
    std::ofstream file(filename_);
    if (!file.is_open()) {
        throw std::runtime_error("Невозможно открыть файл: " + filename_);
    }

    file << render();
}
