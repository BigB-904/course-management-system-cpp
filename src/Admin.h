#pragma once
#include "Person.h"
#include "Notification.h"
#include "Course.h"
#include <iostream>
using namespace std;

// Admin: PRIVATE inheritance from Person, as the brief specifies. Person's
// public members (setName(), getEmail(), ...) become private inside Admin, so
// code outside the class can only use what Admin itself chooses to expose.
// (It also means an Admin can't be handed out as a plain Person.)
class Admin : private Person {
private:
    string adminID;
    string privileges;
    string department;

public:
    //constructors
    Admin();
    Admin(const string& adminID, const string& privileges, const string& department, const string& name, const int& ID, const string& email);
    ~Admin();

    void addCourse(const string& courseTitle, const string& courseCode);
    void removeCourse(const string& courseCode);
    void assignInstructor(const string& courseCode, const string& instructorID);
    void generateReport(const Course* courses, int courseCount, int studentCount, int instructorCount) const;
    void manageCertificates(const string& studentID, const string& courseCode);
    //Getters and Setters
    void displayInfo() const override;
    string getRole() const override;
    void sendNotification(const string& message) override;
    using Person::getName;   // re-exposes just this one inherited function


    // Overloaded Operators
    bool operator==(const Admin& other) const;
    Admin& operator=(const Admin& other);
    string operator[](int index);
    string operator()(const string& attributeName) const;
    friend ostream& operator<<(ostream& os, const Admin& admin) {
        os << admin.adminID << endl
            << admin.privileges << endl
            << admin.department;
        return os;
    }
    friend istream& operator>>(istream& is, Admin& admin) {
        string id, priv, dept;

        cout << "Enter Admin ID: ";
        getline(is, id);

        cout << "Enter Privileges: ";
        getline(is, priv);

        cout << "Enter Department: ";
        getline(is, dept);

        admin.adminID = id;
        admin.privileges = priv;
        admin.department = dept;

        return is;
    }
};
