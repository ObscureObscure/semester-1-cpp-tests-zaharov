#include <iostream>
#include <windows.h>
#include <fstream>
#include <cmath>
#include <vector>

struct Point {
    double x = 0;
    double y = 0;
};
double dist(Point p1, Point p2) {
    double x1 = p1.x;
    double y1 = p1.y;
    double x2 = p2.x;
    double y2 = p2.y;
    double distance = std::sqrt(std::pow(x1 - x2, 2) + std::pow(y1 - y2, 2));
    return distance;

}
int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream file("task3-data.txt");
    if (!(file.is_open())) {
        std::cout << "Не удалось открыть файл";
        return 1;
    }

    std::vector<Point> points;
    double x0;
    double y0;
    while (file >> x0 >> y0) {
        points.push_back({x0, y0});
    }
    Point current_p;
    Point iter_p;
    Point central_p;
    double summary;
    double minimal_summary = 100000000;
    for (int i = 0; i < points.size(); i++) {
        current_p = points[i];
        summary = 0;
        for (int j = 0; j < points.size(); j++) {
            iter_p = points[j];
            summary += dist(current_p, iter_p);
        }
        if (summary <= minimal_summary) {
            minimal_summary = summary;
            central_p = current_p;
        }
    }
    std::cout << "'Центральная' точка: " << central_p.x << " " << central_p.y << "\n";
    std::cout << "Сумма расстояний от этой точки до других точек: " << minimal_summary;

    // Point input_point;
    // for (int i = 0; i < points.size(); i++) {
    //     input_point = points[i];
    //     std::cout << input_point.x << " " << input_point.y << "\n";
    // }



    file.close();
}