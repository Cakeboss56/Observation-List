#ifndef OBSERVATION_H
#define OBSERVATION_H

#include <string>

using namespace std;

// Declarations
class Observation {
    private: time_t time;
    private: string tag;
    private: string value;

    public: Observation(time_t time, string tag, string value);

    public: time_t getTime() const;
    public: string getTag() const;
    public: string getValue() const;

    public: string toString() const;
};
#endif