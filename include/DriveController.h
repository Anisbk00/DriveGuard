#ifndef DriveController_h
#define DriveController_h

enum class DriveState{
    Stopped,
    Running,
    Faulted,
};

class DriveController{
    private:
        DriveState state_=DriveState::Stopped;
    public:
       // DriveController();
        //~DriveController();
        bool start();
        bool stop();
        bool reportFault();
        bool reset();

        DriveState getState_() const;
};

#endif

