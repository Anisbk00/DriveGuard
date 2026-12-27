#include "DriveController.h"
#include<iostream>


using namespace std;

bool DriveController::start(){
    if(getState_()==DriveState::Stopped){
        state_=DriveState::Running;
        return true;
    }
    return false;
};

bool DriveController::stop(){
    if (getState_()==DriveState::Running){
        state_=DriveState::Stopped;
        return true;
    }
    return false;
};

bool DriveController::reportFault(){
    if(getState_()==DriveState::Faulted){
        return false;
    }
    state_=DriveState::Faulted;
    return true;
    
};

bool DriveController::reset(){
    if(getState_()== DriveState::Faulted){
        state_=DriveState::Stopped;
        return true;
    }
    return false;
};

DriveState DriveController::getState_()const{
    return state_;
};