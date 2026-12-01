#pragma once
#include <iostream>
#include <string>
#include "Module.h"
#include <fstream>
#include <cstring>

using namespace std;

// Course: composed of Modules (they are created and destroyed with the course),
// associated with Students (a roster of names) and aggregated with an
// Instructor (stored by name; the instructor exists independently).
class Course {
private:
    string courseTitle;
    string courseCode;
    string description;
    Module* modules;
    int moduleCount;
    string* enrolledStudents;
    int studentCount;
    string instructorID;
    
public:
    //constructors
    Course();
    Course(string ttl, string code, string descrip, int modulecount, int stdcount, string instructorid, Module* modulestr);
    ~Course();
    Course(const Course& other);

    void addModule(const Module& module);
    bool enrollStudent(const string& studentID);
    bool removeStudent(const string& studentID);
    void assignInstructor(const string& instructorID);
    void displayCourseDetails() const;
    //Setters
    void setCourseTitle(const string& title);
    void setCourseCode(const string& code);
    void setCourseDescription(const string& desc);
    void setInstructorID(const string& id);
    void setStudentCount(int count);
    void setModuleCount(int count);
    void getStudents() const;
    void getModules() const;
    // Getters
    string getCourseTitle() const;
    string getCourseCode() const;
    string getCourseDescription() const;
    string getInstructorID() const;
    int getStudentCount() const;
    int getModuleCount() const;


    // Overloaded Operators
    Course& operator+(const string& studentID);   // course + "Name" enrolls a student
    Course& operator-(const string& studentID);   // course - "Name" removes a student
    bool operator==(const Course& other) const;
    Course& operator=(const Course& other);        // deep copy of modules and roster
    friend ostream& operator<<(ostream& out, const Course& other);
    friend istream& operator>>(istream& is, Course& course) {
        cout << "Enter Course Title: ";
        getline(is, course.courseTitle);

        cout << "Enter Course Code: ";
        getline(is, course.courseCode);

        cout << "Enter Description: ";
        getline(is, course.description);

        cout << "Enter Instructor ID: ";
        getline(is, course.instructorID);

        cout << "Enter Number of Modules: ";
        is >> course.moduleCount;
        is.ignore();
        if (course.moduleCount < 0) course.moduleCount = 0;

        delete[] course.modules;
        course.modules = (course.moduleCount > 0) ? new Module[course.moduleCount] : nullptr;
        for (int i = 0; i < course.moduleCount; i++) {
            cout << "Enter Module " << i + 1 << ": ";
            string moduleName;
            getline(is, moduleName);
            course.modules[i] = Module(moduleName , "01"); // Assuming Module has a string constructor
        }

        cout << "Enter Number of Students: ";
        is >> course.studentCount;
        is.ignore();
        if (course.studentCount < 0) course.studentCount = 0;

        delete[] course.enrolledStudents;
        course.enrolledStudents = (course.studentCount > 0) ? new string[course.studentCount] : nullptr;
        for (int i = 0; i < course.studentCount; i++) {
            cout << "Enter Student ID " << i + 1 << ": ";
            getline(is, course.enrolledStudents[i]);
        }

        return is;
    }
    
};