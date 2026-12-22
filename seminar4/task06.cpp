#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>
#include "../seminar2/console_utf8.h"
class RocketStage {
    double thrust, burnTime, mass;
public:
    RocketStage(double t, double time, double m) : thrust(t), burnTime(time), mass(m) {
        if (m <= 0 || time < 0) throw std::invalid_argument("Неверные параметры ступени");
    }
    double getDeltaV() const { return thrust * burnTime / mass; }
    void printInfo() const {
        std::cout << "Тяга: " << thrust << " Н, время работы: " << burnTime
                  << " с, масса: " << mass << " кг, прирост скорости: " << getDeltaV() << " м/с\n";
    }
};
int main() {
    setupRussianConsole();
    const std::vector<RocketStage> stages{{5000,10,1000},{7000,8,900},{9000,6,800}};
    double total = 0;
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& stage : stages) { stage.printInfo(); total += stage.getDeltaV(); }
    std::cout << "Итоговая скорость при начальной скорости 0: " << total << " м/с\n";
}
