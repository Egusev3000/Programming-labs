#ifndef CIRCLE_H
#define CIRCLE_H

#include "Shape.h"

/**
 * @brief Класс геометрической фигуры «Круг».
 */
class Circle final : public Shape {
private:
    double m_radius; ///< Радиус круга (> 0)

public:
    Circle();
    explicit Circle(double radius);

    [[nodiscard]] double getRadius() const;
    void setRadius(double radius);

    [[nodiscard]] double getArea() const override;
    [[nodiscard]] double getPerimeter() const override;
    [[nodiscard]] std::string getTypeName() const override;
    [[nodiscard]] std::string getParamsInfo() const override;
    [[nodiscard]] std::string serialize() const override;
};

#endif // CIRCLE_H
