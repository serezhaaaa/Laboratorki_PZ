#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include "Validation.hpp"

namespace{
    std::string trim(const std::string& s){
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos){
            return "";
        }
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    std::string toLower(std::string s){
        for (char& c : s){
            if (c >= 'A' && c <= 'Z'){
                c = static_cast<char>(c - 'A' + 'a');
            }
        }
        return s;
    }

    std::string readLine(){
        std::string line;
        if (!std::getline(std::cin, line)){
            throw std::runtime_error("Ввод прерван");
        }
        return line;
    }

    bool isValidRgbPart(const std::string& part){
        std::string p = trim(part);
        if (p.empty() || p.size() > 3){
            return false;
        }
        if (p.find_first_not_of("0123456789") != std::string::npos){
            return false;
        }
        return std::stoi(p) <= 255;
    }

}

bool isValidColor(const std::string& color){
    std::string c = toLower(trim(color));
    if (c.empty()){
        return false;
    }

    if (c[0] == '#'){
        if (c.size() != 4 && c.size() != 7){
            return false;
        }
        return c.find_first_not_of("0123456789abcdef", 1) == std::string::npos;
    }

    if (c.compare(0, 4, "rgb(") == 0){
        if (c.size() < 5 || c.back() != ')'){
            return false;
        }
        std::string inner = c.substr(4, c.size() - 5);

        std::vector<std::string> parts;
        size_t start = 0;
        while (true){
            size_t pos = inner.find(',', start);
            if (pos == std::string::npos){
                parts.push_back(inner.substr(start));
                break;
            }
            parts.push_back(inner.substr(start, pos - start));
            start = pos + 1;
        }

        if (parts.size() != 3){
            return false;
        }
        for (const auto& part : parts){
            if (!isValidRgbPart(part)){
                return false;
            }
        }
        return true;
    }

    static const std::vector<std::string> names = {
        "none", "black", "white", "red", "green", "blue", "yellow",
        "orange", "purple", "gray", "grey", "brown", "pink", "cyan",
        "magenta", "navy", "teal", "silver", "gold"
    };
    return std::find(names.begin(), names.end(), c) != names.end();
}

bool isValidFileName(const std::string& name){
    std::string n = trim(name);
    if (n.empty()){
        return false;
    }
    return n.find_first_of("\\/:*?\"<>|") == std::string::npos;
}

std::string ensureSvgExtension(const std::string& name){
    if (name.size() >= 4 && name.compare(name.size() - 4, 4, ".svg") == 0){
        return name;
    }
    return name + ".svg";
}

int readInt(const std::string& prompt, int min, int max){
    while (true){
        std::cout << prompt;
        std::istringstream iss(readLine());

        int value;
        char extra;
        if (!(iss >> value) || (iss >> extra)){
            std::cout << "Ошибка: введите целое число.\n";
            continue;
        }
        if (value < min || value > max){
            std::cout << "Ошибка: значение должно быть от " << min
                      << " до " << max << ".\n";
            continue;
        }
        return value;
    }
}

double readDouble(const std::string& prompt, double min, double max){
    while (true){
        std::cout << prompt;
        std::istringstream iss(readLine());

        double value;
        char extra;
        if (!(iss >> value) || (iss >> extra) || !std::isfinite(value)){
            std::cout << "Ошибка: введите число (дробная часть через точку).\n";
            continue;
        }
        if (value < min || value > max){
            std::cout << "Ошибка: значение должно быть от " << min
                      << " до " << max << ".\n";
            continue;
        }
        return value;
    }
}

std::string readString(const std::string& prompt){
    while (true){
        std::cout << prompt;
        std::string s = trim(readLine());
        if (s.empty()){
            std::cout << "Ошибка: строка не может быть пустой.\n";
            continue;
        }
        return s;
    }
}

std::string readColor(const std::string& prompt){
    while (true) {
        std::cout << prompt;
        std::string s = trim(readLine());
        if (!isValidColor(s)){
            std::cout << "Ошибка: допустимы #RGB, #RRGGBB, rgb(r,g,b) "
                         "или имя цвета (например, red, black, none).\n";
            continue;
        }
        return toLower(s);
    }
}

std::string readFileName(const std::string& prompt){
    while (true){
        std::cout << prompt;
        std::string s = trim(readLine());
        if (!isValidFileName(s)){
            std::cout << "Ошибка: имя файла пустое или содержит "
                         "недопустимые символы.\n";
            continue;
        }
        return ensureSvgExtension(s);
    }
}
