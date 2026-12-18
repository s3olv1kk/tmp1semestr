#include <cmath>

extern "C" {
    __declspec(dllexport) double rectangle_area(double width, double height) {
        return width * height;
    }

    __declspec(dllexport) double circle_area(double radius) {
        const double PI = 3.14159265358979323846;
        return PI * radius * radius;
    }
}
