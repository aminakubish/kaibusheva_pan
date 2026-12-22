#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../seminar2/console_utf8.h"
class Engine {
    double thrust, fuelFlow;
public:
    Engine(double t, double f) : thrust(t), fuelFlow(f) {
        if (f <= 0) throw std::invalid_argument("Расход топлива должен быть положительным");
    }
    double getSpecificImpulse() const { return thrust / (fuelFlow * 9.81); }
    void printInfo() const {
        std::cout << std::fixed << std::setprecision(2)
                  << "Тяга: " << thrust << " Н | Расход: " << fuelFlow
                  << " кг/с | Удельный импульс: " << getSpecificImpulse() << " с\n";
    }
};
int main() {
    setupRussianConsole();
    Engine engine(5000, 2.5);
    engine.printInfo();
}
