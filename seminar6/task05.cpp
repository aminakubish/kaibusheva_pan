#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "../seminar2/console_utf8.h"
class DataValidator {
    std::map<std::string,std::pair<double,double>> rules;
    std::vector<std::string> results;
    int passed=0, checks=0;
    bool check(const std::string& field,double value){
        auto it=rules.find(field);
        bool ok=it!=rules.end()&&value>=it->second.first&&value<=it->second.second;
        results.push_back(field+": "+(ok?"норма":"ОШИБКА, значение "+std::to_string(value)+" вне диапазона"));
        return ok;
    }
public:
    void addValidationRule(const std::string& field,double min,double max){rules[field]={min,max};}
    bool validateCoordinates(double x,double y,double z){
        bool a=check("X",x),b=check("Y",y),c=check("Высота",z);
        ++checks;if(a&&b&&c)++passed;
        return a&&b&&c;
    }
    bool validateSpeed(double speed){bool ok=check("Скорость",speed);++checks;if(ok)++passed;return ok;}
    bool validateAcceleration(double acceleration){bool ok=check("Ускорение",acceleration);++checks;if(ok)++passed;return ok;}
    double getValidationScore() const{return checks==0?100.0:100.0*passed/checks;}
    bool generateValidationReport() const{
        std::ofstream out("validation_report.txt");if(!out)return false;
        out<<"Отчёт валидации:\n";
        for(const auto& line:results)out<<line<<'\n';
        out<<"Общий результат: "<<getValidationScore()<<"% данных валидны\n";
        return bool(out);
    }
};
int main(){
    setupRussianConsole();
    DataValidator validator;
    validator.addValidationRule("X",-10000,10000);
    validator.addValidationRule("Y",-10000,10000);
    validator.addValidationRule("Высота",0,5000);
    validator.addValidationRule("Скорость",0,300);
    validator.addValidationRule("Ускорение",0,20);
    validator.validateCoordinates(5000.5,3000.2,10000);
    validator.validateSpeed(350);
    validator.validateAcceleration(25);
    if(!validator.generateValidationReport()){std::cerr<<"Не удалось записать отчёт\n";return 1;}
    std::cout<<"Отчёт записан в validation_report.txt. Корректно: "
        <<validator.getValidationScore()<<"% проверок\n";
}
