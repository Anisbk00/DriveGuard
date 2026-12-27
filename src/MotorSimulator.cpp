#include "DriveController.h"
#include "MotorSimulator.h"
#include<iostream>
using namespace std;


telemetry MotorSimulatior::getTelemetry()const{
    return telemtry_;
};

void MotorSimulatior::step(DriveState state){
    if (state==DriveState::Running){
            telemtry_.speedRpm=min(getTelemetry().speedRpm+300,1500);
            telemtry_.temperatureC+=2.0;
            if (getTelemetry().speedRpm==1500){
                telemtry_.currentA=20.0;
            }else{
                telemtry_.currentA=40.0;
            };
            telemtry_.tick+=1;
    }else{
            telemtry_.speedRpm=max(getTelemetry().speedRpm-300,0);
            telemtry_.currentA=0.0;
            telemtry_.temperatureC=max(getTelemetry().temperatureC-1.0,25.0);
            telemtry_.tick+=1;

    };
};

