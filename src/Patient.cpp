#include <string>
#include "Patient.h"

using namespace std;

// Constructors
Patient::Patient(Identity identity, vector<Observation> observations) : identity(identity) {
}

// Getters
Identity Patient::getIdentity() const {
    return this->identity;
}

vector<Observation> Patient::getObservations() const {
    return this->observations;
}

// Methods
bool Patient::matches(const Patient& other) const {
    return this->identity.matches(other.identity);
}

bool Patient::isLessThan(const Patient& other) const {
    return this->identity.isLessThan(other.identity);
}

string Patient::toString() const {
    return this->identity.toString();
}