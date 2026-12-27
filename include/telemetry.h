#ifndef TELEMETRY_H
#define TELEMETRY_H
#include<cstdint>

struct telemetry{
    int speedRpm=0;
    double currentA=0.0;
    double temperatureC=25.0;
    uint64_t tick=0;
};
#endif