#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../seminar2/console_utf8.h"
class Engine {
    double thrust, fuelFlow, fuel;
public:
    Engine(double t, double flow, double amount) : thrust(t), fuelFlow(flow), fuel(amount) {}
    double getThrust() const { return hasFuel() ? thrust : 0; }
    bool hasFuel() const { return fuel > 0; }
    void burn(double dt) { fuel = std::max(0.0, fuel - fuelFlow * dt); }
    double getFuel() const { return fuel; }
    double getFuelFlow() const { return fuelFlow; }
};
class Navigation {
    double altitude, velocity, acceleration = 0, mass;
public:
    Navigation(double h, double v, double m) : altitude(h), velocity(v), mass(m) {
        if (m <= 0) throw std::invalid_argument("Масса должна быть положительной");
    }
    void update(double thrust, double dt) {
        acceleration = thrust / mass - 9.81;
        velocity += acceleration * dt;
        altitude = std::max(0.0, altitude + velocity * dt);
    }
    void printStatus(double time) const {
        std::cout << "t=" << time << " с | h=" << altitude << " м | v="
                  << velocity << " м/с | a=" << acceleration << " м/с²\n";
    }
    double getAltitude() const { return altitude; }
};
class AutonomousFlightSystem {
    Engine engine;
    Navigation nav;
    double time = 0;
public:
    AutonomousFlightSystem(Engine e, Navigation n) : engine(e), nav(n) {}
    void simulate(double dt, double totalTime) {
        if (dt <= 0 || totalTime < 0) throw std::invalid_argument("Неверное время");
        while (time < totalTime && engine.hasFuel()) {
            double step = std::min(dt, totalTime - time);
            double available = engine.getFuelFlow() > 0
                ? engine.getFuel() / engine.getFuelFlow() : step;
            double powered = std::min(step, available);
            nav.update(engine.getThrust(), powered);
            engine.burn(powered);
            time += powered;
            nav.printStatus(time);
            if (powered < step) break;
        }
    }
    void printSummary() const {
        std::cout << "--- Полёт завершён ---\nВысота: " << nav.getAltitude()
                  << " м\nОставшееся топливо: " << engine.getFuel() << " кг\n";
    }
};
int main() {
    setupRussianConsole();
    std::cout << std::fixed << std::setprecision(2);
    AutonomousFlightSystem flight(Engine(20000, 2, 10), Navigation(0, 0, 1000));
    flight.simulate(1, 10);
    flight.printSummary();
}
