#include <iostream>
#include <string>
#include <algorithm>
#include <ctime>
#include "HeartRate.h"

using namespace std;

HeartRate::HeartRate(time_t time, int heartRate) : Observation(time, "bpm", to_string(heartRate)) {
    this->time = time;
    this->heartRate = heartRate;
}