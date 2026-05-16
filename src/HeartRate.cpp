#include <iostream>
#include <string>
#include <algorithm>
#include <ctime>

using namespace std;

class HeartRate : public Observation {
    // Instance Variables
    private: time_t time;
    private: string tag = "bpm";
    private: int heartRate;

    // Constructors
    public: HeartRate(time_t time, int heartRate) : Observation(time, "bpm", to_string(heartRate)) {
        this->time = time;
        this->heartRate = heartRate;
    }

    // Getters
    public: time_t getTime() {
        return this->time;
    }
};