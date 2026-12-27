#include<iostream>
#include "DriveController.h"
#include<cassert>
#include "MotorSimulator.h"
#include "FaultDetector.h"
#include<vector>

using namespace std;


int main(){
    DriveController drive;
    MotorSimulatior motor;
    telemetry data;
    FaultDetector detector;
    vector<FaultCode> v;

    drive.start();
    for (int i=0;i<30;i++){
        motor.step(drive.getState_());
        data=motor.getTelemetry();
        v=detector.detect(data);
        cout<<"\ntick : "<<data.tick<<"----Temperature : "<<data.temperatureC;
        if(!v.empty()){
            drive.reportFault();
            cout<<"\nFault detected\n";
            break;
        };
    };
    assert(drive.getState_()==DriveState::Faulted);











    return 0;
}