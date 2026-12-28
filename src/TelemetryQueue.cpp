#include<queue>
#include<mutex>
#include<condition_variable>
#include "TelemetryQueue.h"

using namespace std;


bool TelemetryQueue::push(const telemetry& data){
    {
        lock_guard lock(mtx_);
        if (closed_){
            return false;
        };
        queue_.push(data);
    }
    cv_.notify_one();
    return true;
};



bool TelemetryQueue::pop(telemetry& data){
    {
        unique_lock lock(mtx_);
        cv_.wait(lock,[this](){
            return !queue_.empty() || closed_==true;
        });
        if(queue_.empty()){
            return false;
        }else{
            data=queue_.front();
            queue_.pop();
            return true;
        };
    }

};

void TelemetryQueue::close(){
    {
        lock_guard lock(mtx_);
        closed_=true;
    }
    cv_.notify_all();
};