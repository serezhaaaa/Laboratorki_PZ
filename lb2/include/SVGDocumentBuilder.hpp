#pragma once
#include "SVGDocument.hpp"

class SVGDocumentBuilder{
    private:
        double width = 800;
        double height = 600;
        double vbmin_x = 0.0;
        double vbmin_y = 0.0;
        double vbwidth = 800;
        double vbheight = 600;
        std::vector<std::unique_ptr<SVGElement>> defs;
        std::vector<std::unique_ptr<SVGElement>> elements;
    public:
        SVGDocumentBuilder() = default;

        SVGDocumentBuilder& set_width(double width_);
        SVGDocumentBuilder& set_height(double height_);
        SVGDocumentBuilder& set_viewBox(double vbmin_x_, double vbmin_y_, double vbwidth_, double vbheight_);

        void add_def(std::unique_ptr<SVGElement> defs_);
        void add_element(std::unique_ptr<SVGElement> elements_);

        SVGDocument build();
};