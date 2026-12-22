#include <iostream>
#include "../seminar2/console_utf8.h"
class Sensor {
    double signalStrength;
    bool isActive;
public:
    explicit Sensor(double strength) : signalStrength(0), isActive(true) { setSignalStrength(strength); }
    void activate() { isActive = true; }
    void deactivate() { isActive = false; }
    void setSignalStrength(double s) { signalStrength = s < 0 ? 0 : s; }
    double getSignalStrength() const { return signalStrength; }
    void printStatus() const {
        std::cout << "Датчик " << (isActive ? "активен" : "выключен")
                  << " | Сила сигнала: " << signalStrength << " дБ\n";
    }
};
int main() {
    setupRussianConsole();
    Sensor sensor(45.5);
    sensor.printStatus();
    sensor.setSignalStrength(-10);
    sensor.printStatus();
    sensor.deactivate();
    sensor.printStatus();
    sensor.activate();
    sensor.printStatus();
}
