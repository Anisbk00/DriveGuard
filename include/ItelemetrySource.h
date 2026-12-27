#ifndef ItelemetrySource_h
#define ItelemetrySource_h
#include "DriveController.h"
#include "telemetry.h"

using namespace std;

class ItelemetrySource{
    public:
    virtual void step(DriveState state)=0;
    virtual telemetry getTelemetry()const=0;

    virtual ~ItelemetrySource() = default;


};





#endif