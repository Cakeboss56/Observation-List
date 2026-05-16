#include <algorithm>
#include <string>
#include "Identity.h"

using namespace std;

// Constructors
Identity::Identity(string lastName, string firstName, string dateOfBirth) {
    this->lastName = lastName;
    this->firstName = firstName;
    this->dateOfBirth = dateOfBirth;
}

// Getters
string Identity::getLastName() const {
    return this->lastName;
}

string Identity::getFirstName() const {
    return this->firstName;
}

string Identity::getDateOfBirth() const {
    return this->dateOfBirth;
}

// Methods
bool Identity::matches(const Identity& other) const {
    return (this->lastName == other.lastName)
    && (this->firstName ==  other.firstName)
    && (this->dateOfBirth == other.dateOfBirth);
}

bool Identity::isLessThan(const Identity& other) const {
    if (toLowerCase(this->lastName) != toLowerCase(other.lastName)) {
        return toLowerCase(this->lastName) < toLowerCase(other.lastName);
    }

    if (toLowerCase(this->firstName) != toLowerCase(other.firstName)) {
        return toLowerCase(this->firstName) < toLowerCase(other.firstName);
    }

    return toLowerCase(this->dateOfBirth) < toLowerCase(other.dateOfBirth);
}

string Identity::toString() const {
    return this->lastName
    + ", " 
    + this->firstName
    + ", "
    + this->dateOfBirth;
}

// Helper Methods
string Identity::toLowerCase(string text) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    return text;
}