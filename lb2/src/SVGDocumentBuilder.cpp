#include <stdexcept>
#include "SVGDocumentBuilder.hpp"

SVGDocumentBuilder& SVGDocumentBuilder::set_width(double width_) {
    width = width_;
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::set_height(double height_) {
    height = height_;
    return *this;
}

SVGDocumentBuilder& SVGDocumentBuilder::set_viewBox(double vbmin_x_, double vbmin_y_, double vbwidth_, double vbheight_) {
    vbmin_x = vbmin_x_;
    vbmin_y = vbmin_y_;
    vbwidth = vbwidth_;
    vbheight = vbheight_;
    return *this;
}
void SVGDocumentBuilder::add_def(std::unique_ptr<SVGElement> defs_) {
    if (!defs_){
        throw std::invalid_argument("Переданный указатель пустой");
    }

    defs.push_back((std::move(defs_)));
}

void SVGDocumentBuilder::add_element(std::unique_ptr<SVGElement> elements_) {
    if (!elements_){
        throw std::invalid_argument("Переданный указатель пустой");
    }
    elements.push_back((std::move(elements_)));
}

SVGDocument SVGDocumentBuilder::build() {
    SVGDocument SVGDoc(
        width,
        height,
        vbmin_x,
        vbmin_y,
        vbwidth,
        vbheight
    );
    for (auto& defs_ : defs)
        SVGDoc.add_def(std::move(defs_));
    defs.clear();
    for (auto& elements_ : elements)
        SVGDoc.add_element(std::move(elements_));
    elements.clear();
    return SVGDoc;
}
