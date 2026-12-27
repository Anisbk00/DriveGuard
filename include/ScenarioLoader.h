#ifndef ScenarioLoader_h
#define ScenarioLoader_h

#include<fstream>
#include<string>
#include "ScenarioSource.h"
using namespace std;

class ScenarioLoader{
    public:
        static vector<ScenarioStep> load(const string& filename);
};

#endif