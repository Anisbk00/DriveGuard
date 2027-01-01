#include<iostream>
#include<cassert>
#include<vector>
#include<thread>
#include "ScenarioLoader.h"
#include "DriveRuntime.h"
#include "TelemetryQueue.h"
#include <memory>
#include "ScenarioSource.h"

using namespace std;

int main(int argc,char* argv[]){
    if (argc != 2) {
        cerr << "Please provide a filename\n";
        return 1;
    }

    auto scenario=ScenarioLoader::load(argv[1]);

    const size_t totalSteps=scenario.size();

    DriveRuntime runtime(make_unique<ScenarioSource>(move(scenario)));
    

    TelemetryQueue queue(64);

    if (!runtime.start()) {
        cerr<< "Cannot start drive\n";
        return 1;
    }

    thread consumer([&queue](){
        telemetry data{};
        cout<<"--------------START-------------"<<endl;
        while(queue.pop(data)){
            cout<<"tick: "<<data.tick<<endl;
            cout<<"temp: "<<data.temperatureC<<endl;
            cout<<"current: "<<data.currentA<<endl;
            cout<<"speed: "<<data.speedRpm<<endl;
            cout<<"-----------------------------"<<endl;
        };
    });

    thread producer([&queue,&runtime,totalSteps](){
        for(size_t i=0;i<totalSteps;i++){
            runtime.step();
            if (!queue.push(runtime.getTelemetry())){
                break;
            };
        };
        queue.close();
    });

    producer.join();
    consumer.join();

    cout << "Recorded fault events: "
     << runtime.getFaultHistory().size()
     << '\n';

    return 0;
}