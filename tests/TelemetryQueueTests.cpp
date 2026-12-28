#include<queue>
#include<mutex>
#include<condition_variable>
#include "TelemetryQueue.h"
#include<gtest/gtest.h>
#include<vector>
#include<thread>


using namespace std;


TEST(TelemetryQueueTests,PushAndPop){
    TelemetryQueue queue;
    telemetry input;
    input.tick=1;
    input.temperatureC=45.0;

    ASSERT_TRUE(queue.push(input));
    telemetry ouput;
    ASSERT_TRUE(queue.pop(ouput));
    EXPECT_EQ(ouput.tick,1u);
    EXPECT_EQ(ouput.temperatureC,45.0);
};



TEST(TelemetryQueueTests,PreservesFIFOOrder){
    TelemetryQueue queue;
    for (int i=1;i<=3;i++){
        telemetry data;
        data.tick=i;
        ASSERT_TRUE(queue.push(data));
    }
    queue.close();
    
    for (int i=1;i<=3;i++){
        telemetry out;
        ASSERT_TRUE(queue.pop(out));
        EXPECT_EQ(out.tick,static_cast<std::uint64_t>(i));
    };
};


TEST(TelemetryQueueTests, RejectsPushAfterClose) {
    TelemetryQueue queue;

    queue.close();

    telemetry data;

    EXPECT_FALSE(queue.push(data));
}


TEST(TelemetryQueueTests, ClosedEmptyQueue) {
    TelemetryQueue queue;

    queue.close();

    telemetry data;

    EXPECT_FALSE(queue.pop(data));
}



TEST(TelemetryQueueTests, DrainsPendingMeasurements) {
    TelemetryQueue queue;

    telemetry input;
    input.tick = 5;

    ASSERT_TRUE(queue.push(input));

    queue.close();

    telemetry output;

    ASSERT_TRUE(queue.pop(output));
    EXPECT_EQ(output.tick, 5u);

    EXPECT_FALSE(queue.pop(output));
}


TEST(TelemetryQueueTests,ConcurrentTransfer) {
    TelemetryQueue queue;
    vector<telemetry> measurements;

    //CONSUMER
    thread consumer([&queue,&measurements](){
        telemetry output;
        while (queue.pop(output)){
            measurements.push_back(output);
        };
    });


    //Producer
    thread producer([&queue](){
        for (int i =1;i<=100;i++){
            telemetry data;
            data.tick=i;
            queue.push(data);
        };
        queue.close();
    });

    producer.join();
    consumer.join();

    ASSERT_EQ(measurements.size(),100u);

    for (std::size_t i = 0; i < measurements.size(); ++i) {
        EXPECT_EQ(measurements[i].tick, i + 1);
    }

};





