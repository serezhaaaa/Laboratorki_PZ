#pragma once
#include <string>
#include <memory>
#include <optional>

class SVGElement{
    protected:
        std::string id;
        std::string className;
        std::string fill;
        std::string stroke;
        std::optional<double> strokeWidth;
        std::optional<double> opacity;
        std::string transform;

        SVGElement(const SVGElement& other) = default;

        std::string strspace(size_t level) const;
    public:
        SVGElement() = default;
        virtual ~SVGElement() = default;

        void set_id(const std::string& id_);
        void set_className(const std::string& className_);
        void set_fill(const std::string& fill_);
        void set_stroke(const std::string& stroke_);
        void set_strokeWidth(double strokeWidth_);
        void set_opacity(double opacity_);
        void set_transform(const std::string& transform_);

        const std::string& get_id() const;
        const std::string& get_className() const;
        const std::string& get_fill() const;
        const std::string& get_stroke() const;
        std::optional<double> get_strokeWidth() const;
        std::optional<double> get_opacity() const;
        const std::string& get_transform() const;

        virtual std::string render(size_t indent = 0) const = 0;
        virtual std::unique_ptr<SVGElement> clone() const = 0;
};