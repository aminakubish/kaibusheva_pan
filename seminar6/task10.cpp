#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "../seminar2/console_utf8.h"
struct Point{double time,velocity,altitude,distance,fuel;};
class Trajectory{
    std::vector<Point> points;
public:
    void addPoint(Point p){points.push_back(p);}
    bool saveToCSV(const std::string& filename)const{
        std::ofstream out(filename);if(!out)return false;
        out<<"time,velocity,altitude,distance,fuel\n"<<std::fixed<<std::setprecision(2);
        for(const auto& p:points)
            out<<p.time<<','<<p.velocity<<','<<p.altitude<<','<<p.distance<<','<<p.fuel<<'\n';
        return bool(out);
    }
    bool saveReport(const std::string& filename)const{
        std::ofstream out(filename);if(!out)return false;
        if(points.empty())return false;
        double time=points.back().time-points.front().time;
        double fuel=points.back().fuel-points.front().fuel;
        double avg=time>0?(points.back().distance-points.front().distance)/time:0;
        out<<"Общее время полёта: "<<time<<" с\nИзрасходовано топлива: "
           <<fuel<<" кг\nСредняя скорость: "<<avg<<" м/с\n";
        return bool(out);
    }
    bool generatePlotScript(const std::string& filename)const{
        std::ofstream out(filename);if(!out)return false;
        out<<"set datafile separator ','\nset key autotitle columnhead\n"
           <<"set xlabel 'Время, с'\nset ylabel 'Высота, м'\n"
           <<"plot 'trajectory_result.csv' using 1:3 with lines\n";
        return bool(out);
    }
};
class DynamicProgrammingSolver{
public:
    bool saveOptimizationInfo(const std::string& filename)const{
        std::ofstream out(filename);if(!out)return false;
        out<<"Демонстрационная траектория: 3 точки, шаг времени 1 с.\n";
        return bool(out);
    }
};
int main(){
    setupRussianConsole();
    Trajectory trajectory;
    trajectory.addPoint({0,250,1000,0,0});
    trajectory.addPoint({1,255.3,1050.2,252.5,2.47});
    trajectory.addPoint({2,260.7,1101.8,508.3,4.92});
    DynamicProgrammingSolver solver;
    if(!trajectory.saveToCSV("trajectory_result.csv")||
       !trajectory.saveReport("report.txt")||
       !trajectory.generatePlotScript("plot.gp")||
       !solver.saveOptimizationInfo("optimization.txt")){
        std::cerr<<"Не удалось сохранить результаты траектории\n";return 1;
    }
    std::cout<<"Созданы trajectory_result.csv, report.txt, plot.gp и optimization.txt\n";
}
