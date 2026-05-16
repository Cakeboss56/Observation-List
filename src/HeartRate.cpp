#include "HeartRate.h"

using namespace std;

HeartRate::HeartRate(time_t time, int heartRate) 
    : Observation(time, "bpm", to_string(heartRate)) {
}

string HeartRate::toString() const {
    return "Heart Rate: " + getData() + " bpm";
}