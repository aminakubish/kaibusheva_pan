#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../seminar2/console_utf8.h"
class FlightComputer {
    double altitude, velocity, fuel, thrust, time = 0;
public:
    FlightComputer(double h, double v, double f, double t)
        : altitude(h), velocity(v), fuel(f), thrust(t) {}
    void simulateStep(double dt) {
        if (dt <= 0) throw std::invalid_argument("Шаг времени должен быть положительным");
        velocity += (thrust / 1000.0 - 9.8) * dt;
        altitude += velocity * dt;
        fuel = std::max(0.0, fuel - dt * 2);
        time += dt;
    }
    void printStatus() const {
        std::cout << "t=" << time << " с: высота=" << altitude
                  << " м, скорость=" << velocity << " м/с, топливо=" << fuel << " кг\n";
    }
};
int main() {
    setupRussianConsole();
    FlightComputer computer(0, 0, 100, 12000);
    std::cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < 5; ++i) { computer.simulateStep(0.5); computer.printStatus(); }
}
