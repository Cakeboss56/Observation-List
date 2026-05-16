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
    public: bool matches(const Identity& other) const {
        return (this->lastName == other.lastName)
        && (this->firstName == other.firstName)
        && (this->dateOfBirth == other.dateOfBirth);
    }

    public: bool isLessThan(const Identity& other) const {
        if (toLowerCase(this->lastName) != toLowerCase(other.lastName)) {
            return toLowerCase(this->lastName) < toLowerCase(other.lastName);
        }

        if (toLowerCase(this->firstName) != toLowerCase(other.firstName)) {
            return toLowerCase(this->firstName) < toLowerCase(other.firstName);
        }

        return this->dateOfBirth < other.dateOfBirth;
    }

    public: string toCSV() const {
        return lastName + ", " + firstName + ", " + dateOfBirth;
    }

    public: string toString() const {
        return firstName + " " + lastName + ", " + dateOfBirth;
    }

    // Helper Methods
    private: static string toLowerCase(string text) {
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
    public: time_t getTime() const {
        return this->time;
    }

    public: string getTag() const {
        return this->tag;
    }

    public: string getData() const {
        return this->data;
    }

    // Methods
    public: bool matches(const Observation& other) const {
        return (this->time == other.time)
        && (this->tag ==  other.tag)
        && (this->data ==  other.data);
    }

    virtual string toCSV() const {
        return to_string(this->time) + ", " + this->tag + ", " + this->data;
    }

    virtual string toString() const = 0;
};

class HeartRate : public Observation{
    public: HeartRate(time_t time, int heartRate) 
        : Observation(time, "hr", to_string(heartRate)) {
    }

    public: string toString() const override {
        return "Heart Rate: " + getData() + " bpm";
    }
};

class BloodPressure : public Observation {
    public: BloodPressure(time_t time, int systolic, int diastolic) 
        : Observation(time, "bp", to_string(systolic) + "/" + to_string(diastolic)) {
    }

    public: string toString() const override {
        return "Blood Pressure: " + getData() + " bpm";
    }
};

class Temperature : public Observation {
    public: Temperature(time_t time, double temperature)
        : Observation(time, "temp", to_string(temperature)) {
    }

    public: string toString() const override {
        return "Temperature: " + getData() + " F";
    }
};

class Weight : public Observation {
    public: Weight(time_t time, double weight)
        : Observation(time, "wt", to_string(weight)) {
    }

    public: string toString() const override {
        return "Weight: " + getData() + " lbs";
    }
};

class ObservationList {
    // Instance Variables
    private: vector<Observation*> observations;

    // Constructors
    public: ObservationList() {
    }

    // Methods
    public: bool add(Observation* observation) {
        if (observation == nullptr || find(*observation) != nullptr) {
            return false;
        }

        this->observations.push_back(observation);
        return true;
    }

    public: Observation* find(const Observation& observation) {
        for (int index = 0; index < observations.size(); index++) {
            if (observations[index]->matches(observation)) {
                return observations[index];
            }
        }

        return nullptr;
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
    public: Identity getIdentity() const {
        return this->identity;
    }

    public: ObservationList& getObservationList() {
        return this->observationList;
    }

    // Methods
    public: bool matches(const Identity& other) const {
        return this->identity.matches(other);
    }


    public: void addObservation(Observation* observation) {
        this->observationList.add(observation);
    }
};

class PatientList {
    // Instance Variables
    private: vector<Patient> patients;

    // Constructors
    public: PatientList() {
    }

    // Getters
    public: int getPatientCount() const {
        return patients.size();
    }

    // Methods
    public: bool add(Patient patient) {
        if (find(patient.getIdentity()) != nullptr) {
            return false;
        }

        patients.push_back(patient);
        return true;
    }

    public: Patient* findPatient(const Identity& identity) {
        for (int index = 0; index < patients.size(); index++) {
            if (patients[index].matches(identity)) {
                return &patients[index];
            }
        }

        return nullptr;
    }

    public: vector<Patient*> findPatients(const Name& n)
};

void run()

int main() {

}