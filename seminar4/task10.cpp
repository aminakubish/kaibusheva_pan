#include <cmath>
#include <iostream>
#include <vector>
#include "../seminar2/console_utf8.h"
class DroneFlight {
    std::vector<double> x{0}, y{0};
    double totalDistance = 0;
public:
    void addPoint(double newX, double newY) {
        totalDistance += std::hypot(newX - x.back(), newY - y.back());
        x.push_back(newX); y.push_back(newY);
    }
    double getTotalDistance() const { return totalDistance; }
    void printPath() const {
        std::cout << "Точки маршрута:\n";
        for (std::size_t i = 0; i < x.size(); ++i)
            std::cout << "(" << x[i] << ", " << y[i] << ")\n";
    }
};
int main() {
    setupRussianConsole();
    DroneFlight flight;
    flight.addPoint(3, 4);
    flight.addPoint(6, 8);
    flight.printPath();
    std::cout << "Пройдено: " << flight.getTotalDistance() << " м\n";
}
