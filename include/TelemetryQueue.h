#ifndef TelemetryQueue_h
#define TelemetryQueue_h

#include "telemetry.h"
#include<queue>
#include<mutex>
#include<condition_variable>
#include <cstddef>



class TelemetryQueue{
    private:
        std::queue<telemetry> queue_;
        const std::size_t capacity_;
        std::mutex mtx_;
        std::condition_variable notEmpty_;
        std::condition_variable notFull_;
        bool closed_=false;
    public:
        explicit TelemetryQueue(std::size_t capacity=256);

        bool push(const telemetry& data);
        bool pop(telemetry& data);
        void close();

};
#endif