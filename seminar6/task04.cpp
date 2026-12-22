#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include "../seminar2/console_utf8.h"
struct Waypoint { int id; double x,y,z,speed; std::string desc; };
class WaypointManager {
    std::vector<Waypoint> route;
    std::size_t next=0;
    std::string filename;
public:
    explicit WaypointManager(std::string file):filename(std::move(file)){}
    void addWaypoint(int id,double x,double y,double z,double speed,const std::string& desc){
        route.push_back({id,x,y,z,speed,desc});
    }
    bool saveRoute() const {
        std::ofstream out(filename);if(!out)return false;
        for(const auto& p:route)out<<p.id<<','<<p.x<<','<<p.y<<','<<p.z<<','<<p.speed<<','<<p.desc<<'\n';
        return bool(out);
    }
    bool loadRoute(){
        std::ifstream in(filename);if(!in)return false;
        std::vector<Waypoint> loaded;std::string line;
        while(std::getline(in,line)){
            std::replace(line.begin(),line.end(),',',' ');
            std::istringstream row(line);Waypoint p{};
            if(!(row>>p.id>>p.x>>p.y>>p.z>>p.speed>>p.desc))return false;
            loaded.push_back(p);
        }
        route=std::move(loaded);next=0;return true;
    }
    double calculateTotalDistance() const {
        double sum=0;
        for(std::size_t i=1;i<route.size();++i){
            const auto& a=route[i-1];const auto& b=route[i];
            sum+=std::sqrt(std::pow(b.x-a.x,2)+std::pow(b.y-a.y,2)+std::pow(b.z-a.z,2));
        }
        return sum;
    }
    Waypoint getNextWaypoint() const { return next<route.size()?route[next]:Waypoint{}; }
    bool checkWaypointReached(double x,double y,double z){
        if(next>=route.size())return false;
        const auto& p=route[next];
        if(std::sqrt(std::pow(x-p.x,2)+std::pow(y-p.y,2)+std::pow(z-p.z,2))>1.0)return false;
        ++next;return true;
    }
    std::size_t size() const{return route.size();}
};
int main(){
    setupRussianConsole();
    WaypointManager route("waypoints.txt");
    if(!route.loadRoute()){std::cerr<<"Не удалось прочитать waypoints.txt\n";return 1;}
    std::cout<<"Маршрут загружен: "<<route.size()<<" точки. Общий путь: "
        <<route.calculateTotalDistance()<<" м\n";
    auto current=route.getNextWaypoint();
    std::cout<<"Текущая точка: "<<current.desc<<" ("<<current.x<<", "<<current.y<<", "<<current.z<<")\n";
    route.checkWaypointReached(current.x,current.y,current.z);
    std::cout<<"Следующая точка: "<<route.getNextWaypoint().desc<<"\n";
}
