#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Shape.h"

/**
 * @brief Класс геометрической фигуры «Прямоугольник».
 */
class Rectangle final : public Shape {
private:
    double m_width;  ///< Ширина прямоугольника (> 0)
    double m_height; ///< Высота прямоугольника (> 0)

public:
    Rectangle();
    Rectangle(double width, double height);

    [[nodiscard]] double getWidth() const;
    [[nodiscard]] double getHeight() const;
    void setDimensions(double width, double height);

    [[nodiscard]] double getArea() const override;
    [[nodiscard]] double getPerimeter() const override;
    [[nodiscard]] std::string getTypeName() const override;
    [[nodiscard]] std::string getParamsInfo() const override;
    [[nodiscard]] std::string serialize() const override;
};

#endif // RECTANGLE_H
