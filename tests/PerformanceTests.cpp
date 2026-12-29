#include<gtest/gtest.h>
#include<stdexcept>
#include<limits>

#include "PerformanceMonitor.h"

using namespace std;




TEST(PerformanceMonitorTests,InitiallyEmpty){
    PerformanceMonitor monitor(15);
    EXPECT_EQ(monitor.getCount(), 0u);
    EXPECT_EQ(monitor.getOverruns(), 0u);
    EXPECT_DOUBLE_EQ(monitor.getAverage(), 0.0);
    EXPECT_DOUBLE_EQ(monitor.getMinimum(), 0.0);
    EXPECT_DOUBLE_EQ(monitor.getMaximum(), 0.0);
};

TEST(PerformanceMonitorTests, CalculatesStatistics) {
    PerformanceMonitor monitor(10.0);

    monitor.record(5.0);
    monitor.record(10.0);
    monitor.record(15.0);

    EXPECT_DOUBLE_EQ(monitor.getMinimum(), 5.0);
    EXPECT_DOUBLE_EQ(monitor.getMaximum(), 15.0);
    EXPECT_DOUBLE_EQ(monitor.getAverage(), 10.0);

    EXPECT_EQ(monitor.getCount(), 3u);
};

TEST(PerformanceMonitorTests, DetectsOverruns) {
    PerformanceMonitor monitor(10.0);

    monitor.record(5.0);
    monitor.record(12.0);
    monitor.record(15.0);

    EXPECT_EQ(monitor.getOverruns(), 2u);
};

TEST(PerformanceMonitorTests, ResetPreservesBudget) {
    PerformanceMonitor monitor(10.0);

    monitor.record(20.0);
    monitor.reset();

    EXPECT_EQ(monitor.getCount(), 0u);
    EXPECT_EQ(monitor.getOverruns(), 0u);

    EXPECT_DOUBLE_EQ(monitor.getBudget(), 10.0);
    EXPECT_DOUBLE_EQ(monitor.getAverage(), 0.0);
}

TEST(PerformanceMonitorTests, AcceptsExactBudget) {
    PerformanceMonitor monitor(10.0);

    monitor.record(10.0);

    EXPECT_EQ(monitor.getOverruns(), 0u);
}

TEST(PerformanceMonitorTests, RejectsInvalidBudget) {
    EXPECT_THROW(
        PerformanceMonitor(0.0),
        std::invalid_argument
    );

    EXPECT_THROW(
        PerformanceMonitor(-5.0),
        std::invalid_argument
    );
}



TEST(PerformanceMonitorTests, RejectsInvalidDuration) {
    PerformanceMonitor monitor(10.0);

    EXPECT_THROW(
        monitor.record(-1.0),
        std::invalid_argument
    );

    EXPECT_THROW(
        monitor.record(
            std::numeric_limits<double>::quiet_NaN()
        ),
        std::invalid_argument
    );
}