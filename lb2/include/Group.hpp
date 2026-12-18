#pragma once
#include <vector>
#include <memory>
#include "SVGElement.hpp"

class Group : public SVGElement{
    private:
        std::vector<std::unique_ptr<SVGElement>> children;
    public:
        Group() = default;
        Group(const Group& other);

        void add(std::unique_ptr<SVGElement> children_);
        size_t children_number() const;

        std::string render(size_t indent = 0) const override;
        std::unique_ptr<SVGElement> clone() const override;
};
