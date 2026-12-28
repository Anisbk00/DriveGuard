#ifndef TelemetryQueue_h
#define TelemetryQueue_h

#include "telemetry.h"
#include<queue>
#include<mutex>
#include<condition_variable>

using namespace std;

class TelemetryQueue{
    private:
        queue<telemetry> queue_;
        mutex mtx_;
        condition_variable cv_;
        bool closed_=false;
    public:
        bool push(const telemetry& data);
        bool pop(telemetry& data);
        void close();

};
#endif