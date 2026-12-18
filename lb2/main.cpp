#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>
#include <stdexcept>
#include "Circle.hpp"
#include "Group.hpp"
#include "Path.hpp"
#include "Rect.hpp"
#include "SVGDocument.hpp"
#include "SVGDocumentBuilder.hpp"
#include "SVGElement.hpp"
#include "Use.hpp"
#include "Validation.hpp"
#ifdef _WIN32
#include <windows.h>
#endif

namespace{
    const double kLimit = 100000.0;

    void Rus(){
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
#endif
    }

    std::string num(double v){
        std::ostringstream out;
        out << std::fixed;
        out.precision(6);
        out << v;
        return out.str();
    }

    void readCanvas(SVGDocumentBuilder& builder){
        double width  = readDouble("Ширина холста (px): ", 1, 10000);
        double height = readDouble("Высота холста (px): ", 1, 10000);
        double vbX = readDouble("viewBox, min-x: ", -kLimit, kLimit);
        double vbY = readDouble("viewBox, min-y: ", -kLimit, kLimit);
        double vbW = readDouble("viewBox, ширина: ", 1, kLimit);
        double vbH = readDouble("viewBox, высота: ", 1, kLimit);
        builder.set_width(width).set_height(height).set_viewBox(vbX, vbY, vbW, vbH);
    }

    void saveDocument(SVGDocumentBuilder& builder, const std::string& fileName) {
        SVGDocument doc = builder.build();
        doc.save(fileName);
        std::cout << "\n[Успех]: Файл " << fileName << " успешно сгенерирован!\n";
    }

    void run_rect(){
        std::cout << "\n--- Задание 1: повернутый прямоугольник (Rect) ---\n";
        SVGDocumentBuilder builder;
        readCanvas(builder);
        double cx = readDouble("Центр cx: ", -kLimit, kLimit);
        double cy = readDouble("Центр cy: ", -kLimit, kLimit);
        double w  = readDouble("Ширина w: ", 0.001, kLimit);
        double h  = readDouble("Высота h: ", 0.001, kLimit);
        double rx = readDouble("Радиус скругления rx (0 - без скругления): ", 0, w / 2);
        double ry = readDouble("Радиус скругления ry (0 - без скругления): ", 0, h / 2);
        double angle = readDouble("Угол поворота (градусы): ", -360, 360);
        double dx = readDouble("Сдвиг dx: ", -kLimit, kLimit);
        double dy = readDouble("Сдвиг dy: ", -kLimit, kLimit);
        double scale = readDouble("Масштаб (больше 0, 1 - без изменения): ", 0.01, 100);
        std::string fill = readColor("Цвет заливки: ");
        std::string stroke = readColor("Цвет контура: ");
        double strokeWidth = readDouble("Толщина линии: ", 0, 1000);
        std::string fileName = readFileName("Имя выходного файла: ");

        auto rect = std::make_unique<Rect>(cx, cy, w, h);
        rect->set_rx(rx);
        rect->set_ry(ry);
        rect->set_angle(angle);
        rect->set_fill(fill);
        rect->set_stroke(stroke);
        rect->set_strokeWidth(strokeWidth);
        rect->set_transform("translate(" + num(dx) + ", " + num(dy) + ") scale(" + num(scale) + ")");

        builder.add_element(std::move(rect));
        saveDocument(builder, fileName);
    }

    std::unique_ptr<Group> buildLevel(int level, int total, double scale, double shift){
        static const std::vector<std::string> palette = {
            "#3B82F6", "#F59E0B", "#10B981", "#EF4444", "#8B5CF6"
        };
        size_t i = static_cast<size_t>(level);

        auto group = std::make_unique<Group>();
        if (level > 0){
            group->set_transform("translate(" + num(shift) + ", " + num(shift) +
                                ") scale(" + num(scale) + ")");
        }

        auto square = std::make_unique<Rect>(200, 200, 300, 300);
        square->set_fill(palette[i % palette.size()]);
        square->set_stroke("#1E293B");
        square->set_strokeWidth(2);

        auto circle = std::make_unique<Circle>(200, 200, 100);
        circle->set_fill(palette[(i + 1) % palette.size()]);
        circle->set_opacity(0.8);

        group->add(std::move(square));
        group->add(std::move(circle));

        if (level + 1 < total) {
            group->add(buildLevel(level + 1, total, scale, shift));
        }
        return group;
    }

    void run_group(){
        std::cout << "\n--- Задание 2: вложенные группы (Composite) ---\n";
        std::cout << "(Базовая фигура занимает область 0..400, возьмите viewBox 0 0 400 400)\n";
        SVGDocumentBuilder builder;
        readCanvas(builder);

        int levels = readInt("Количество уровней вложенности N (от 2 до 10): ", 2, 10);
        double scale = readDouble("Шаг масштабирования (от 0.1 до 1): ", 0.1, 1);
        double shift = readDouble("Шаг сдвига вложенных групп: ", -200, 200);
        double dx = readDouble("Сдвиг главной группы dx: ", -kLimit, kLimit);
        double dy = readDouble("Сдвиг главной группы dy: ", -kLimit, kLimit);
        double angle = readDouble("Поворот главной группы (градусы): ", -360, 360);
        std::string fileName = readFileName("Имя выходного файла: ");

        auto root = buildLevel(0, levels, scale, shift);
        root->set_transform("translate(" + num(dx) + ", " + num(dy) + ") rotate(" +
                            num(angle) + ", 200.000000, 200.000000)");

        builder.add_element(std::move(root));
        saveDocument(builder, fileName);
    }

    void run_path(){
        std::cout << "\n--- Задание 3: контур с кривыми Безье (Path) ---\n";
        SVGDocumentBuilder builder;
        readCanvas(builder);

        double x0 = readDouble("Начальная точка x0: ", -kLimit, kLimit);
        double y0 = readDouble("Начальная точка y0: ", -kLimit, kLimit);
        std::cout << "Кубическая кривая Безье:\n";
        double x1 = readDouble("  Первая управляющая точка x1: ", -kLimit, kLimit);
        double y1 = readDouble("  Первая управляющая точка y1: ", -kLimit, kLimit);
        double x2 = readDouble("  Вторая управляющая точка x2: ", -kLimit, kLimit);
        double y2 = readDouble("  Вторая управляющая точка y2: ", -kLimit, kLimit);
        double x3 = readDouble("  Конечная точка x3: ", -kLimit, kLimit);
        double y3 = readDouble("  Конечная точка y3: ", -kLimit, kLimit);
        int closed = readInt("Замкнуть контур? (1 - да, 0 - нет): ", 0, 1);
        std::string fill = readColor("Цвет заливки (none - без заливки): ");
        std::string stroke = readColor("Цвет контура: ");
        double strokeWidth = readDouble("Толщина линии: ", 0, 1000);
        int useDash = readInt("Задать stroke-dasharray? (1 - да, 0 - нет): ", 0, 1);
        std::string dash;
        if (useDash == 1){
            dash = readString("Значение dasharray (например, 10,5): ");
        }
        int cap = readInt("stroke-linecap (1 - butt, 2 - round, 3 - square): ", 1, 3);
        int join = readInt("stroke-linejoin (1 - miter, 2 - round, 3 - bevel): ", 1, 3);
        std::string fileName = readFileName("Имя выходного файла: ");

        static const char* caps[] = {"butt", "round", "square"};
        static const char* joins[] = {"miter", "round", "bevel"};

        auto path = std::make_unique<Path>();
        path->moveTo(x0, y0)
            .cubicTo(x1, y1, x2, y2, x3, y3)
            .lineTo(x3, y3 + 50)
            .quadTo((x0 + x3) / 2, y3 + 150, x0, y3 + 50);
        if (closed == 1){
            path->closePath();
        }
        path->set_fill(fill);
        path->set_stroke(stroke);
        path->set_strokeWidth(strokeWidth);
        if (!dash.empty()){
            path->set_dasharray(dash);
        }
        path->set_linecap(caps[cap - 1]);
        path->set_linejoin(joins[join - 1]);

        builder.add_element(std::move(path));
        saveDocument(builder, fileName);
    }

    void run_chessboard(){
        std::cout << "\n--- Шахматная доска (Composite + <use>) ---\n";
        std::cout << "(Размер холста и viewBox рассчитываются автоматически)\n";
        int rows = readInt("Количество строк N (1-26): ", 1, 26);
        int cols = readInt("Количество столбцов M (1-26): ", 1, 26);
        double cell = readDouble("Размер клетки (px): ", 1, 500);
        std::string lightColor = readColor("Цвет светлых клеток: ");
        std::string darkColor = readColor("Цвет тёмных клеток: ");
        int iso = readInt("Применить 3D-эффект изометрии? (1 - да, 0 - нет): ", 0, 1);
        std::string fileName = readFileName("Имя выходного файла: ");

        const double margin = 20.0;
        double boardW = cols * cell;
        double boardH = rows * cell;
        double tx = margin;
        double ty = margin;
        double canvasW = boardW + 2 * margin;
        double canvasH = boardH + 2 * margin;
        std::string transform;
        if (iso == 1){
            const double r2 = std::sqrt(2.0);
            tx = boardH / (2 * r2) + margin;
            canvasW = tx + boardW / r2 + margin;
            canvasH = ty + (boardW + boardH / 2) / r2 + margin;
            transform = "translate(" + num(tx) + ", " + num(ty) + ") rotate(45) scale(1, 0.5)";
        } 
        else{
            transform = "translate(" + num(tx) + ", " + num(ty) + ")";
        }

        SVGDocumentBuilder builder;
        builder.set_width(canvasW).set_height(canvasH).set_viewBox(0, 0, canvasW, canvasH);

        auto cellRect = std::make_unique<Rect>(cell / 2, cell / 2, cell, cell);
        cellRect->set_id("cell");
        cellRect->set_stroke("#666666");
        cellRect->set_strokeWidth(1);
        builder.add_def(std::move(cellRect));

        auto light = std::make_unique<Group>();
        light->set_id("light_cells");
        light->set_fill(lightColor);
        auto dark = std::make_unique<Group>();
        dark->set_id("dark_cells");
        dark->set_fill(darkColor);

        for (int i = 0; i < rows; ++i){
            for (int j = 0; j < cols; ++j){
                auto use = std::make_unique<Use>("cell");
                use->set_x(j * cell);
                use->set_y(i * cell);
                if ((i + j) % 2 == 0){
                    light->add(std::move(use));
                } else{
                    dark->add(std::move(use));
                }
            }
        }

        auto board = std::make_unique<Group>();
        board->set_id("board");
        board->set_transform(transform);
        board->add(std::move(light));
        board->add(std::move(dark));

        builder.add_element(std::move(board));
        saveDocument(builder, fileName);
    }

}

void show_menu(){
    std::cout << "\n=== Генератор векторной графики SVG (C++17/C++20) ===\n\n";
    std::cout << "1. Повернутый прямоугольник с аффинными трансформациями (Rect)\n\n";
    std::cout << "2. Иерархическая структура групп и паттерн Composite (Group)\n\n";
    std::cout << "3. Произвольные контуры и кривые Безье (Path)\n\n";
    std::cout << "4. Шахматная доска с аффинными преобразованиями на основе Composite\n\n";
    std::cout << "0. Выход из программы\n\n";
}

int main(){
    Rus();
    int choice = -1;
    while (choice != 0){
        try{
            show_menu();
            choice = readInt("Выберите пункт меню: ", 0, 4);

            switch (choice){
                case 1:
                    run_rect();
                    break;
                case 2:
                    run_group();
                    break;
                case 3:
                    run_path();
                    break;
                case 4:
                    run_chessboard();
                    break;
                case 0:
                    std::cout << "Завершение программы.\n";
                    break;
                default:
                    std::cout << "Неверный пункт меню. Попробуйте снова.\n";
                    break;
            }
        }
        catch (const std::exception& error){
            std::cout << "\n[Ошибка]: " << error.what() << '\n';
            if (std::cin.eof()) {
                break;
            }
        }
    }
    return 0;
}