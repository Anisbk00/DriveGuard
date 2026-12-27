#ifndef Drive_Runtime_h
#define Drive_Runtime_h
#include "DriveController.h"
#include "ItelemetrySource.h"
#include "FaultDetector.h"
#include "FaultManager.h"
#include<vector>
#include<memory>
#include<utility>
#include "MotorSimulator.h"
using namespace std;



class DriveRuntime{
    private:
        DriveController drive_;
        unique_ptr<ItelemetrySource> source_;
        FaultDetector detector_;
        FaultManager manager_;
    public:
        DriveRuntime();
        explicit DriveRuntime(unique_ptr<ItelemetrySource> source);

        DriveState getState();
        telemetry getTelemetry()const;
        bool hasActiveFaults()const;
        vector<FaultEvent> getFaultHistory()const;
        bool start();
        bool stop();
        bool reset();

        void step();
        DriveState getState()const;

        vector<FaultEvent> getFaulthistory()const;
};
#endif