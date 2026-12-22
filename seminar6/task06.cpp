#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "../seminar2/console_utf8.h"
class TelemetryFilter {
    std::vector<std::vector<std::string>> data;
    std::size_t removed=0;
public:
    bool loadFromCSV(const std::string& filename){
        std::ifstream in(filename);if(!in)return false;
        std::string line;std::getline(in,line);
        if(line!="time,altitude,speed,heading,fuel")return false;
        while(std::getline(in,line)){
            std::istringstream row(line);std::vector<std::string> fields;std::string value;
            while(std::getline(row,value,','))fields.push_back(value);
            if(fields.size()!=5)return false;
            data.push_back(fields);
        }
        return true;
    }
    void filterData(){
        auto valid=[](const std::vector<std::string>& row){
            try{
                const double altitude=std::stod(row[1]),speed=std::stod(row[2]);
                return altitude>=0&&altitude<=20000&&speed>=0&&speed<=500;
            }catch(...){return false;}
        };
        auto old=data.size();
        data.erase(std::remove_if(data.begin(),data.end(),
            [&](const auto& row){return !valid(row);}),data.end());
        removed=old-data.size();
    }
    bool saveToCSV(const std::string& filename) const{
        std::ofstream out(filename);if(!out)return false;
        out<<"time,altitude,speed,heading,fuel\n";
        for(const auto& row:data){
            for(std::size_t i=0;i<row.size();++i)out<<(i?",":"")<<row[i];
            out<<'\n';
        }
        return bool(out);
    }
    void printFilteredStats() const{
        std::cout<<"Оставлено записей: "<<data.size()<<", удалено некорректных: "<<removed<<"\n";
    }
};
int main(){
    setupRussianConsole();
    TelemetryFilter filter;
    if(!filter.loadFromCSV("telemetry.csv")){std::cerr<<"Не удалось прочитать telemetry.csv\n";return 1;}
    filter.filterData();
    if(!filter.saveToCSV("telemetry_filtered.csv")){std::cerr<<"Ошибка записи telemetry_filtered.csv\n";return 1;}
    filter.printFilteredStats();
    std::cout<<"Результат сохранён в telemetry_filtered.csv\n";
}
