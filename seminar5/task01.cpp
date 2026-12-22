#include <iostream>
#include <string>
#include <utility>
#include "../seminar2/console_utf8.h"
class Rocket {
    std::string name;
    double mass, fuel;
public:
    Rocket() : name("Без имени"), mass(1000), fuel(100) {
        std::cout << "Создана ракета по умолчанию: " << name
                  << ", масса " << mass << " кг, топливо " << fuel << " кг\n";
    }
    Rocket(std::string n, double m, double f) : name(std::move(n)), mass(m), fuel(f) {
        std::cout << "Начато моделирование ракеты " << name
                  << ", масса " << mass << " кг, топливо " << fuel << " кг\n";
    }
    Rocket(const Rocket& other)
        : name(other.name + "_копия"), mass(other.mass), fuel(other.fuel) {
        std::cout << "Создана копия ракеты " << other.name << ": " << name << "\n";
    }
    ~Rocket() { std::cout << "Ракета " << name << " завершила полёт, объект удалён\n"; }
    void launch() const { std::cout << "Ракета " << name << " стартует!\n"; }
};
int main() {
    setupRussianConsole();
    std::cout << "=== Жизненный цикл объектов ===\n";
    Rocket defaultRocket;
    Rocket namedRocket("Сокол", 549000, 385000);
    {
        std::cout << "Входим во вложенную область\n";
        Rocket copy = namedRocket;
        copy.launch();
        std::cout << "Выходим из вложенной области\n";
    }
    std::cout << "Завершение программы\n";
}
