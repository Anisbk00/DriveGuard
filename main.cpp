#include<iostream>
#include "DriveController.h"
#include<cassert>
#include "MotorSimulator.h"
#include "FaultDetector.h"
#include<vector>
#include "ScenarioLoader.h"
#include "DriveRuntime.h"

using namespace std;


int main(int argc,char* argv[]){
    
    if(argc!=2){
        cerr<<"provide a filename\n";
        return 1;
    };

    try{
        auto scenario=ScenarioLoader::load(argv[1]);
        std::cout << "DriveGuard - Scenario Runner\n\n";
        std::cout << "Loaded measurements: "<< scenario.size() << "\n\n";
        DriveRuntime runtime(make_unique<ScenarioSource>(scenario));
        if (!runtime.start()) {
            cerr << "Cannot start drive\n";
            return 1;
        };
        for (size_t i = 0; i < scenario.size(); ++i) {

            runtime.step();

            auto data = runtime.getTelemetry();

            cout << "Tick: " << data.tick
                      << " | RPM: " << data.speedRpm
                      << " | Current: " << data.currentA
                      << " | Temp: " << data.temperatureC
                      << '\n';
        };
        cout << "\nScenario execution completed\n";
        cout << "Recorded fault events: "<< runtime.getFaultHistory().size()<< '\n';
        const auto history=runtime.getFaultHistory();
        for (const auto& i: history){
            string faultName;
            switch(i.code){
                case FaultCode::OverTemprature:faultName="Overtemperature";
                break;

                case FaultCode::OverCurrent:faultName="Overcurrent";
                break;

                default: faultName="Unknown";
                break;
            }
            
            cout << "FAULT,"
                << i.telemetry.tick << ","
                << faultName << ","
                << i.telemetry.temperatureC << ","
                << i.telemetry.currentA << ","
                << i.telemetry.speedRpm<< '\n';
        };
        return  0;
        
    }
    catch(const exception& error){
        cerr<<error.what()<<'\n';
        return 1;
    };
}