#ifndef OBSERVATION_H
#define OBSERVATION_H

#include <string>
#include <ctime>

using namespace std;

// Declarations
class Observation {
    private: time_t time;
    private: string tag;
    private: string data;

    public: Observation(time_t time, string tag, string data);

    public: time_t getTime() const;
    public: string getTag() const;
    public: string getData() const;

    public: bool matches(Observation other);
    public: string toString() const;
};
#endif