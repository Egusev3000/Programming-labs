#include "Circle.h"
#include <iomanip>
#include <numbers>
#include <sstream>
#include <stdexcept>

Circle::Circle() : m_radius(1.0) {}

Circle::Circle(double radius) : m_radius(1.0) {
    setRadius(radius);
}

double Circle::getRadius() const {
    return m_radius;
}

void Circle::setRadius(double radius) {
    if (radius <= 0.0) {
        throw std::invalid_argument("Радиус круга должен быть положительным числом.");
    }
    m_radius = radius;
}

double Circle::getArea() const {
    return std::numbers::pi * m_radius * m_radius;
}

double Circle::getPerimeter() const {
    return 2.0 * std::numbers::pi * m_radius;
}

std::string Circle::getTypeName() const {
    return "Круг";
}

std::string Circle::getParamsInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "R = " << m_radius;
    return oss.str();
}

std::string Circle::serialize() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4) << "CIRCLE;" << m_radius;
    return oss.str();
}
