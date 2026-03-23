#include <pybind11/pybind11.h>
#include <pybind11/stl.h>  // для автоматического преобразования векторов
#include <cmath>
#include <vector>

namespace py = pybind11;

// ---------- функции для работы с векторами как со списками ----------
std::vector<double> vector_add(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vectors must have the same size");
    }
    std::vector<double> result(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = a[i] + b[i];
    }
    return result;
}

std::vector<double> vector_sub(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vectors must have the same size");
    }
    std::vector<double> result(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = a[i] - b[i];
    }
    return result;
}

double dot_product(const std::vector<double>& a, const std::vector<double>& b) {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vectors must have the same size");
    }
    double sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += a[i] * b[i];
    }
    return sum;
}

// ---------- класс Vector3D ----------
class Vector3D {
public:
    Vector3D(double x, double y, double z) : x_(x), y_(y), z_(z) {}

    double length() const {
        return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
    }

    Vector3D normalize() const {
        double len = length();
        if (len == 0) {
            throw std::runtime_error("Cannot normalize zero vector");
        }
        return Vector3D(x_ / len, y_ / len, z_ / len);
    }

    // геттеры для доступа к компонентам
    double x() const { return x_; }
    double y() const { return y_; }
    double z() const { return z_; }

    // для удобства можно добавить операторы сложения и т.д., но по заданию достаточно методов
private:
    double x_, y_, z_;
};

// ---------- экспорт в Python через pybind11 ----------
PYBIND11_MODULE(lesson_10_5, m) {
    m.doc() = "Vector algebra module";

    // Экспорт функций
    m.def("vector_add", &vector_add, "Add two vectors (lists of numbers)");
    m.def("vector_sub", &vector_sub, "Subtract two vectors");
    m.def("dot_product", &dot_product, "Dot product of two vectors");

    // Экспорт класса Vector3D
    py::class_<Vector3D>(m, "Vector3D")
        .def(py::init<double, double, double>(), "Construct a 3D vector")
        .def("length", &Vector3D::length, "Return the length of the vector")
        .def("normalize", &Vector3D::normalize, "Return a normalized copy of the vector")
        .def_property_readonly("x", &Vector3D::x, "X component")
        .def_property_readonly("y", &Vector3D::y, "Y component")
        .def_property_readonly("z", &Vector3D::z, "Z component")
        .def("__repr__", [](const Vector3D& v) {
            return "<Vector3D(" + std::to_string(v.x()) + ", " +
                   std::to_string(v.y()) + ", " + std::to_string(v.z()) + ")>";
        });
}
