#include <iostream>
#include "../seminar2/console_utf8.h"
class NavigationSystem {
    double x, y, velocityX, velocityY;
    bool gpsAvailable;
public:
    NavigationSystem(double x0, double y0, double vx, double vy, bool gps)
        : x(x0), y(y0), velocityX(vx), velocityY(vy), gpsAvailable(gps) {}
    void integratePosition(double dt) { x += velocityX * dt; y += velocityY * dt; }
    void correctGPS(double realX, double realY) {
        if (gpsAvailable) { x = (x + realX) / 2; y = (y + realY) / 2; }
    }
    void printPosition() const { std::cout << "Скорректированные координаты: (" << x << ", " << y << ")\n"; }
};
int main() {
    setupRussianConsole();
    NavigationSystem nav(0, 0, 100, 50, true);
    nav.integratePosition(1);
    nav.correctGPS(110, 60);
    nav.printPosition();
}
