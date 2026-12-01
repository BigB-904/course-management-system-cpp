#include "Admin.h"
#include "Paths.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
using namespace std;

namespace {
void logCourseEvent(const string& line) {
    ofstream file(paths::COURSE_LOG, ios::app);
    if (file) {
        file << paths::today() << "  " << line << "\n";
    }
}
}  // namespace

Admin::Admin() : Person(), adminID(""), privileges(""), department("") {}

Admin::Admin(const string& adminID, const string& privileges, const string& department, const string& name, const int& ID, const string& email)
    : Person(name, ID, email), adminID(adminID), privileges(privileges), department(department) {}

Admin::~Admin() {}

void Admin::addCourse(const string& courseTitle, const string& courseCode) {
    cout << "Course added: " << courseTitle << " (" << courseCode << ")" << endl;
    logCourseEvent("Admin " + name + " added course " + courseCode + " (" + courseTitle + ")");
}

void Admin::removeCourse(const string& courseCode) {
    cout << "Course removed: " << courseCode << endl;
    logCourseEvent("Admin " + name + " removed course " + courseCode);
}

void Admin::assignInstructor(const string& courseCode, const string& instructorID) {
    cout << "Instructor " << instructorID << " assigned to course " << courseCode << endl;
}

// Prints a summary of every course and saves the same report to a file
void Admin::generateReport(const Course* courses, int courseCount, int studentCount, int instructorCount) const {
    ostringstream report;
    report << "System report, " << paths::today() << ", prepared by " << name << " (" << adminID << ")\n"
           << "Students: " << studentCount << "   Instructors: " << instructorCount << "   Courses: " << courseCount
           << "\n\n";
    report << left << setw(9) << "Code" << setw(30) << "Title" << setw(18) << "Instructor" << "Enrolled\n";
    report << string(64, '-') << "\n";
    for (int i = 0; i < courseCount; i++) {
        report << left << setw(9) << courses[i].getCourseCode() << setw(30) << courses[i].getCourseTitle()
               << setw(18) << courses[i].getInstructorID() << courses[i].getStudentCount() << "\n";
    }
    cout << report.str();

    ofstream file(paths::REPORT);
    if (!file) {
        cout << "Failed to open " << paths::REPORT << " for writing.\n";
        return;
    }
    file << report.str();
    cout << "Report saved to " << paths::REPORT << "\n";
}

void Admin::manageCertificates(const string& studentID, const string& courseCode) {
    cout << "Certificate recorded for " << studentID << " in course " << courseCode << endl;
    logCourseEvent("Admin " + name + " issued a " + courseCode + " certificate to " + studentID);
}

void Admin::displayInfo() const {
    cout << "Admin Info:" << endl;
    cout << "Name: " << name << "\nID: " << ID << "\nEmail: " << email
        << "\nAdmin ID: " << adminID << "\nPrivileges: " << privileges
        << "\nDepartment: " << department << endl;
}

string Admin::getRole() const {
    return "Admin";
}

// Creating a Notification saves it to the notifications file
void Admin::sendNotification(const string& message) {
    static int nextNotification = 1;   // shared by every call: numbers notifications N-1, N-2, ...
    cout << "Notification from Admin: " << message << endl;
    Notification n("N-" + to_string(nextNotification++), message, paths::today());
}

string Admin::operator[](int index) {
    if (index == 1)
    {
        return getName();
    }
    else if (index == 2) {
        return adminID;
    }
    else if (index == 3) {
        return department;
    }
    else {
        return "Invalid";
    }
}

string Admin::operator()(const string& attributeName) const {
    if (attributeName == "Department") {
        return department;
    }
    else if (attributeName == "Email")
    {
        return getEmail();
    }
    else if (attributeName == "ID")
    {
        return adminID;
    }
    else {
        return "Invalid attribute!";
    }
}

bool Admin::operator==(const Admin& other) const {
    return (adminID == other.adminID && privileges == other.privileges &&
        department == other.department && Person::operator==(other));
}

Admin& Admin::operator=(const Admin& other) {
    if (this == &other)
        return *this;

    Person::operator=(other);
    adminID = other.adminID;
    privileges = other.privileges;
    department = other.department;

    return *this;
}
