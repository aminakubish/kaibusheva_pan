#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

// Вариант 5: МС-21, 300 м / 300 км/ч -> 6000 м / 500 км/ч.
// Тяга не превышает 100% номинала. Cp=0.526 — допущение,
// поскольку численного значения расхода ПД-14 в методичке нет.
constexpr double g = 9.81;
constexpr double mass0 = 70000.0;
constexpr double wingArea = 113.0;
constexpr double maxThrust0 = 2.0 * 13200.0 * g;  // Два двигателя, Н.
constexpr double cp = 0.526;                     // кг/(кгс·ч).
constexpr double startHeight = 300.0;
constexpr double finalHeight = 6000.0;
constexpr double startSpeed = 300.0 / 3.6;
constexpr double finalSpeed = 500.0 / 3.6;
constexpr double dt = 0.2;

struct Point {
    double time, distance, height, speed, alpha, fuel;
};

// Линейная интерполяция таблицы стандартной атмосферы.
double atmosphere(double height, const std::array<double, 12>& values) {
    constexpr std::array<double, 12> levels{
        0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000
    };
    if (height <= levels.front()) return values.front();
    if (height >= levels.back()) return values.back();
    const auto upper = std::upper_bound(levels.begin(), levels.end(), height);
    const auto index = static_cast<std::size_t>(upper - levels.begin());
    const double part = (height - levels[index - 1]) / (levels[index] - levels[index - 1]);
    return values[index - 1] + part * (values[index] - values[index - 1]);
}

double density(double height) {
    static constexpr std::array<double, 12> values{
        1.22500, 1.16727, 1.11166, 1.00655, 0.909254, 0.819347,
        0.736429, 0.660111, 0.590018, 0.526783, 0.467063, 0.413510
    };
    return atmosphere(height, values);
}

double pressure(double height) {
    static constexpr std::array<double, 12> values{
        101325, 95461.3, 89876.3, 79501.4, 70121.2, 61660.4,
        54048.3, 47217.6, 41105.1, 35651.6, 30800.7, 26499.9
    };
    return atmosphere(height, values);
}

// Один режим управления: целевая вертикальная скорость и скорость реакции на ошибку V.
std::vector<Point> simulate(double climbRate, double speedGain) {
    std::vector<Point> path;
    path.reserve(6001);
    double height = startHeight, speed = startSpeed, theta = 0.05;
    double distance = 0, fuel = 0, mass = mass0;
    path.push_back({0, distance, height, speed, 0, fuel});

    for (int step = 1; step <= 6000; ++step) {
        const double rho = density(height);
        const double q = 0.5 * rho * speed * speed;
        const double remaining = std::clamp((finalHeight - height) / 600.0, 0.0, 1.0);
        const double desiredVy = height < 5400 ? climbRate : 1 + (climbRate - 1) * remaining;
        const double targetTheta = std::asin(std::clamp(desiredVy / speed, -0.99, 0.99));

        // Cy = 0.3 + 5.7 alpha; угол ограничен рабочим диапазоном.
        const double levelCy = mass * g * std::cos(theta) / (q * wingArea);
        const double targetCy = height < 5940
            ? levelCy + 2.0 * (targetTheta - theta)
            : mass * g / (q * wingArea) - theta;
        const double alpha = std::clamp((std::clamp(targetCy, -1.6, 1.6) - 0.3) / 5.7,
                                        -0.1, 0.2);
        const double cy = std::clamp(0.3 + 5.7 * alpha, -1.6, 1.6);
        const double cx = 0.0275 + 0.02775 * cy * cy;
        const double lift = q * wingArea * cy;
        const double drag = q * wingArea * cx;

        // Приближение графика тяги МС-21: располагаемая тяга падает с H и M.
        const double mach = speed / std::sqrt(1.4 * pressure(height) / rho);
        const double available = maxThrust0
            * std::max(0.35, 1.0 - 0.055 * height / 1000.0)
            * std::max(0.65, 1.0 - 0.35 * mach);
        const double requested = (drag + mass * (speedGain * (finalSpeed - speed)
                                + g * std::sin(theta))) / std::cos(alpha);
        const double thrust = std::clamp(requested, 0.0, available);

        const double acceleration = (thrust * std::cos(alpha) - drag) / mass
                                  - g * std::sin(theta);
        const double angularRate = (lift + thrust * std::sin(alpha)
                                    - mass * g * std::cos(theta))
                                   / (mass * std::max(speed, 1.0));
        speed = std::max(10.0, speed + acceleration * dt);
        theta = std::clamp(theta + angularRate * dt, -0.5, 0.5);
        distance += speed * std::cos(theta) * dt;
        height += speed * std::sin(theta) * dt;
        const double spent = cp * (thrust / g) * dt / 3600.0;
        fuel += spent;
        mass -= spent;
        path.push_back({step * dt, distance, height, speed, alpha, fuel});

        if (height >= finalHeight - 5.0
            && std::abs(speed - finalSpeed) <= finalSpeed * 0.02) break;
        if (height <= 0 || height > 20000 || speed > 400) break;
    }
    return path;
}

std::vector<Point> chooseBest(bool minimizeTime) {
    // Сравниваем 32 режима управления: 8 скоростей набора и 4 настройки разгона.
    double bestScore = std::numeric_limits<double>::infinity();
    std::vector<Point> best;
    for (double climb : {8.0, 10.0, 12.0, 14.0, 16.0, 18.0, 20.0, 22.0}) {
        for (double gain : {0.06, 0.10, 0.14, 0.18}) {
            auto path = simulate(climb, gain);
            const auto& end = path.back();
            if (end.height < finalHeight - 5.0
                || std::abs(end.speed - finalSpeed) > finalSpeed * 0.02) continue;
            const double score = minimizeTime ? end.time : end.fuel;
            if (score < bestScore) {
                bestScore = score;
                best = std::move(path);
            }
        }
    }
    if (best.empty()) throw std::runtime_error("Не найдена допустимая траектория");
    return best;
}

void saveCsv(const char* filename, const std::vector<Point>& path) {
    std::ofstream out(filename);
    if (!out) throw std::runtime_error("Не удалось создать CSV");
    out << "time_s,distance_m,altitude_m,velocity_kmh,alpha_deg,fuel_kg\n"
        << std::setprecision(10);
    for (const auto& p : path) {
        out << p.time << ',' << p.distance << ',' << p.height << ','
            << p.speed * 3.6 << ',' << p.alpha * 180.0 / 3.141592653589793
            << ',' << p.fuel << '\n';
    }
    if (!out) throw std::runtime_error("Ошибка записи CSV");
}

int main() {
    try {
        std::cout << std::fixed << std::setprecision(2)
                  << "МС-21, вариант 5: 300 м / 300 км/ч -> 6000 м / 500 км/ч\n";
        for (bool minimizeTime : {false, true}) {
            const auto path = chooseBest(minimizeTime);
            const auto& end = path.back();
            const char* filename = minimizeTime ? "mc21_min_time.csv" : "mc21_min_fuel.csv";
            saveCsv(filename, path);
            std::cout << (minimizeTime ? "Лучшее время" : "Наименьший расход")
                      << ": высота " << end.height << " м, скорость "
                      << end.speed * 3.6 << " км/ч, время " << end.time
                      << " с, топливо " << end.fuel << " кг. Данные: "
                      << filename << '\n';
        }
        std::cout << "Для графиков запустите: python plot.py\n";
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
