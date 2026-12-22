#include <iostream>
#include "../seminar2/console_utf8.h"
class Autopilot {
    double courseAngle, altitude;
public:
    Autopilot(double course, double height) : courseAngle(course), altitude(height) {}
    void changeCourse(double delta) { courseAngle += delta; }
    void changeAltitude(double delta) { altitude += delta; }
    void printStatus() const {
        std::cout << "Курс: " << courseAngle << "°, высота: " << altitude << " м\n";
    }
};
int main() {
    setupRussianConsole();
    Autopilot autopilot(90, 1000);
    autopilot.changeCourse(10);
    autopilot.changeAltitude(500);
    autopilot.printStatus();
}
