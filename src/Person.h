#pragma once
#include<iostream>
#include <string>
#include <cstring>

using namespace std;

// Abstract base class: the three pure virtual functions make it impossible to
// create a plain Person. Student and Instructor inherit it publicly, Admin
// privately (see each class).
class Person {
protected:
    string name;
    int ID;
    string email;

public:
    //constructors

    Person();
    Person(string na, int id, string mail);
    Person(const Person& other) = default;
    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;
    virtual void sendNotification(const string& message) = 0;
    //Getters And Setters
    string getName() const;
    void setName(const string& name);
    int getID() const;
    void setID(const int id);
    string getEmail() const;
    void setEmail(const string& email);

    //Operator overloading
    bool operator==(const Person& other) const;
    Person& operator=(const Person& other);

    virtual ~Person();
};

