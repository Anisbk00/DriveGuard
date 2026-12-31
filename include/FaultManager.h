#ifndef Faultmanager_h
#define Faultmanager_h
#include "FaultDetector.h"
#include "DriveController.h"
#include "MotorSimulator.h"
#include<vector>

using namespace std;

struct FaultEvent{
    FaultCode code;
    //explicitly tells the compiler to look for the telemetry type in the global namespace.
    ::telemetry telemetry;
};

class FaultManager{
    private:
        vector<FaultCode> activeFaults_;
        vector<FaultEvent> history_;
        bool hasSample_;
    public:
        void update(const telemetry& telemtry,const vector<FaultCode>& detectFaults);
        bool hasActiveFaults()const;
        bool canReset()const;
        vector<FaultEvent> getHistory()const;
        bool getHasSample()const;
};





#endif