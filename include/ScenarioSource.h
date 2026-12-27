#ifndef ScenarioSource_h
#define ScenarioSource_h
#include<vector>
#include<stdexcept>
#include "ItelemetrySource.h"

using namespace std;

struct ScenarioStep{
    double temperatureC;
    double currentA;
    int speedRpm;
    
};

class ScenarioSource : public ItelemetrySource{
    private:
        vector<ScenarioStep> scenario_;
        size_t index_=0;
        telemetry telemetry_;
    public:
        explicit ScenarioSource(vector<ScenarioStep> sc);
        void step(DriveState state)override;
        telemetry getTelemetry()const;
        bool hasNext()const;
        void reset();

};








#endif