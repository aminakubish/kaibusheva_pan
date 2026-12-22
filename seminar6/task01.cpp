#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
#include "../seminar2/console_utf8.h"
struct Point { double time, x, y, z, speed; };
class TrajectoryLogger {
    std::string filename;
    std::vector<Point> points;
public:
    explicit TrajectoryLogger(const std::string& file) : filename(file) {}
    void addPoint(double x, double y, double z, double speed, double time) {
        points.push_back({time, x, y, z, speed});
    }
    bool saveToCSV() const {
        std::ofstream out(filename);
        if (!out) return false;
        out << "time,x,y,z,speed\n" << std::fixed << std::setprecision(1);
        for (const auto& p : points)
            out << p.time << ',' << p.x << ',' << p.y << ',' << p.z << ',' << p.speed << '\n';
        return bool(out);
    }
    bool loadFromCSV() {
        std::ifstream in(filename);
        if (!in) return false;
        std::string line;
        std::getline(in, line);
        if (line != "time,x,y,z,speed") return false;
        std::vector<Point> loaded;
        while (std::getline(in, line)) {
            std::replace(line.begin(), line.end(), ',', ' ');
            std::istringstream row(line);
            Point p{};
            if (!(row >> p.time >> p.x >> p.y >> p.z >> p.speed)) return false;
            loaded.push_back(p);
        }
        points = std::move(loaded);
        return true;
    }
    double calculateTotalDistance() const {
        double result = 0;
        for (std::size_t i = 1; i < points.size(); ++i) {
            const auto& a = points[i-1]; const auto& b = points[i];
            result += std::sqrt(std::pow(b.x-a.x,2) + std::pow(b.y-a.y,2) + std::pow(b.z-a.z,2));
        }
        return result;
    }
    double findMaxSpeed() const {
        double result = 0;
        for (const auto& p : points) result = std::max(result, p.speed);
        return result;
    }
    void printStatistics() const {
        std::cout << "Точек: " << points.size() << ", путь: " << calculateTotalDistance()
                  << " м, максимальная скорость: " << findMaxSpeed() << " м/с\n";
    }
};
int main() {
    setupRussianConsole();
    TrajectoryLogger log("trajectory.csv");
    log.addPoint(10.5,20.3,100,25,0);
    log.addPoint(15.2,25.1,105,27.5,1.5);
    log.addPoint(20.8,30.7,110,30,3);
    if (!log.saveToCSV() || !log.loadFromCSV()) { std::cerr << "Ошибка записи или чтения trajectory.csv\n"; return 1; }
    std::cout << "Траектория сохранена и прочитана из trajectory.csv. ";
    log.printStatistics();
}
