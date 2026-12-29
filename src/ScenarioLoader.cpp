#include "ScenarioLoader.h"
#include<string>
#include<fstream>
#include<sstream>
#include<memory>
#include<vector>
#include<stdexcept>
#include<algorithm>
#include<cmath>

using namespace std;


vector<ScenarioStep> ScenarioLoader::load(const string& filename){
    ifstream file(filename);

    if(!file.is_open()){
        throw runtime_error("file cannot be opened !!");
    };

    vector<ScenarioStep> scenario;
    string line;

    if (!getline(file,line)){
        throw runtime_error("empty line");
    };

    //to support windows-style line endings when reading on other platforms
    if(!line.empty()&&line.back()=='\r'){
        line.pop_back();
    };

    if(line !="temperatureC,currentA,speedRpm"){
        throw runtime_error("invalid csv header");
    };

    while (getline(file,line)){

        if(!line.empty() && line.back()=='\r'){
            line.pop_back();
        };

        if(count(line.begin(),line.end(),',')!=2){
            throw runtime_error("Invalid column count");
        };

        //to reject whitespace inside a measurement row 
        if (line.find_first_of(" \t\r\v\f") != string::npos){
            throw runtime_error("Unexpected whitespace");
        };

        istringstream stream(line);
        string temp;
        string current;
        string speed;
        if(!getline(stream,temp,',')||!getline(stream,current,','),!getline(stream,speed)){
            throw runtime_error("Missing fields");
        };

        
        //postion to verify that entire string was converted rather than 
        //accidentally accepting corrupted measurements like "75.5abc"
        size_t position =0;
        double tempvalue=stod(temp,&position);
        if (position != temp.size() ||
            !std::isfinite(tempvalue)) {
            throw std::runtime_error("Invalid temperature");
        }
        
        double currentvalue=stod(current,&position);
        if (position != current.size() ||
            !std::isfinite(currentvalue)) {
            throw std::runtime_error("Invalid current");
        };

        int speedvalue=stoi(speed,&position);
        if (position != speed.size()) {
            throw std::runtime_error("Invalid speed");
        };
        
        ScenarioStep step{
            tempvalue,
            currentvalue,
            speedvalue,
        };

        scenario.push_back(step);
    };

    if (file.bad()){
        throw runtime_error("file reading failed");
    };

    if (scenario.empty()){
        throw std::runtime_error("No measurements found");
    };
    return scenario;
};