#ifndef faultDetector_h
#define faultDetector_h
#include "Telemetry.h"
#include<vector>
using namespace std;


enum FaultCode{
    OverTemprature,
    OverCurrent,
};

class FaultDetector{
    private:
        static constexpr double MAX_TEMP=75.0;
        static constexpr double MAX_CURRENT=50.0;
    public:
        vector<FaultCode> detect(const telemetry& telemtry_)const;

};







#endif