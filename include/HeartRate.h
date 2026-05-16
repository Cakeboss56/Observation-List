#ifndef HEART_RATE_H
#define HEART_RATE_H

#include <string>
#include <ctime>
#include "Observation.h"

using namespace std;

class HeartRate : public Observation {
    private: time_t time;
    private: string tag;
    private: int heartRate;

    public: HeartRate()
};
#endif