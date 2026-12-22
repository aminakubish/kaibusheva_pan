#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <sstream>

#ifdef _WIN32
#define popen _popen
#define pclose _pclose
#endif

constexpr double PI = 3.14159265358979323846;

const double AIRCRAFT_MASS = 70000.0;
const double WING_AREA = 113.0;
const double NOMINAL_THRUST = 2 * 13200.0 * 9.81;
const double MAX_THRUST_PERCENT = 1.0;
const double INITIAL_ALTITUDE = 300.0;
const double FINAL_ALTITUDE = 6000.0;
const double INITIAL_VELOCITY = 300.0 / 3.6;
const double FINAL_VELOCITY = 500.0 / 3.6;
const double GRAVITY = 9.81;
const double R_AIR = 287.05;

class CSVWriter {
private:
    std::ofstream file;
public:
    CSVWriter(const std::string& filename) {
        file.open(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
    }
    ~CSVWriter() {
        if (file.is_open()) file.close();
    }
    void writeRow(const std::vector<double>& row) {
        for (size_t i = 0; i < row.size(); ++i) {
            file << std::setprecision(6) << row[i];
            if (i < row.size() - 1) file << ",";
        }
        file << "\n";
    }
    void writeHeader(const std::vector<std::string>& headers) {
        for (size_t i = 0; i < headers.size(); ++i) {
            file << headers[i];
            if (i < headers.size() - 1) file << ",";
        }
        file << "\n";
    }
};

class TableInterpolator {
private:
    std::vector<double> altitudes, temperatures, pressures, densities, sound_speeds;
public:
    TableInterpolator() { initializeTableData(); }
private:
    void initializeTableData() {
        altitudes    = {0, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000};
        temperatures = {288.15, 284.9, 281.651, 275.154, 268.659, 262.166, 255.676,
                        249.187, 242.7, 236.215, 229.733, 223.252};
        pressures    = {1.01325e5, 9.54613e4, 8.98763e4, 7.95014e4, 7.01212e4, 6.16604e4,
                        5.40483e4, 4.72176e4, 4.11051e4, 3.56516e4, 3.08007e4, 2.64999e4};
        densities    = {1.22500, 1.16727, 1.11166, 1.00655, 0.909254, 0.819347, 0.736429,
                        0.660111, 0.590018, 0.526783, 0.467063, 0.413510};
        sound_speeds = {340.294, 338.37, 336.435, 332.532, 328.584, 324.589, 320.545,
                        316.452, 312.306, 308.105, 303.848, 299.532};
    }
public:
    double interpolate(double h, const std::vector<double>& x, const std::vector<double>& y) const {
        if (h <= x[0]) return y[0];
        if (h >= x.back()) return y.back();
        for (size_t i = 0; i < x.size() - 1; ++i) {
            if (h >= x[i] && h <= x[i+1]) {
                double t = (h - x[i]) / (x[i+1] - x[i]);
                return y[i] + t * (y[i+1] - y[i]);
            }
        }
        return y.back();
    }
    double getTemperature(double h) const { return interpolate(h, altitudes, temperatures); }
    double getPressure(double h)    const { return interpolate(h, altitudes, pressures); }
    double getDensity(double h)     const { return interpolate(h, altitudes, densities); }
    double getSoundSpeed(double h)  const { return interpolate(h, altitudes, sound_speeds); }
    double getMach(double V, double h) const { return V / getSoundSpeed(h); }
    bool loadAtmosphereTable(const std::string& filename) {
        std::ifstream in(filename);
        if (!in) return false;
        std::string line;
        if (!std::getline(in, line) || line != "altitude,density,pressure") return false;
        std::vector<double> h, rho, p;
        while (std::getline(in, line)) {
            std::replace(line.begin(), line.end(), ',', ' ');
            std::istringstream row(line);
            double height, density, pressure;
            if (!(row >> height >> density >> pressure) || density <= 0 || pressure <= 0
                || (!h.empty() && height <= h.back())) return false;
            h.push_back(height); rho.push_back(density); p.push_back(pressure);
        }
        if (h.size() < 2) return false;
        altitudes = std::move(h);
        densities = std::move(rho);
        pressures = std::move(p);
        temperatures.clear(); sound_speeds.clear();
        for (std::size_t i = 0; i < altitudes.size(); ++i) {
            temperatures.push_back(pressures[i] / (R_AIR * densities[i]));
            sound_speeds.push_back(std::sqrt(1.4 * pressures[i] / densities[i]));
        }
        return true;
    }
};

class TrajectoryPoint {
public:
    double time, x, y, V, Vx, Vy, theta, alpha, fuel, mass, acceleration, mach;

    TrajectoryPoint(double t = 0, double xx = 0, double yy = 0, double vv = 0,
                   double vxx = 0, double vyy = 0, double th = 0, double al = 0,
                   double f = 0, double m = AIRCRAFT_MASS, double acc = 0, double mch = 0)
        : time(t), x(xx), y(yy), V(vv), Vx(vxx), Vy(vyy), theta(th), alpha(al),
          fuel(f), mass(m), acceleration(acc), mach(mch) {}

    void print() const {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "t=" << time << "с, H=" << y << "м, V=" << V*3.6 << "км/ч, ";
        std::cout << "Vy=" << Vy << "м/с, θ=" << theta*180/PI << "°";
        std::cout << ", масса=" << mass << "кг" << std::endl;
    }
};

class Trajectory {
private:
    std::vector<TrajectoryPoint> points;
public:
    Trajectory() {}
    void addPoint(const TrajectoryPoint& point) { points.push_back(point); }
    const std::vector<TrajectoryPoint>& getPoints() const { return points; }
    double getTotalTime() const { return points.empty() ? 0 : points.back().time; }
    double getTotalFuel() const { return points.empty() ? 0 : points.back().fuel; }
    bool saveReport(const std::string& filename) const {
        if (points.empty()) return false;
        std::ofstream out(filename);
        if (!out) return false;
        const double duration = points.back().time - points.front().time;
        const double distance = points.back().x - points.front().x;
        out << "Вариант 5: МС-21, 300 м / 300 км/ч -> 6000 м / 500 км/ч\n"
            << "Конечная высота: " << points.back().y << " м\n"
            << "Конечная скорость: " << points.back().V * 3.6 << " км/ч\n"
            << "Общее время полёта: " << duration << " с\n"
            << "Расход топлива: " << getTotalFuel() << " кг\n"
            << "Средняя путевая скорость: " << (duration > 0 ? distance / duration : 0)
            << " м/с\n";
        return bool(out);
    }

    void saveToCSV(const std::string& filename) {
        CSVWriter csv(filename);
        csv.writeHeader({"time_s", "distance_m", "altitude_m", "velocity_ms", "velocity_kmh",
                        "vertical_velocity_ms", "theta_deg", "alpha_deg",
                        "fuel_kg", "mass_kg", "acceleration_ms2", "mach_number"});
        for (const auto& point : points) {
            std::vector<double> row_data = {
                point.time, point.x, point.y, point.V, point.V * 3.6,
                point.Vy, point.theta * 180/PI, point.alpha * 180/PI,
                point.fuel, point.mass, point.acceleration, point.mach
            };
            csv.writeRow(row_data);
        }
        std::cout << "Траектория сохранена в файл: " << filename << std::endl;
    }


};

class Aircraft {
public:
    double wing_area;
    double initial_mass;
    double thrust;
    double maxThrust;
    double specificConsumption;
    double Cx0, K, Cy_max;
    TableInterpolator env;

    Aircraft(double m = AIRCRAFT_MASS, double wing = WING_AREA)
        : wing_area(wing), initial_mass(m) {
        thrust    = NOMINAL_THRUST * MAX_THRUST_PERCENT;
        maxThrust = thrust;
        specificConsumption = 0.526;
        Cx0 = 0.0275;
        K   = 0.02775;
        Cy_max = 1.6;
    }
    bool loadFromFile(const std::string& filename) {
        std::ifstream in(filename);
        if (!in) return false;
        std::string line;
        int fields = 0;
        while (std::getline(in, line)) {
            auto pos = line.find('=');
            if (pos == std::string::npos) return false;
            const auto key = line.substr(0, pos);
            double value;
            try { value = std::stod(line.substr(pos + 1)); }
            catch (...) { return false; }
            if (key == "mass") initial_mass = value;
            else if (key == "wing_area") wing_area = value;
            else if (key == "Cx") Cx0 = value;
            else if (key == "Cy") Cy_max = value;
            else if (key == "max_thrust") thrust = maxThrust = value;
            else if (key == "specific_consumption") specificConsumption = value;
            else return false;
            ++fields;
        }
        return fields == 6 && initial_mass > 0 && wing_area > 0 &&
               thrust > 0 && specificConsumption >= 0 && Cx0 >= 0 && Cy_max > 0;
    }

    double getLiftCoefficient(double alpha) const {
        double Cl = 0.3 + 5.7 * alpha;
        return std::max(-Cy_max, std::min(Cy_max, Cl));
    }

    double getDragCoefficient(double Cl) const {
        return Cx0 + K * Cl * Cl;
    }

    double computeLiftForce(double V, double H, double alpha) const {
        double rho = env.getDensity(H);
        double q   = 0.5 * rho * V * V;
        return getLiftCoefficient(alpha) * wing_area * q;
    }

    double computeDragForce(double V, double H, double alpha) const {
        double rho = env.getDensity(H);
        double q   = 0.5 * rho * V * V;
        double Cl  = getLiftCoefficient(alpha);
        double Cd  = getDragCoefficient(Cl);
        return Cd * wing_area * q;
    }

    TrajectoryPoint updateState(const TrajectoryPoint& current, double dt, double alpha_control) {
        TrajectoryPoint next = current;

        alpha_control = std::max(-0.1, std::min(0.2, alpha_control));

        double lift = computeLiftForce(current.V, current.y, alpha_control);
        double drag = computeDragForce(current.V, current.y, alpha_control);
        double m    = current.mass;

        double Vdot     = (thrust * std::cos(alpha_control) - drag) / m
                          - GRAVITY * std::sin(current.theta);
        double thetadot = (lift + thrust * std::sin(alpha_control)
                           - m * GRAVITY * std::cos(current.theta))
                          / (m * std::max(current.V, 1.0));

        next.V     = std::max(10.0, current.V + Vdot * dt);
        next.theta = std::max(-0.5, std::min(0.5, current.theta + thetadot * dt));

        next.Vx = next.V * std::cos(next.theta);
        next.Vy = next.V * std::sin(next.theta);
        next.x  = current.x + next.Vx * dt;
        next.y  = current.y + next.Vy * dt;

        if (next.y < 0) { next.y = 0.0; next.Vy = std::max(0.0, next.Vy); }

        next.alpha        = alpha_control;
        next.mach         = env.getMach(next.V, next.y);
        next.acceleration = Vdot;

        // Cp дан в кг/(кгс·ч), тяга хранится в ньютонах.
        double dfuel = specificConsumption * (thrust / GRAVITY) * dt / 3600.0;
        if (current.mass - dfuel > 0.5 * initial_mass) {
            next.fuel = current.fuel + dfuel;
            next.mass = current.mass - dfuel;
        } else {
            next.fuel = current.fuel;
            next.mass = 0.5 * initial_mass;
        }

        next.time = current.time + dt;
        return next;
    }

    double getInitialMass() const { return initial_mass; }
};

class TrajectoryOptimizer {
public:
    Trajectory simulate(Aircraft ac, double climbRate, double speedGain,
                        double time_max = 1200.0) {
        Trajectory trajectory;
        double dt = 0.2;

        TrajectoryPoint start;
        start.time  = 0;
        start.x     = 0;
        start.y     = INITIAL_ALTITUDE;
        start.V     = INITIAL_VELOCITY;
        start.theta = 0.05;
        start.Vx    = start.V * std::cos(start.theta);
        start.Vy    = start.V * std::sin(start.theta);
        start.alpha = 0.03;
        start.fuel  = 0;
        start.mass  = ac.getInitialMass();
        start.acceleration = 0;
        start.mach  = ac.env.getMach(start.V, start.y);

        TrajectoryPoint current = start;
        trajectory.addPoint(current);

        int step = 0;
        bool target_reached = false;

        while (current.time < time_max && !target_reached) {
            step++;

            double rho = ac.env.getDensity(current.y);
            double q   = 0.5 * rho * current.V * current.V;
            double alpha_control = 0.0;

            bool at_altitude = current.y >= FINAL_ALTITUDE * 0.99;

            if (!at_altitude) {
                double Vy_target;
                if (current.y < FINAL_ALTITUDE * 0.9) {
                    Vy_target = climbRate;
                } else {
                    double rem = (FINAL_ALTITUDE - current.y) / (FINAL_ALTITUDE * 0.1);
                    Vy_target = 1.0 + (climbRate - 1.0) * std::max(0.0, rem);
                }
                double sin_theta = Vy_target / std::max(current.V, 1.0);
                sin_theta        = std::max(-0.99, std::min(0.99, sin_theta));
                double theta_tgt = std::asin(sin_theta);

                double Cl_level  = current.mass * GRAVITY * std::cos(current.theta)
                                   / (q * ac.wing_area);
                double Cl_target = Cl_level + 2.0 * (theta_tgt - current.theta);

                Cl_target = std::max(-ac.Cy_max, std::min(ac.Cy_max, Cl_target));
                alpha_control = (Cl_target - 0.3) / 5.7;
                alpha_control = std::max(-0.1, std::min(0.2, alpha_control));
            } else {
                double Cl_level  = current.mass * GRAVITY / (q * ac.wing_area);
                double Cl_target = Cl_level - 1.0 * current.theta;
                Cl_target = std::max(0.0, std::min(ac.Cy_max, Cl_target));
                alpha_control = (Cl_target - 0.3) / 5.7;
                alpha_control = std::max(-0.1, std::min(0.2, alpha_control));
            }

            // Подбираем тягу по ошибке скорости с учётом сопротивления и набора высоты.
            const double drag = ac.computeDragForce(current.V, current.y, alpha_control);
            const double desiredAcceleration = speedGain * (FINAL_VELOCITY - current.V);
            const double requiredThrust = (drag + current.mass *
                (desiredAcceleration + GRAVITY * std::sin(current.theta)))
                / std::cos(alpha_control);
            // Аппроксимация графика располагаемой тяги МС-21:
            // с высотой и числом Маха максимальная тяга уменьшается.
            const double availableThrust = ac.maxThrust *
                std::max(0.35, 1.0 - 0.055 * current.y / 1000.0) *
                std::max(0.65, 1.0 - 0.35 * current.mach);
            ac.thrust = std::clamp(requiredThrust, 0.0, availableThrust);
            current = ac.updateState(current, dt, alpha_control);
            trajectory.addPoint(current);

            if (current.y >= FINAL_ALTITUDE - 5.0
                && std::abs(current.V - FINAL_VELOCITY) <= FINAL_VELOCITY * 0.02) {
                target_reached = true;
            }

            if (current.y > 20000 || current.V > 400 || current.y == 0) {
                break;
            }
        }
        return trajectory;
    }
    Trajectory optimize(const Aircraft& base, double& bestClimb, double& bestGain,
                        bool minimizeTime) {
        double bestScore = 1e100;
        Trajectory best;
        for (double climb : {8.0, 10.0, 12.0, 14.0, 16.0, 18.0, 20.0, 22.0}) {
            for (double gain : {0.06, 0.10, 0.14, 0.18}) {
                Trajectory trial = simulate(base, climb, gain);
                const auto& end = trial.getPoints().back();
                if (end.y < FINAL_ALTITUDE - 5.0 ||
                    std::abs(end.V - FINAL_VELOCITY) > FINAL_VELOCITY * 0.02)
                    continue;
                const double score = minimizeTime ? end.time : end.fuel;
                if (score < bestScore) {
                    bestScore = score;
                    bestClimb = climb;
                    bestGain = gain;
                    best = std::move(trial);
                }
            }
        }
        if (best.getPoints().empty())
            throw std::runtime_error("Не найдена допустимая траектория в сетке управлений");
        return best;
    }
};

int main() {
    try {
        Aircraft mc21;
        if (!mc21.loadFromFile("aircraft_params.txt") ||
            !mc21.env.loadAtmosphereTable("atmosphere.csv")) {
            std::cerr << "Не удалось загрузить параметры самолёта или таблицу атмосферы\n";
            return 1;
        }
        TrajectoryOptimizer solver;
        double bestClimb = 0, bestGain = 0;
        std::cout << "Вариант 5: МС-21. Старт: 300 м, 300 км/ч. Цель: 6000 м, 500 км/ч.\n";
        for (bool minimizeTime : {false, true}) {
            Trajectory trajectory = solver.optimize(mc21, bestClimb, bestGain, minimizeTime);
            const auto& end = trajectory.getPoints().back();
            const std::string prefix = minimizeTime ? "mc21_min_time" : "mc21_min_fuel";
            std::cout << (minimizeTime ? "Минимум времени" : "Минимум топлива")
                      << ": высота " << end.y << " м, скорость " << end.V * 3.6
                      << " км/ч, время " << end.time << " с, топливо "
                      << end.fuel << " кг; настройка " << bestClimb
                      << " м/с и " << bestGain << ".\n";
            trajectory.saveToCSV(prefix + ".csv");
            if (!trajectory.saveReport(prefix + "_report.txt"))
                throw std::runtime_error("Не удалось сохранить отчёт");
        }
    } catch (const std::exception& e) {
        std::cerr << "ОШИБКА: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
