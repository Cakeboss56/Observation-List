#include <string>
#include <algorithm>
#include <iostream>
#include <ctime>
#include <vector>

using namespace std;

class Identity {
    // Instance Variables
    private: string lastName;
    private: string firstName;
    private: string dateOfBirth;

    // Constructors
    public: Identity(string lastName, string firstName, string dateOfBirth) {
        this->lastName = lastName;
        this->firstName = firstName;
        this->dateOfBirth = dateOfBirth;
    }

    // Getters
    public: string getLastName() const {
        return this->lastName;
    }

    public: string getFirstName() const {
        return this->firstName;
    }

    public: string getDateOfBirth() const {
        return this->dateOfBirth;
    }

    // Methods
    public: bool matches(Identity other) {
        return (this->lastName == other.lastName)
        && (this->firstName == other.firstName)
        && (this->dateOfBirth == other.dateOfBirth);
    }

    public: bool isLessThan(Identity other) {
        if (toLowerCase(this->lastName) != toLowerCase(other.lastName)) {
            return toLowerCase(this->lastName) < toLowerCase(other.lastName);
        }

        if (toLowerCase(this->firstName) != toLowerCase(other.firstName)) {
            return toLowerCase(this->firstName) < toLowerCase(other.firstName);
        }

        return toLowerCase(this->dateOfBirth) < toLowerCase(other.dateOfBirth);
    }

    public: string toString() {
        return lastName + ", " + firstName + ", " + dateOfBirth;
    }

    // Helper Methods
    private: string toLowerCase(string text) {
        transform(text.begin(), text.end(), text.begin(), ::tolower);
        return text;
    }
};

class Observation {
    // Instance Variables
    private: time_t time;
    private: string tag;
    private: string data;
    
    // Constructors
    public: Observation(time_t time, string tag, string data) {
        this->time = time;
        this->tag = tag;
        this->data = data;
    }

    // Getters
    public: time_t getTime() {
        return this->time;
    }

    public: string getTag() {
        return this->tag;
    }

    public: string getData() {
        return this->data;
    }

    // Methods
    public: string toString() {
        return to_string(this->time) + ", " + this->tag + ", " + this->data;
    }
};

class ObservationList {
    // Instance Variables
    private: vector<Observation*> observations;

    // Constructors
    public: ObservationList() {
    }

    // Methods
    public: void add(Observation* observation) {
        this->observations.push_back(observation);
    }
};

class Patient {
    // Instance Variables
    private: Identity identity;
    private: ObservationList observationList;

    // Constructors
    public: Patient(Identity identity) : identity(identity) {
    }

    // Getters
    public: Identity getIdentity() {
        return this->identity;
    }

    public: ObservationList& getObservationList() {
        return this->observationList;
    }

    // Methods
    public: void addObservaion(Observation* observation) {
        this->observationList.add(observation);
    }
};

