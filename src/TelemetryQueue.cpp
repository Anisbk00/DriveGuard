#include<queue>
#include<mutex>
#include<condition_variable>
#include "TelemetryQueue.h"
#include <cstddef>
#include<stdexcept>

using namespace std;


TelemetryQueue::TelemetryQueue(size_t capacity): capacity_(capacity){
    if(capacity_==0){
        throw invalid_argument("Err: capacity can't be negative !!\n");
    };
};


bool TelemetryQueue::push(const telemetry& data){
    unique_lock lock(mtx_);
    notFull_.wait(lock,[this](){
         return queue_.size()<capacity_ || closed_;
    });

    if (closed_){
        return false;
    };
    queue_.push(data);
    lock.unlock();
    notEmpty_.notify_one();
    return true;
};



bool TelemetryQueue::pop(telemetry& data){
    
    unique_lock lock(mtx_);
    notEmpty_.wait(lock,[this](){
        return !queue_.empty() || closed_==true;
    });
    if(queue_.empty()){
        return false;
    }else{
        data=queue_.front();
        queue_.pop();
        lock.unlock();
        notFull_.notify_one();
        return true;

    };

};

void TelemetryQueue::close(){
    {
        lock_guard lock(mtx_);
        closed_=true;
    }
    notEmpty_.notify_all();
    notFull_.notify_all();
};