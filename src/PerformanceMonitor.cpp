#include<chrono>
#include "PerformanceMonitor.h"
#include<cmath>
#include<stdexcept>

using namespace std;

PerformanceMonitor::PerformanceMonitor(double budgetUs):budgetUs_(budgetUs){
    if(budgetUs<=0){
        throw invalid_argument("invalid argument");
    };
};

void PerformanceMonitor::record(double durationUs){
    if(durationUs<0 || !isfinite(durationUs)){
        throw invalid_argument("argument invalid");
    };
    if(count_==0){
        minimum_=durationUs;
        maximum_=durationUs;
    }else{
        minimum_=min(getMinimum(),durationUs);
        maximum_=max(getMaximum(),durationUs);
    };
    total_+=durationUs;
    count_++;
    if (durationUs > budgetUs_) {
        ++overruns_;
    }
};

double PerformanceMonitor::getMinimum() const {
    return minimum_;
};

double PerformanceMonitor::getMaximum() const {
    return maximum_;
};

double PerformanceMonitor::getAverage() const {
    if (count_ == 0) {
        return 0.0;
    }

    return total_ / count_;
};

double PerformanceMonitor::getBudget() const {
    return budgetUs_;
};

std::size_t PerformanceMonitor::getCount() const {
    return count_;
};

std::size_t PerformanceMonitor::getOverruns() const {
    return overruns_;
};

void PerformanceMonitor::reset() {
    minimum_ = 0.0;
    maximum_ = 0.0;
    total_ = 0.0;
    count_ = 0;
    overruns_ = 0;
};


