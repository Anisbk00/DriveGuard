#include "DriveRuntime.h"
#include<vector>
#include<memory>
#include<utility>
#include<stdexcept>
#include "MotorSimulator.h"
using namespace std;



DriveRuntime::DriveRuntime()
    : source_(std::make_unique<MotorSimulatior>()) {
};

DriveRuntime::DriveRuntime(unique_ptr<ItelemetrySource> source):source_(move(source)){
    if (source_==nullptr){
        throw invalid_argument("Telemetry source cannot be null");
    };
};

bool DriveRuntime::start(){
    return DriveRuntime::drive_.start();
};

bool DriveRuntime::stop(){
    return DriveRuntime::drive_.stop();
};

void DriveRuntime::step(){
    auto state=drive_.getState_();
    source_->step(state);
    telemetry data=source_->getTelemetry();
    manager_.update(data,detector_.detect(data));
    if(manager_.hasActiveFaults()){
        drive_.reportFault();
    };
};

bool DriveRuntime::reset(){
    if (!manager_.canReset()){
        return false;
    }
    return drive_.reset();
};

DriveState DriveRuntime::getState(){
    return drive_.getState_();
}

telemetry DriveRuntime::getTelemetry() const {
    return source_->getTelemetry();
}

bool DriveRuntime::hasActiveFaults() const {
    return manager_.hasActiveFaults();
}

std::vector<FaultEvent>
DriveRuntime::getFaultHistory() const {
    return manager_.getHistory();
}