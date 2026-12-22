#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include "../seminar2/console_utf8.h"
class WaypointSorter{
    struct Waypoint{int id;double x,y,z;std::string name;double distance=0;};
    std::vector<Waypoint> waypoints;
public:
    bool loadWaypoints(const std::string& file){
        std::ifstream in(file);if(!in)return false;
        std::string line;
        while(std::getline(in,line)){
            std::replace(line.begin(),line.end(),',',' ');
            std::istringstream row(line);Waypoint w{};
            if(!(row>>w.id>>w.x>>w.y>>w.z>>w.name))return false;
            waypoints.push_back(w);
        }
        return true;
    }
    void calculateDistances(double x,double y,double z){
        for(auto& p:waypoints)
            p.distance=std::sqrt(std::pow(p.x-x,2)+std::pow(p.y-y,2)+std::pow(p.z-z,2));
    }
    void sortByDistance(){
        std::sort(waypoints.begin(),waypoints.end(),
            [](const Waypoint& a,const Waypoint& b){return a.distance<b.distance;});
    }
    bool saveSortedWaypoints(const std::string& file) const{
        std::ofstream out(file);if(!out)return false;
        out<<"id,x,y,z,name,distance\n";
        for(const auto& p:waypoints)
            out<<p.id<<','<<p.x<<','<<p.y<<','<<p.z<<','<<p.name<<','<<p.distance<<'\n';
        return bool(out);
    }
    void print() const{
        for(const auto& p:waypoints)
            std::cout<<p.name<<": "<<p.distance<<" м от текущей позиции\n";
    }
};
int main(){
    setupRussianConsole();
    WaypointSorter sorter;
    if(!sorter.loadWaypoints("waypoints_sort.txt")){std::cerr<<"Не удалось прочитать waypoints_sort.txt\n";return 1;}
    sorter.calculateDistances(800,600,1800);
    sorter.sortByDistance();
    if(!sorter.saveSortedWaypoints("waypoints_sorted.csv")){std::cerr<<"Ошибка записи файла\n";return 1;}
    sorter.print();
    std::cout<<"Результат сохранён в waypoints_sorted.csv\n";
}
