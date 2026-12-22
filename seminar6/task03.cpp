#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "../seminar2/console_utf8.h"
struct TelemetryData { double time,altitude,speed,heading,fuel; };
class TelemetryLogger {
    std::size_t fileNumber=1, recordsInFile=0;
    static constexpr std::size_t maxRecords=3;
    std::string filename() const {
        std::ostringstream name;
        name<<"telemetry_"<<std::setw(3)<<std::setfill('0')<<fileNumber<<".bin";
        return name.str();
    }
public:
    bool logData(double time,double altitude,double speed,double heading,double fuel) {
        rotateFileIfNeeded();
        std::ofstream out(filename(),std::ios::binary|std::ios::app);
        if(!out) return false;
        const TelemetryData data{time,altitude,speed,heading,fuel};
        out.write(reinterpret_cast<const char*>(&data),sizeof(data));
        if(!out) return false;
        ++recordsInFile; return true;
    }
    void rotateFileIfNeeded() {
        if(recordsInFile>=maxRecords){++fileNumber;recordsInFile=0;}
    }
    std::vector<TelemetryData> readLogFile(const std::string& file) const {
        std::ifstream in(file,std::ios::binary);
        std::vector<TelemetryData> data; TelemetryData row{};
        while(in.read(reinterpret_cast<char*>(&row),sizeof(row))) data.push_back(row);
        return data;
    }
    void printLogSummary() const {
        for(std::size_t n=1;n<=fileNumber;++n){
            std::ostringstream name; name<<"telemetry_"<<std::setw(3)<<std::setfill('0')<<n<<".bin";
            auto rows=readLogFile(name.str());
            std::cout<<name.str()<<": "<<rows.size()<<" записей";
            if(!rows.empty()) std::cout<<", последняя высота "<<rows.back().altitude<<" м";
            std::cout<<"\n";
        }
    }
};
int main(){
    setupRussianConsole();
    TelemetryLogger log;
    std::ofstream("telemetry_001.bin",std::ios::binary|std::ios::trunc);
    std::ofstream("telemetry_002.bin",std::ios::binary|std::ios::trunc);
    for(int i=0;i<4;++i)
        if(!log.logData(i,100+i*5,25+i*2,45+i,80-i*0.5)){std::cerr<<"Ошибка записи телеметрии\n";return 1;}
    std::cout<<"Бинарная телеметрия записана:\n";log.printLogSummary();
}
