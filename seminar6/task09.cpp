#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../seminar2/console_utf8.h"
class Aircraft {
    double mass=0,wingArea=0,cx=0,cy=0,maxThrust=0,specificConsumption=0;
public:
    bool loadFromFile(const std::string& filename) {
        std::ifstream in(filename);if(!in)return false;
        std::string line;std::vector<std::string> seen;
        while(std::getline(in,line)){
            auto pos=line.find('=');if(pos==std::string::npos)return false;
            auto key=line.substr(0,pos);
            double value;
            try{value=std::stod(line.substr(pos+1));}catch(...){return false;}
            if(key=="mass")mass=value;
            else if(key=="wing_area")wingArea=value;
            else if(key=="Cx")cx=value;
            else if(key=="Cy")cy=value;
            else if(key=="max_thrust")maxThrust=value;
            else if(key=="specific_consumption")specificConsumption=value;
            else return false;
            seen.push_back(key);
        }
        return seen.size()==6&&mass>0&&wingArea>0&&cx>=0&&cy>=0&&maxThrust>=0&&specificConsumption>=0;
    }
    void print()const{
        std::cout<<"Самолёт: масса "<<mass<<" кг, крыло "<<wingArea
            <<" м², Cx="<<cx<<", Cy="<<cy<<", тяга "<<maxThrust
            <<" Н, удельный расход "<<specificConsumption<<"\n";
    }
};
struct AtmosphereRow{double altitude,density,pressure;};
class Environment {
    std::vector<AtmosphereRow> table;
    double interpolate(double altitude,bool density)const{
        if(table.empty())throw std::runtime_error("Таблица атмосферы пуста");
        auto value=[density](const AtmosphereRow& r){return density?r.density:r.pressure;};
        if(altitude<=table.front().altitude)return value(table.front());
        if(altitude>=table.back().altitude)return value(table.back());
        auto upper=std::upper_bound(table.begin(),table.end(),altitude,
            [](double h,const AtmosphereRow& row){return h<row.altitude;});
        auto lower=upper-1;
        double part=(altitude-lower->altitude)/(upper->altitude-lower->altitude);
        return value(*lower)+part*(value(*upper)-value(*lower));
    }
public:
    bool loadAtmosphereTable(const std::string& filename){
        std::ifstream in(filename);if(!in)return false;
        std::string line;std::getline(in,line);
        if(line!="altitude,density,pressure")return false;
        std::vector<AtmosphereRow> loaded;
        while(std::getline(in,line)){
            std::replace(line.begin(),line.end(),',',' ');
            std::istringstream row(line);AtmosphereRow a{};
            if(!(row>>a.altitude>>a.density>>a.pressure)||a.density<=0||a.pressure<=0)return false;
            if(!loaded.empty()&&a.altitude<=loaded.back().altitude)return false;
            loaded.push_back(a);
        }
        if(loaded.empty())return false;
        table=std::move(loaded);return true;
    }
    double getDensity(double altitude)const{return interpolate(altitude,true);}
    double getPressure(double altitude)const{return interpolate(altitude,false);}
};
int main(){
    setupRussianConsole();
    Aircraft aircraft;Environment environment;
    if(!aircraft.loadFromFile("aircraft_params.txt")||
       !environment.loadAtmosphereTable("atmosphere.csv")){
        std::cerr<<"Ошибка загрузки aircraft_params.txt или atmosphere.csv\n";return 1;
    }
    aircraft.print();
    std::cout<<"На высоте 1500 м плотность равна "<<environment.getDensity(1500)
             <<" кг/м³, давление равно "<<environment.getPressure(1500)<<" Па\n";
}
