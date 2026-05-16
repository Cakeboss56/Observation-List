#ifndef IDENTITY_H
#define IDENTITY_H

#include <string>

using namespace std;

// Declarations
class Identity {
    private: string lastName;
    private: string firstName;
    private: string dateOfBirth;

    public: Identity(string lastName, string firstName, string dateOfBirth);

    public: string getLastName() const;
    public: string getFirstName() const;
    public: string getDateOfBirth() const;

    public: bool matches(const Identity& other) const;
    public: bool isLessThan(const Identity& other) const;
    public: string toString() const;

    private: static string toLowerCase(string text);
};
#endif