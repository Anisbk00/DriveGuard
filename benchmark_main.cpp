#include<iostream>
#include<chrono>
#include "DriveRuntime.h"
#include "PerformanceMonitor.h"

using namespace std;

int main(int argc,char* argv[]){
    PerformanceMonitor monitor(10);
    DriveRuntime runtime;
    if (!runtime.start()){
        return 1;
    };

    for(int i=0;i<500;i++){
        DriveRuntime runtime;
        if (!runtime.start()){
            return 1;
        };
        for(int j=0;i<20;i++){
            auto start=chrono::steady_clock::now();
            runtime.step();
            auto end=chrono::steady_clock::now();
            auto elapsed=end-start;
            auto duration=chrono::duration<double,micro>(elapsed).count();
            monitor.record(duration);
        };
    };
    std::cout << "\nDriveGuard Performance Report\n";
    std::cout << "Total cycles: "<< monitor.getCount() << '\n';
    std::cout << "Minimum duration: "<< monitor.getMinimum() << " us\n";
    std::cout << "Maximum duration: "<< monitor.getMaximum() << " us\n";
    std::cout << "Average duration: "<< monitor.getAverage() << " us\n";
    std::cout << "Execution budget: "<< monitor.getBudget() << " us\n";
    std::cout << "Budget overruns: "<< monitor.getOverruns() << '\n';
    return 0;
}