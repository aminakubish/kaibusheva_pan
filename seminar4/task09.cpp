#include <algorithm>
#include <iostream>
#include "../seminar2/console_utf8.h"
class AutonomousControl {
    double altitude, thrust, targetAltitude;
public:
    AutonomousControl(double h, double t, double target)
        : altitude(h), thrust(t), targetAltitude(target) {}
    void updateControl() { thrust = std::max(0.0, thrust + (altitude < targetAltitude ? 100.0 : -100.0)); }
    void simulateStep(double dt) { altitude += thrust / 500.0 * dt; }
    void printStatus() const { std::cout << "Высота: " << altitude << " м, тяга: " << thrust << " Н\n"; }
};
int main() {
    setupRussianConsole();
    AutonomousControl control(0, 2000, 5000);
    for (int i = 0; i < 5; ++i) {
        control.updateControl();
        control.simulateStep(1);
        control.printStatus();
    }
}
