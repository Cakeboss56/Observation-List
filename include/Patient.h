#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include "vector"
#include "Identity.h"
#include "Observation.h"

using namespace std;

// Declarations
class Patient {
    private: Identity identity;
    private: vector<Observation*> observations;

    public: Patient(Identity identity, vector<Observation> Observations);

    public: Identity getIdentity() const;
    public: vector<Observation> getObservations() const;

    public: bool matches(const Patient& other) const;
    public: bool isLessThan(const Patient& other) const;

    public: string toString() const;
};
#endif