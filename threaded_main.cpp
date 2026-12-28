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

    auto sceanrio=ScenarioLoader::load(argv[1]);
    DriveRuntime runtime(make_unique<ScenarioSource>(sceanrio));
    TelemetryQueue queue;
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

    thread producer([&queue,&runtime,&sceanrio](){
        for(size_t i=0;i<sceanrio.size();i++){
            runtime.step();
            queue.push(runtime.getTelemetry());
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