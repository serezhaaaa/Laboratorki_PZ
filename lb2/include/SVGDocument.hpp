#pragma once
#include <vector>
#include <memory>
#include <string>
#include "SVGElement.hpp"

class SVGDocument{
    private:
        double width;
        double height;
        double vbmin_x;
        double vbmin_y;
        double vbwidth;
        double vbheight;
        std::vector<std::unique_ptr<SVGElement>> defs;
        std::vector<std::unique_ptr<SVGElement>> elements;
    public:
        SVGDocument(double width_, double height_, double vbmin_x_, double vbmin_y_, double vbwidth_, double vbheight_);
        
        void add_def(std::unique_ptr<SVGElement> defs_);
        void add_element(std::unique_ptr<SVGElement> elements_);

        std::string render() const;
        void save(const std::string& filename_) const;
};