#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include "../seminar2/console_utf8.h"
struct Target { int id; std::string name; double x,y,z,priority,distance; };
class TargetManager {
    std::vector<Target> targets;
    std::string inputFilename, outputFilename;
public:
    TargetManager(std::string input, std::string output)
        : inputFilename(std::move(input)), outputFilename(std::move(output)) {}
    void addTarget(int id,const std::string& name,double x,double y,double z,double priority,double distance) {
        targets.push_back({id,name,x,y,z,priority,distance});
    }
    bool removeTarget(int id) {
        auto oldSize=targets.size();
        targets.erase(std::remove_if(targets.begin(),targets.end(),
            [id](const Target& t){return t.id==id;}),targets.end());
        return targets.size()!=oldSize;
    }
    bool saveTargetsToFile() const {
        std::ofstream out(outputFilename);
        if (!out) return false;
        for(const auto& t:targets)
            out<<t.id<<','<<t.name<<','<<t.x<<','<<t.y<<','<<t.z<<','<<t.priority<<','<<t.distance<<'\n';
        return bool(out);
    }
    bool loadTargetsFromFile() {
        std::ifstream in(inputFilename); if(!in) return false;
        std::vector<Target> loaded; std::string line;
        while(std::getline(in,line)) {
            std::replace(line.begin(),line.end(),',',' ');
            std::istringstream row(line); Target t{};
            if(!(row>>t.id>>t.name>>t.x>>t.y>>t.z>>t.priority>>t.distance)) return false;
            loaded.push_back(t);
        }
        targets=std::move(loaded); return true;
    }
    std::vector<Target> getHighPriorityTargets(double minimum) const {
        std::vector<Target> found;
        std::copy_if(targets.begin(),targets.end(),std::back_inserter(found),
            [minimum](const Target& t){return t.priority>=minimum;});
        return found;
    }
    void sortByDistance() {
        std::sort(targets.begin(),targets.end(),
            [](const Target& a,const Target& b){return a.distance<b.distance;});
    }
    void print() const {
        for(const auto& t:targets) std::cout<<"Цель "<<t.id<<" ("<<t.name<<"): координаты ("
            <<t.x<<", "<<t.y<<", "<<t.z<<"), приоритет "<<t.priority
            <<", расстояние "<<t.distance<<" м\n";
    }
};
int main() {
    setupRussianConsole();
    TargetManager manager("targets.txt","targets_result.txt");
    if(!manager.loadTargetsFromFile()){std::cerr<<"Не удалось прочитать targets.txt\n";return 1;}
    manager.addTarget(4,"Name4",200,100,20,0.7,1800);
    manager.sortByDistance();
    std::cout<<"Цели по возрастанию расстояния:\n"; manager.print();
    std::cout<<"Целей с приоритетом от 0.7: "<<manager.getHighPriorityTargets(0.7).size()<<"\n";
    if(!manager.saveTargetsToFile()){std::cerr<<"Не удалось сохранить targets_result.txt\n";return 1;}
}
