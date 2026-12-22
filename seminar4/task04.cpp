#include <iostream>
#include "../seminar2/console_utf8.h"
class Gyroscope {
    double angularVelocity;
    bool calibrationRequired;
public:
    Gyroscope(double velocity, bool required)
        : angularVelocity(velocity), calibrationRequired(required) {}
    void calibrate() { calibrationRequired = false; }
    void printStatus() const {
        std::cout << "Скорость: " << angularVelocity << " °/с | Калибровка "
                  << (calibrationRequired ? "требуется" : "не требуется") << "\n";
    }
};
int main() {
    setupRussianConsole();
    Gyroscope gyro(120.5, true);
    gyro.printStatus();
    gyro.calibrate();
    gyro.printStatus();
}
