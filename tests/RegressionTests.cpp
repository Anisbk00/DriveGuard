#include "ScenarioLoader.h"
#include "DriveRuntime.h"
#include <gtest/gtest.h>
#include<memory>

TEST(Regression_test,DG_001){
    auto normal = ScenarioLoader::load("scenarios/normal.csv");
    DriveRuntime runtime(make_unique<ScenarioSource>(normal));
    ASSERT_TRUE(runtime.start());
    for(size_t i=0;i<normal.size();i++){
        runtime.step();
    };
    EXPECT_TRUE(runtime.getFaultHistory().empty());
    EXPECT_EQ(runtime.getState(),DriveState::Running);
};




TEST(Regression_test,DG_002){
    auto overcurrent=ScenarioLoader::load("scenarios/overcurrent.csv");
    DriveRuntime runtime(make_unique<ScenarioSource>(overcurrent));
    ASSERT_TRUE(runtime.start());
    for(size_t i=0;i<overcurrent.size();i++){
        runtime.step();
    };
    auto history = runtime.getFaultHistory();

    ASSERT_EQ(history.size(), 1u);

    EXPECT_EQ(history[0].code, FaultCode::OverCurrent);
    EXPECT_EQ(history[0].telemetry.tick, 3u);
    EXPECT_EQ(runtime.getState(),DriveState::Faulted);
};





TEST(Regression_test,DG_003){
    auto overtemp=ScenarioLoader::load("scenarios/overtemperature.csv");
    DriveRuntime runtime(make_unique<ScenarioSource>(overtemp));
    ASSERT_TRUE(runtime.start());
    for(size_t i=0;i<overtemp.size();i++){
        runtime.step();
    };
    auto history = runtime.getFaultHistory();

    ASSERT_EQ(history.size(), 1u);

    EXPECT_EQ(history[0].code,FaultCode::OverTemprature);

    EXPECT_EQ(history[0].telemetry.tick, 4u);
    EXPECT_EQ(runtime.getState(),DriveState::Faulted);
};