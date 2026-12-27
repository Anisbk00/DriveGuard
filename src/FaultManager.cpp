#include "FaultManager.h"
#include "FaultDetector.h"
#include "DriveController.h"
#include "MotorSimulator.h"
#include<vector>
#include<algorithm>

using namespace std;




void FaultManager::update(const telemetry& telemetry_,
    const vector<FaultCode>& detecteFaults){
    for (const auto fault:detecteFaults){
        if (find(FaultManager::activeFaults_.begin(),FaultManager::activeFaults_.end(),fault)==FaultManager::activeFaults_.end()){
            FaultEvent fault_event;
            fault_event.code=fault;
            fault_event.telemetry=telemetry_;
            FaultManager::history_.push_back(fault_event);
        };
    };
    FaultManager::activeFaults_=detecteFaults;
    FaultManager::hasSample_=true;
};



bool FaultManager::hasActiveFaults()const{
    return !FaultManager::activeFaults_.empty();
};


bool FaultManager::canReset()const{
    return hasSample_ && activeFaults_.empty();
};

bool FaultManager::getHasSample()const{
    return FaultManager::hasSample_;
};

vector<FaultEvent> FaultManager::getHistory()const{
    return FaultManager::history_;
};