#include <iostream>
#include "../seminar2/console_utf8.h"
class Trajectory {
    double startX, startY, angle;
public:
    Trajectory() : Trajectory(0, 0, 0) {}
    Trajectory(double x, double y, double ang) : startX(x), startY(y), angle(ang) {}
    void printTrajectory() const {
        std::cout << "Старт: (" << startX << ", " << startY << "), угол: " << angle << "°\n";
    }
};
int main() {
    setupRussianConsole();
    Trajectory first, second(100, 200, 45);
    first.printTrajectory();
    second.printTrajectory();
}
