#include "Person.h"
#include <iostream>
using namespace std;

Person::Person() {
    name = "";
    ID = 0;
    email = "";
}

Person::Person(string na, int id, string mail) {
    name = na;
    ID = id;
    email = mail;
}

bool Person::operator==(const Person& other) const {
    return (name == other.name && ID == other.ID && email == other.email);
}

Person& Person::operator=(const Person& other) {
    if (this == &other) {
        return *this;
    }

    name = other.name;
    ID = other.ID;
    email = other.email;

    return *this;
}

string Person::getName() const {
    return name;
}

void Person::setName(const string& newName) {
    name = newName;
}

int Person::getID() const {
    return ID;
}

void Person::setID(const int newID) {
    ID = newID;
}

string Person::getEmail() const {
    return email;
}

void Person::setEmail(const string& newEmail) {
    email = newEmail;
}

Person::~Person() {

}