#include<vector>
#include<stdexcept>
#include "ScenarioSource.h"
#include<utility>

using namespace std;

ScenarioSource::ScenarioSource(vector<ScenarioStep> sc):scenario_(move(sc)){
    if (scenario_.empty()){
        throw invalid_argument("argument can't be null");
    };
};

bool ScenarioSource::hasNext()const{
    return index_<scenario_.size();
};

void ScenarioSource::step(DriveState){
    if(!ScenarioSource::hasNext()){
        throw out_of_range("no next scenario available");
    }else{
        auto& current_step=scenario_[index_];
        telemetry_.temperatureC=current_step.temperatureC;
        telemetry_.currentA=current_step.currentA;
        telemetry_.speedRpm=current_step.speedRpm;
        telemetry_.tick++;
        index_++;
    };
};

telemetry ScenarioSource::getTelemetry()const{
    return telemetry_;
};

void ScenarioSource::reset(){
    index_=0;
    telemetry_=telemetry{};


};