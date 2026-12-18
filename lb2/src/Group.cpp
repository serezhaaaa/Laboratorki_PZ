#include <sstream>
#include <stdexcept>
#include "Group.hpp"

Group::Group(const Group& other) : SVGElement(other){
    for (const auto& item : other.children){
        children.push_back(item->clone());
    }
}

void Group::add(std::unique_ptr<SVGElement> children_){
    if (!children_){
        throw std::invalid_argument("Переданный указатель пустой");
    }
    children.push_back((std::move(children_)));
}

size_t Group::children_number() const{
    return std::size(children);
}

std::string Group::render(size_t indent) const{
    std::ostringstream out;
    out << std::fixed;
    out.precision(6);

    out << strspace(indent) << "<g";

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
    
    if (children.empty()) {
        out << "/>\n";
        return out.str();
    }

    if (!children.empty()) out << ">\n";
    for (const auto& item : children){
        out << item->render(indent + 1);
    }
    out << strspace(indent) << "</g>\n";

    return out.str();
}

std::unique_ptr<SVGElement> Group::clone() const{
    return std::make_unique<Group>(*this);
}
