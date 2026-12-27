#ifndef MOTOR_SIMULATOR_H
#define MOTOR_SIMULATOR_H
using namespace std;
#include "DriveController.h"
#include <cstdint>
#include "telemetry.h"
#include "ItelemetrySource.h"

class MotorSimulatior : public ItelemetrySource{
    private:
        telemetry telemtry_;
    public:
        void step(DriveState state) override;
        telemetry getTelemetry()const override;

};

#endif