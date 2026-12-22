#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <vector>
#include "../seminar2/console_utf8.h"
class FuelAnalyzer{
    std::vector<double> time_data,fuel_data,rpm_data;
    std::vector<std::size_t> anomalies;
public:
    bool loadData(const std::string& file){
        std::ifstream in(file);if(!in)return false;
        std::string line;std::getline(in,line);
        if(line!="time,fuel_consumption,engine_rpm")return false;
        while(std::getline(in,line)){
            std::replace(line.begin(),line.end(),',',' ');
            std::istringstream row(line);double t,f,r;
            if(!(row>>t>>f>>r))return false;
            time_data.push_back(t);fuel_data.push_back(f);rpm_data.push_back(r);
        }
        return !fuel_data.empty();
    }
    double calculateAverageConsumption() const{
        return std::accumulate(fuel_data.begin(),fuel_data.end(),0.0)/fuel_data.size();
    }
    void detectAnomalies(){
        anomalies.clear();
        auto ordered=fuel_data;
        std::sort(ordered.begin(),ordered.end());
        const double baseline=ordered[ordered.size()/2];
        for(std::size_t i=0;i<fuel_data.size();++i)
            if(fuel_data[i]>baseline*1.5)anomalies.push_back(i);
    }
    bool generateReport(const std::string& file) const{
        std::ofstream out(file);if(!out)return false;
        out<<"Средний расход топлива: "<<calculateAverageConsumption()<<" кг/ч\n";
        out<<"Аномалий: "<<anomalies.size()<<"\n";
        for(auto i:anomalies)
            out<<"Время "<<time_data[i]<<" с: расход "<<fuel_data[i]
               << ", обороты "<<rpm_data[i]<<"\n";
        return bool(out);
    }
    std::size_t anomalyCount()const{return anomalies.size();}
};
int main(){
    setupRussianConsole();
    FuelAnalyzer analyzer;
    if(!analyzer.loadData("fuel_data.csv")){std::cerr<<"Не удалось прочитать fuel_data.csv\n";return 1;}
    analyzer.detectAnomalies();
    if(!analyzer.generateReport("fuel_report.txt")){std::cerr<<"Ошибка записи отчёта\n";return 1;}
    std::cout<<"Средний расход: "<<analyzer.calculateAverageConsumption()
             <<". Аномалий: "<<analyzer.anomalyCount()<<". Отчёт: fuel_report.txt\n";
}
