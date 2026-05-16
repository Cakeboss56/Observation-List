#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string toLowerCase(string text) {
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        });

    return text;
}

bool equalsIgnoreCase(const string& first, const string& second) {
    return toLowerCase(trim(first)) == toLowerCase(trim(second));
}

vector<string> splitCSVLine(const string& line) {
    vector<string> tokens;
    string token;
    stringstream stream(line);

    while (getline(stream, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

vector<string> splitQueryTokens(const string& line) {
    vector<string> tokens;

    if (line.find(',') != string::npos) {
        return splitCSVLine(line);
    }

    string token;
    stringstream stream(line);

    while (stream >> token) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

bool parseInteger(const string& text, int& value) {
    try {
        size_t position = 0;
        value = stoi(trim(text), &position);
        return position == trim(text).size();
    } catch (...) {
        return false;
    }
}

bool parseDouble(const string& text, double& value) {
    try {
        size_t position = 0;
        value = stod(trim(text), &position);
        return position == trim(text).size();
    } catch (...) {
        return false;
    }
}

bool parseTimeValue(const string& text, time_t& value) {
    try {
        size_t position = 0;
        long long rawValue = stoll(trim(text), &position);

        if (position != trim(text).size()) {
            return false;
        }

        value = static_cast<time_t>(rawValue);
        return true;
    } catch (...) {
        return false;
    }
}

bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int daysInMonth(int month, int year) {
    const int monthLengths[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month == 2 && isLeapYear(year)) {
        return 29;
    }

    return monthLengths[month - 1];
}

bool isValidDate(const string& date) {
    string text = trim(date);

    if (text.size() != 10 || text[2] != '-' || text[5] != '-') {
        return false;
    }

    for (size_t index = 0; index < text.size(); index++) {
        if (index == 2 || index == 5) {
            continue;
        }

        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return false;
        }
    }

    int month = stoi(text.substr(0, 2));
    int day = stoi(text.substr(3, 2));
    int year = stoi(text.substr(6, 4));

    if (year <= 0 || month < 1 || month > 12) {
        return false;
    }

    return day >= 1 && day <= daysInMonth(month, year);
}

int dateKey(const string& date) {
    if (!isValidDate(date)) {
        return 0;
    }

    int month = stoi(date.substr(0, 2));
    int day = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    return year * 10000 + month * 100 + day;
}

string formatDouble(double value, int decimals) {
    stringstream stream;
    stream << fixed << setprecision(decimals) << value;
    return stream.str();
}

string formatObservationTime(time_t observationTime) {
    tm localTime {};

#ifdef _WIN32
    localtime_s(&localTime, &observationTime);
#else
    localtime_r(&observationTime, &localTime);
#endif

    stringstream stream;
    stream << put_time(&localTime, "%m-%d-%Y %H:%M:%S");
    return stream.str();
}

class Name {
private:
    string lastName;
    string firstName;

public:
    Name(const string& lastName, const string& firstName)
        : lastName(trim(lastName)), firstName(trim(firstName)) {
    }

    string getLastName() const {
        return this->lastName;
    }

    string getFirstName() const {
        return this->firstName;
    }

    bool isValid() const {
        return !this->lastName.empty() && !this->firstName.empty();
    }

    bool matches(const Name& other) const {
        return equalsIgnoreCase(this->lastName, other.lastName)
            && equalsIgnoreCase(this->firstName, other.firstName);
    }

    bool isLessThan(const Name& other) const {
        string thisLastName = toLowerCase(this->lastName);
        string otherLastName = toLowerCase(other.lastName);

        if (thisLastName != otherLastName) {
            return thisLastName < otherLastName;
        }

        return toLowerCase(this->firstName) < toLowerCase(other.firstName);
    }

    string toCSV() const {
        return this->lastName + "," + this->firstName;
    }

    string toString() const {
        return this->lastName + ", " + this->firstName;
    }
};

class Identity {
private:
    Name name;
    string dateOfBirth;

public:
    Identity(const string& lastName, const string& firstName, const string& dateOfBirth)
        : name(lastName, firstName), dateOfBirth(trim(dateOfBirth)) {
    }

    Name getName() const {
        return this->name;
    }

    string getLastName() const {
        return this->name.getLastName();
    }

    string getFirstName() const {
        return this->name.getFirstName();
    }

    string getDateOfBirth() const {
        return this->dateOfBirth;
    }

    bool isValid() const {
        return this->name.isValid() && isValidDate(this->dateOfBirth);
    }

    bool matches(const Identity& other) const {
        return this->name.matches(other.name)
            && this->dateOfBirth == other.dateOfBirth;
    }

    bool matchesName(const Name& otherName) const {
        return this->name.matches(otherName);
    }

    bool isLessThan(const Identity& other) const {
        if (!this->name.matches(other.name)) {
            return this->name.isLessThan(other.name);
        }

        return dateKey(this->dateOfBirth) < dateKey(other.dateOfBirth);
    }

    string toCSV() const {
        return this->name.toCSV() + "," + this->dateOfBirth;
    }

    string toString() const {
        return this->name.toString() + ", " + this->dateOfBirth;
    }
};

class Observation {
private:
    time_t observationTime;
    string tag;

public:
    Observation(time_t observationTime, const string& tag)
        : observationTime(observationTime), tag(toLowerCase(trim(tag))) {
    }

    virtual ~Observation() {
    }

    time_t getTime() const {
        return this->observationTime;
    }

    string getTag() const {
        return this->tag;
    }

    bool matches(const Observation& other) const {
        return this->observationTime == other.observationTime
            && equalsIgnoreCase(this->tag, other.tag)
            && this->dataKey() == other.dataKey();
    }

    string toCSV() const {
        return to_string(this->observationTime) + "," + this->tag + "," + this->dataCSV();
    }

    string formattedTime() const {
        return formatObservationTime(this->observationTime);
    }

    virtual string dataKey() const = 0;
    virtual string dataCSV() const = 0;
    virtual string toString() const = 0;
};

class HeartRate : public Observation {
private:
    int heartRate;

public:
    HeartRate(time_t observationTime, int heartRate)
        : Observation(observationTime, "hr"), heartRate(heartRate) {
    }

    string dataKey() const override {
        return to_string(this->heartRate);
    }

    string dataCSV() const override {
        return to_string(this->heartRate);
    }

    string toString() const override {
        return formattedTime() + "  Heart Rate: " + to_string(this->heartRate) + " bpm";
    }
};

class BloodPressure : public Observation {
private:
    int systolic;
    int diastolic;

public:
    BloodPressure(time_t observationTime, int systolic, int diastolic)
        : Observation(observationTime, "bp"), systolic(systolic), diastolic(diastolic) {
    }

    string dataKey() const override {
        return to_string(this->systolic) + "/" + to_string(this->diastolic);
    }

    string dataCSV() const override {
        return to_string(this->systolic) + "," + to_string(this->diastolic);
    }

    string toString() const override {
        return formattedTime() + "  Blood Pressure: "
            + to_string(this->systolic) + "/" + to_string(this->diastolic) + " mmHg";
    }
};

class Temperature : public Observation {
private:
    double fahrenheit;

public:
    Temperature(time_t observationTime, double fahrenheit)
        : Observation(observationTime, "temp"), fahrenheit(fahrenheit) {
    }

    string dataKey() const override {
        return formatDouble(this->fahrenheit, 1);
    }

    string dataCSV() const override {
        return formatDouble(this->fahrenheit, 1);
    }

    string toString() const override {
        return formattedTime() + "  Temperature: " + formatDouble(this->fahrenheit, 1) + " F";
    }
};


class Weight : public Observation {
private:
    double pounds;

public:
    Weight(time_t observationTime, double pounds)
        : Observation(observationTime, "wt"), pounds(pounds) {
    }

    string dataKey() const override {
        return formatDouble(this->pounds, 1);
    }

    string dataCSV() const override {
        return formatDouble(this->pounds, 1);
    }

    string toString() const override {
        return formattedTime() + "  Weight: " + formatDouble(this->pounds, 1) + " lbs";
    }
};

bool isSupportedObservationTag(const string& tag) {
    string lowercaseTag = toLowerCase(trim(tag));
    return lowercaseTag == "hr"
        || lowercaseTag == "bp"
        || lowercaseTag == "temp"
        || lowercaseTag == "wt"
        || lowercaseTag == "all";
}

bool tagIsRequested(const string& tag, const vector<string>& requestedTags) {
    for (const string& requestedTag : requestedTags) {
        string lowercaseRequestedTag = toLowerCase(trim(requestedTag));

        if (lowercaseRequestedTag == "all" || lowercaseRequestedTag == toLowerCase(tag)) {
            return true;
        }
    }

    return false;
}

bool isObservationQuery(const vector<string>& tokens) {
    if (tokens.empty()) {
        return false;
    }

    for (const string& token : tokens) {
        if (!isSupportedObservationTag(token)) {
            return false;
        }
    }

    return true;
}

Observation* makeObservation(time_t observationTime, const string& tag, const vector<string>& dataFields) {
    string lowercaseTag = toLowerCase(trim(tag));

    if (lowercaseTag == "hr") {
        if (dataFields.size() < 1) {
            return nullptr;
        }

        int heartRate = 0;

        if (!parseInteger(dataFields[0], heartRate)) {
            return nullptr;
        }

        return new HeartRate(observationTime, heartRate);
    }

    if (lowercaseTag == "bp") {
        if (dataFields.size() < 2) {
            return nullptr;
        }

        int systolic = 0;
        int diastolic = 0;

        if (!parseInteger(dataFields[0], systolic) || !parseInteger(dataFields[1], diastolic)) {
            return nullptr;
        }

        return new BloodPressure(observationTime, systolic, diastolic);
    }

    if (lowercaseTag == "temp") {
        if (dataFields.size() < 1) {
            return nullptr;
        }

        double temperature = 0.0;

        if (!parseDouble(dataFields[0], temperature)) {
            return nullptr;
        }

        return new Temperature(observationTime, temperature);
    }

    if (lowercaseTag == "wt") {
        if (dataFields.size() < 1) {
            return nullptr;
        }

        double weight = 0.0;

        if (!parseDouble(dataFields[0], weight)) {
            return nullptr;
        }

        return new Weight(observationTime, weight);
    }

    return nullptr;
}

class ObservationList {
private:
    vector<Observation*> observations;

public:
    ObservationList() {
    }

    ObservationList(const ObservationList& other) = delete;
    ObservationList& operator=(const ObservationList& other) = delete;

    ~ObservationList() {
        for (Observation* observation : this->observations) {
            delete observation;
        }
    }

    bool add(Observation* observation) {
        if (observation == nullptr) {
            return false;
        }

        if (find(*observation) != nullptr) {
            delete observation;
            return false;
        }

        this->observations.push_back(observation);
        return true;
    }

    Observation* find(const Observation& observation) const {
        for (Observation* currentObservation : this->observations) {
            if (currentObservation->matches(observation)) {
                return currentObservation;
            }
        }

        return nullptr;
    }

    int printByTags(const vector<string>& requestedTags) const {
        int outputCount = 0;

        for (const Observation* observation : this->observations) {
            if (tagIsRequested(observation->getTag(), requestedTags)) {
                cout << observation->toString() << "\n";
                outputCount++;
            }
        }

        return outputCount;
    }

    int getObservationCount() const {
        return static_cast<int>(this->observations.size());
    }
};

class Patient {
private:
    Identity identity;
    ObservationList observationList;

public:
    Patient(const Identity& identity)
        : identity(identity) {
    }

    Patient(const Patient& other) = delete;
    Patient& operator=(const Patient& other) = delete;

    Identity getIdentity() const {
        return this->identity;
    }

    bool matches(const Identity& other) const {
        return this->identity.matches(other);
    }

    bool matchesName(const Name& name) const {
        return this->identity.matchesName(name);
    }

    void addObservation(Observation* observation) {
        this->observationList.add(observation);
    }

    int printObservations(const vector<string>& requestedTags) const {
        return this->observationList.printByTags(requestedTags);
    }

    string toCSV() const {
        return this->identity.toCSV();
    }

    string toString() const {
        return this->identity.toString();
    }
};

class PatientList {
private:
    vector<Patient*> patients;

public:
    PatientList() {
    }

    PatientList(const PatientList& other) = delete;
    PatientList& operator=(const PatientList& other) = delete;

    ~PatientList() {
        for (Patient* patient : this->patients) {
            delete patient;
        }
    }

    int getPatientCount() const {
        return static_cast<int>(this->patients.size());
    }

    bool add(Patient* patient) {
        if (patient == nullptr) {
            return false;
        }

        if (findPatient(patient->getIdentity()) != nullptr) {
            delete patient;
            return false;
        }

        auto insertPosition = this->patients.begin();

        while (insertPosition != this->patients.end()
            && (*insertPosition)->getIdentity().isLessThan(patient->getIdentity())) {
            insertPosition++;
        }

        this->patients.insert(insertPosition, patient);
        return true;
    }

    bool addIdentity(const Identity& identity) {
        if (!identity.isValid()) {
            return false;
        }

        return add(new Patient(identity));
    }

    Patient* findPatient(const Identity& identity) const {
        for (Patient* patient : this->patients) {
            if (patient->matches(identity)) {
                return patient;
            }
        }

        return nullptr;
    }

    vector<Patient*> findPatients(const Name& name) const {
        vector<Patient*> matches;

        for (Patient* patient : this->patients) {
            if (patient->matchesName(name)) {
                matches.push_back(patient);
            }
        }

        return matches;
    }

    bool importPatients(const string& filename) {
        ifstream inputFile(filename);

        if (!inputFile) {
            return false;
        }

        string line;

        while (getline(inputFile, line)) {
            if (trim(line).empty()) {
                continue;
            }

            vector<string> tokens = splitCSVLine(line);

            if (tokens.size() < 3) {
                continue;
            }

            Identity identity(tokens[0], tokens[1], tokens[2]);
            addIdentity(identity);
        }

        return true;
    }

    bool importObservations(const string& filename) {
        ifstream inputFile(filename);

        if (!inputFile) {
            return false;
        }

        string line;

        while (getline(inputFile, line)) {
            if (trim(line).empty()) {
                continue;
            }

            vector<string> tokens = splitCSVLine(line);

            if (tokens.size() < 6) {
                continue;
            }

            Identity identity(tokens[0], tokens[1], tokens[2]);
            Patient* patient = findPatient(identity);

            if (patient == nullptr) {
                continue;
            }

            time_t observationTime = 0;

            if (!parseTimeValue(tokens[3], observationTime)) {
                continue;
            }

            string tag = tokens[4];
            vector<string> dataFields;

            for (size_t index = 5; index < tokens.size(); index++) {
                dataFields.push_back(tokens[index]);
            }

            Observation* observation = makeObservation(observationTime, tag, dataFields);
            patient->addObservation(observation);
        }

        return true;
    }

    void printAllPatients() const {
        for (const Patient* patient : this->patients) {
            cout << patient->toString() << "\n";
        }
    }
};

void printInstructions() {
    cout << "\nCommands:\n";
    cout << "  Last,First                 List patients matching that name\n";
    cout << "  Last,First,MM-DD-YYYY      Select one patient\n";
    cout << "  hr                         Print selected patient's heart-rate observations\n";
    cout << "  bp                         Print selected patient's blood-pressure observations\n";
    cout << "  temp                       Print selected patient's temperature observations\n";
    cout << "  wt                         Print selected patient's weight observations\n";
    cout << "  hr,bp,temp,wt or all        Print multiple observation types\n";
    cout << "  patients                   Print all patients\n";
    cout << "  help                       Show this help message\n";
    cout << "  quit                       Exit\n\n";
}

void handlePatientNameQuery(const PatientList& patientList, const vector<string>& tokens) {
    Name name(tokens[0], tokens[1]);
    vector<Patient*> matches = patientList.findPatients(name);

    if (matches.empty()) {
        cout << "No patients match " << name.toString() << ".\n";
        return;
    }

    for (const Patient* patient : matches) {
        cout << patient->toString() << "\n";
    }
}

void handlePatientSelectionQuery(const PatientList& patientList, const vector<string>& tokens, Patient*& currentPatient) {
    Identity identity(tokens[0], tokens[1], tokens[2]);

    if (!identity.isValid()) {
        cout << "Dates should use MM-DD-YYYY.\n";
        return;
    }

    currentPatient = patientList.findPatient(identity);

    if (currentPatient == nullptr) {
        cout << "No patient found for " << identity.toString() << ".\n";
        return;
    }

    cout << "Selected patient: " << currentPatient->toString() << "\n";
}

void handleObservationQuery(const vector<string>& tokens, const Patient* currentPatient) {
    if (currentPatient == nullptr) {
        cout << "Select a patient first using Last,First,MM-DD-YYYY.\n";
        return;
    }

    int observationCount = currentPatient->printObservations(tokens);

    if (observationCount == 0) {
        cout << "No matching observations found for " << currentPatient->toString() << ".\n";
    }
}

void runInteractiveSession(PatientList& patientList) {
    Patient* currentPatient = nullptr;
    string line;

    printInstructions();

    while (true) {
        cout << "> ";

        if (!getline(cin, line)) {
            cout << "\n";
            break;
        }

        line = trim(line);

        if (line.empty()) {
            continue;
        }

        string lowercaseLine = toLowerCase(line);

        if (lowercaseLine == "quit" || lowercaseLine == "exit") {
            break;
        }

        if (lowercaseLine == "help") {
            printInstructions();
            continue;
        }

        if (lowercaseLine == "patients") {
            patientList.printAllPatients();
            continue;
        }

        vector<string> tokens = splitQueryTokens(line);

        if (isObservationQuery(tokens)) {
            handleObservationQuery(tokens, currentPatient);
            continue;
        }

        vector<string> csvTokens = splitCSVLine(line);

        if (csvTokens.size() == 2) {
            handlePatientNameQuery(patientList, csvTokens);
            continue;
        }

        if (csvTokens.size() == 3) {
            handlePatientSelectionQuery(patientList, csvTokens, currentPatient);
            continue;
        }

        cout << "Invalid Input: Try help.\n";
    }
}

int main(int argc, char* argv[]) {
    string patientFilename = "patients.csv";
    string observationFilename = "observations.csv";

    if (argc >= 2) {
        patientFilename = argv[1];
    }

    if (argc >= 3) {
        observationFilename = argv[2];
    }

    PatientList patientList;

    if (patientList.importPatients(patientFilename)) {
        cout << "Loaded " << patientList.getPatientCount() << " patients from " << patientFilename << ".\n";
    } else {
        cout << "Could not open patient file: " << patientFilename << "\n";
    }

    if (patientList.importObservations(observationFilename)) {
        cout << "Loaded observations from " << observationFilename << ".\n";
    } else {
        cout << "Could not open observation file: " << observationFilename << "\n";
    }

    runInteractiveSession(patientList);
    return 0;
}
