#pragma once
#include "Person.h"
#include "Student.h"
#include "Assignment.h"
#include <iostream>
#include <string>

using namespace std;

// Instructor: PUBLIC inheritance from Person, as the brief specifies.
// Aggregation with Course: the instructor keeps the codes of the courses
// assigned to them, but courses exist on their own.
class Instructor : public Person {
private:
    string department;
    string* assignedCourses;
    int courseCount;

public:
    //constructors
    Instructor();
    Instructor(string dept, int course, string na, int id, string mail);
    Instructor(const Instructor& other);   // deep copy
    ~Instructor();

    //Getters And Setters
    string getInstructorName() const;
    int getCourseCount() const;
    string getDepartment() const;
    void addAssignedCourse(const string& courseCode);
    string getRole() const override;
    void monitorStudentProgress(const Student& student) const;
    void issueCertificate(Student& student, const string& courseCode);
    bool createAssignment(Assignment*& assigns, int& countofassignment, const string& assignmentID);
    void displayInfo() const override;
    void sendNotification(const string& message) override;

    // Overloaded operators
    string operator[](int index) const;                                 // 0 name, 1 department, 2 email
    string operator()(const string& attributeName) const;               // "Name", "Department" or "Email"
    string* operator()(const string& attributeName, int sigma) const;   // "AssignedCourses"
    bool operator==(const Instructor& other) const;
    bool compairstrings(const string src, const string dest);
    Instructor& operator=(const Instructor& other);                    // deep copy
    void operator+(const string& assignmentID) {                         // announces a new assignment
        cout << "Assignment Made: " << assignmentID << endl;
    }

    // Output Operator
    friend ostream& operator<<(ostream& os, const Instructor& instructor) {
        os << "Instructor Name: " << instructor.getInstructorName() << endl
            << "Department: " << instructor.department << endl
            << "Course Count: " << instructor.courseCount << endl;
        for (int i = 0; i < instructor.courseCount; ++i) {
            os << "Assigned Course " << i + 1 << ": " << instructor.assignedCourses[i] << endl;
        }
        return os;
    }
    // Input Operator
    friend istream& operator>>(istream& is, Instructor& instructor) {
        string name, department, email;
        int id = 0, courseCount = 0;

        cout << "Enter Instructor Name: ";
        getline(is, name);

        cout << "Enter Department: ";
        getline(is, department);

        cout << "Enter ID: ";
        is >> id;
        is.ignore();

        cout << "Enter Email: ";
        getline(is, email);

        cout << "Enter Number of Courses: ";
        is >> courseCount;
        is.ignore();
        if (courseCount < 0) courseCount = 0;

        delete[] instructor.assignedCourses;
        instructor.assignedCourses = (courseCount > 0) ? new string[courseCount] : nullptr;
        instructor.courseCount = courseCount;

        for (int i = 0; i < courseCount; ++i) {
            cout << "Enter Course " << i + 1 << ": ";
            getline(is, instructor.assignedCourses[i]);
        }

        instructor.setName(name);
        instructor.setID(id);
        instructor.setEmail(email);
        instructor.department = department;

        return is;
    }
};
