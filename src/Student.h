#pragma once
#include "Person.h"
#include "Course.h"
#include <iostream>
#include <string>

using namespace std;

// Student: PUBLIC inheritance from Person, as the brief specifies, so a
// Student can be used anywhere a Person is expected (runtime polymorphism
// through displayInfo(), getRole() and sendNotification()).
class Student : public Person {
private:
    float GPA;
    string enrollmentDate;
    string* completedCourses;   // dynamic arrays that grow as the student progresses
    string* certificates;
    string* enrolledCourse;
    int courseCount;            // number of completed courses
    int noOfCertificates;
    int enrCourse;              // number of enrolled courses
    bool approve;               // set by checkCourseCompletedOrNot(), used by Issuedcertificate()

    static string* copyArray(const string* src, int count);
    static bool contains(const string* arr, int count, const string& value);
    int collectCourses(string*& out) const;   // enrolled + completed, without duplicates

public:
    //constructors
    Student();
    Student(float gpa, string enrdate, int crscount, int noofcertificate, int enrcrs, int id, string nm, string e_mail, string* certs, string* compcrs);
    Student(const Student& other);   // deep copy
    ~Student();

    // Enrolls in a course and records it (also logged to a file)
    bool enrollInCourse(const string& courseCode, Course& crs);

    //Display Methods
    void checkProgress() const;
    void viewCertificates() const;
    void displayInfo() const override;
    string getRole() const override;
    void sendNotification(const string& message) override;

    // Getters and Setters
    float getGPA() const;
    void setGPA(float gpa);
    int getStudentID() const;
    string getstudentName() const;
    string getEnrollmentDate() const;
    string* getCompletedCourses() const;
    string* getCertificates();
    string* getEnrolledCourses();
    int getCourseCount() const;
    int getEnrollCourseCount() const;
    int getCertificateCount() const;
    bool isEnrolledIn(const string& courseCode) const;
    void Issuedcertificate(string cert);
    void setEnrollmentDate(const string& enrollmentDate);
    void setCompletedCourses(string* completedCourses, int courseCount);
    void setCertificates(string* Certificate, int certificateCount);
    bool checkCourseCompletedOrNot();

    // Overloaded Operators
    string operator[](int index) const;                                 // student[1] is the GPA, as in the brief
    string operator()(const string& attributeName) const;               // a field by name: student("gpa")
    string* operator()(const string& attributeName, int sigma) const;   // an array by name
    bool operator==(const Student& other) const;
    Student& operator=(const Student& other);                          // deep copy
    friend istream& operator>>(istream& in, Student& student);
    friend ostream& operator<<(ostream& out, const Student& student);
    friend void operator&(const Student& s1, const Student& s2);       // courses both students share
    friend void operator|(const Student& s1, const Student& s2);       // every course of either student
};
