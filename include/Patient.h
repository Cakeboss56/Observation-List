#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include "Identity.h"

using namespace std;

// Declarations
class Patient {
    private: Identity identity;

    public: Patient(Identity identity);

    public: Identity getIdentity() const;

    public: bool matches(const Patient& other) const;
    public: bool isLessThan(const Patient& other) const;

    public: string toString() const;
};
#endif