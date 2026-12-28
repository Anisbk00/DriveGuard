#include <gtest/gtest.h>
#include "DriveController.h"

TEST(DriveControllerTests, InitiallyStopped) {
    DriveController drive;

    EXPECT_EQ(drive.getState_(), DriveState::Stopped);
}

TEST(DriveControllerTests, CanStart) {
    DriveController drive;

    EXPECT_TRUE(drive.start());
    EXPECT_EQ(drive.getState_(), DriveState::Running);
}

TEST(DriveControllerTests, RejectsDoubleStart) {
    DriveController drive;

    ASSERT_TRUE(drive.start());

    EXPECT_FALSE(drive.start());
    EXPECT_EQ(drive.getState_(), DriveState::Running);
}

TEST(DriveControllerTests, CanStop) {
    DriveController drive;

    ASSERT_TRUE(drive.start());

    EXPECT_TRUE(drive.stop());
    EXPECT_EQ(drive.getState_(), DriveState::Stopped);
}

TEST(DriveControllerTests, ReportsFault) {
    DriveController drive;

    ASSERT_TRUE(drive.start());

    EXPECT_TRUE(drive.reportFault());
    EXPECT_EQ(drive.getState_(), DriveState::Faulted);
}

TEST(DriveControllerTests, RejectsStartWhenFaulted) {
    DriveController drive;

    ASSERT_TRUE(drive.reportFault());

    EXPECT_FALSE(drive.start());
    EXPECT_EQ(drive.getState_(), DriveState::Faulted);
}

TEST(DriveControllerTests, ResetReturnsToStopped) {
    DriveController drive;

    ASSERT_TRUE(drive.reportFault());

    EXPECT_TRUE(drive.reset());
    EXPECT_EQ(drive.getState_(), DriveState::Stopped);
}