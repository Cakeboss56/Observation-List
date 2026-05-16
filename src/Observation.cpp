#include <iostream>
#include <string>
#include <algorithm>
#include <ctime>
#include "Observation.h"

using namespace std;

// Constructors
Observation::Observation(time_t time, string tag, string data) {
    this->time = time;
    this->tag = tag;
    this->data = data;
}

// Getters
time_t Observation::getTime() const {
    return this->time;
}

string Observation::getTag() const {
    return this->tag;
}

string Observation::getData() const {
    return this->data;
}

// Methods
bool matches(Observation other) const {
    return (this->time == other.getTime())
    && (this->tag == other.getTag())
    && (this->data == other.getData());
}


string Observation::toString() const {
    return to_string(this->time) 
    + ", " 
    + this->tag 
    + ", " 
    + this->data;
}