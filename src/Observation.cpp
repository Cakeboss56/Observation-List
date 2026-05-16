#include <iostream>
#include <string>
#include <algorithm>
#include <ctime>
#include "Observation.h"

using namespace std;

Observation::Observation(time_t time, string tag, string value) {
    this->time = time;
    this->tag = tag;
    this->value = value;
}
