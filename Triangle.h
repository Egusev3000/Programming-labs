#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Shape.h"

/**
 * @brief Класс геометрической фигуры «Треугольник».
 */
class Triangle final : public Shape {
private:
    double m_a; ///< Первая сторона треугольника
    double m_b; ///< Вторая сторона треугольника
    double m_c; ///< Третья сторона треугольника

public:
    Triangle();
    Triangle(double a, double b, double c);

    void setSides(double a, double b, double c);

    [[nodiscard]] double getArea() const override;
    [[nodiscard]] double getPerimeter() const override;
    [[nodiscard]] std::string getTypeName() const override;
    [[nodiscard]] std::string getParamsInfo() const override;
    [[nodiscard]] std::string serialize() const override;
};

#endif // TRIANGLE_H
