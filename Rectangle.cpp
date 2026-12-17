#include "Rectangle.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

Rectangle::Rectangle() : m_width(1.0), m_height(1.0) {}

Rectangle::Rectangle(double width, double height) : m_width(1.0), m_height(1.0) {
    setDimensions(width, height);
}

double Rectangle::getWidth() const {
    return m_width;
}

double Rectangle::getHeight() const {
    return m_height;
}

void Rectangle::setDimensions(double width, double height) {
    if (width <= 0.0 || height <= 0.0) {
        throw std::invalid_argument("Ширина и высота прямоугольника должны быть положительными.");
    }
    m_width = width;
    m_height = height;
}

double Rectangle::getArea() const {
    return m_width * m_height;
}

double Rectangle::getPerimeter() const {
    return 2.0 * (m_width + m_height);
}

std::string Rectangle::getTypeName() const {
    return "Прямоугольник";
}

std::string Rectangle::getParamsInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "W = " << m_width << ", H = " << m_height;
    return oss.str();
}

std::string Rectangle::serialize() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4) << "RECTANGLE;" << m_width << ';' << m_height;
    return oss.str();
}
