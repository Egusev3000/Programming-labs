#include "Triangle.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

Triangle::Triangle() : m_a(3.0), m_b(4.0), m_c(5.0) {}

Triangle::Triangle(double a, double b, double c) : m_a(3.0), m_b(4.0), m_c(5.0) {
    setSides(a, b, c);
}

void Triangle::setSides(double a, double b, double c) {
    if (a <= 0.0 || b <= 0.0 || c <= 0.0) {
        throw std::invalid_argument("Все стороны треугольника должны быть положительными.");
    }
    if (a + b <= c || a + c <= b || b + c <= a) {
        throw std::invalid_argument("Нарушено неравенство треугольника (сумма двух сторон должна быть больше третьей).");
    }
    m_a = a;
    m_b = b;
    m_c = c;
}

double Triangle::getArea() const {
    const double p = getPerimeter() / 2.0;
    return std::sqrt(p * (p - m_a) * (p - m_b) * (p - m_c));
}

double Triangle::getPerimeter() const {
    return m_a + m_b + m_c;
}

std::string Triangle::getTypeName() const {
    return "Треугольник";
}

std::string Triangle::getParamsInfo() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "a = " << m_a << ", b = " << m_b << ", c = " << m_c;
    return oss.str();
}

std::string Triangle::serialize() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(4)
        << "TRIANGLE;" << m_a << ';' << m_b << ';' << m_c;
    return oss.str();
}
