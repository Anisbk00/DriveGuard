#include <cstddef>
#ifndef PerformanceMonitor_h
#define PerformanceMonitor_h

using namespace std;

class PerformanceMonitor{
    private:
        double minimum_=0.0;
        double maximum_=0.0;
        double total_=0.0;

        //maximum execution time allowed for 1 cycle in us = micro seconds
        double budgetUs_;
        size_t count_=0;
        size_t overruns_=0;
    public:
        explicit PerformanceMonitor(double budgetUs);
        void record(double durationUs);
        double getMinimum() const;
        double getMaximum() const;
        double getAverage() const;
        double getBudget() const;

        size_t getCount()const;
        size_t getOverruns()const;

        void reset();

};
#endif