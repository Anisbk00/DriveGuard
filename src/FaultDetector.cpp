#include "FaultDetector.h"
#include<vector>


using namespace std;


vector<FaultCode> FaultDetector::detect(const telemetry& telemtry)const{
    vector<FaultCode> v;
    if(telemtry.temperatureC >= FaultDetector::MAX_TEMP){
        v.push_back(FaultCode::OverTemprature);
    }
    if(telemtry.currentA>=FaultDetector::MAX_CURRENT){
        v.push_back(FaultCode::OverCurrent);
    }
    return v;

};