#ifndef HEART_RATE_H
#define HEART_RATE_H

#include "Observation.h"

class HeartRate : public Observation {
    public: HeartRate(time_t time, int heartRate);

    public: string toString() const;

};
#endif