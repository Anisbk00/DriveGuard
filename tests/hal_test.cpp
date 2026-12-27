#include<memory>
#include "ItelemetrySource.h"
#include <cassert>
#include <iostream>
#include "DriveRuntime.h"

class TestTelemetrySource : public ItelemetrySource {
    private:
        telemetry telemetry_;
    public:
        void step(DriveState)override{
            telemetry_.tick++;
            if(telemetry_.tick==1){
                telemetry_.currentA=60.0;
            }else{
                telemetry_.currentA=0.0;
            };
        };

        telemetry getTelemetry()const override{
            return telemetry_;
        };

};



int main() {
    // Test 1: Inject the alternative source
    DriveRuntime runtime(
        std::make_unique<TestTelemetrySource>()
    );

    bool accepted = runtime.start();
    assert(accepted);

    // Test 2: Inject overcurrent
    runtime.step();

    assert(runtime.getTelemetry().currentA == 60.0);
    assert(runtime.getState() == DriveState::Faulted);
    assert(runtime.hasActiveFaults());

    auto history = runtime.getFaultHistory();

    assert(history.size() == 1);
    assert(history[0].code == FaultCode::OverCurrent);
    assert(history[0].telemetry.tick == 1);

    // Test 3: Reject reset
    accepted = runtime.reset();
    assert(!accepted);

    // Test 4: Fault condition disappears
    runtime.step();

    assert(!runtime.hasActiveFaults());
    assert(runtime.getState() == DriveState::Faulted);

    // Test 5: Accept explicit reset
    accepted = runtime.reset();

    assert(accepted);
    assert(runtime.getState() == DriveState::Stopped);

    std::cout << "All HAL tests passed!\n";
}