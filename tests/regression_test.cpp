#include<cassert>
#include "DriveRuntime.h"
#include "ScenarioSource.h"
#include<memory>
#include<utility>
#include<iostream>
using namespace std;


void runScenario(){
    vector<ScenarioStep> scenario{
        {35.0,20.0,1500},
        {74.0,20.0,1500},
        {75.0,20.0,1500},
        {80.0,60.0,1500},
        {40.0,20.0,1500},
    };
    DriveRuntime runtime(make_unique<ScenarioSource>(scenario));
    bool accepted=runtime.start();
    assert(accepted);
    
    //tick 1
    runtime.step();
    assert(runtime.getState()==DriveState::Running);
    assert(runtime.getFaultHistory().empty());

    //tick 2
    runtime.step();
    assert(runtime.getState()==DriveState::Running);
    assert(runtime.getFaultHistory().empty());

    //tick 3
    runtime.step();
    assert(runtime.getState()==DriveState::Faulted);
    assert(runtime.getFaultHistory().size()==1);

    accepted=runtime.reset();
    assert(!accepted);

    // Tick 4
    runtime.step();
    assert(runtime.getState() == DriveState::Faulted);
    assert(runtime.getFaultHistory().size() == 2);

    // Tick 5
    runtime.step();
    assert(runtime.getState() == DriveState::Faulted);
    assert(!runtime.hasActiveFaults());

    auto history = runtime.getFaultHistory();
    assert(history.size() == 2);

    assert(history[0].code == FaultCode::OverTemprature);
    assert(history[0].telemetry.tick == 3);

    assert(history[1].code == FaultCode::OverCurrent);
    assert(history[1].telemetry.tick == 4);

    accepted = runtime.reset();

    assert(accepted);
    assert(runtime.getState() == DriveState::Stopped);
    cout << "Regression scenario passed!\n";

};



int main(){
    runScenario();
    runScenario();
    cout<<"both executions passed\n!";
    return 0;
}