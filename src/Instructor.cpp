#include "Instructor.h"
#include "Paths.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
using namespace std;

// Default Constructor
Instructor::Instructor() : Person() {
    department = "ComputerScience";
    assignedCourses = nullptr;
    courseCount = 0;
}

bool Instructor::compairstrings(const string src, const string dest) {
    int len1 = 0;
    int len2 = 0;
    while (src[len1] != '\0') {
        len1++;
    }
    while (dest[len2] != '\0') {
        len2++;
    }
    if (len1 != len2) {
        return false;
    }

    else {
        for (int i = 0; src[i] != '\0'; i++) {
            if (src[i] != dest[i]) {
                return false;
            }
        }
    }
    return true;
}

// Parameterized Constructor. Courses are linked later with addAssignedCourse()
// (when an admin assigns the instructor), so the list starts empty.
Instructor::Instructor(string dept, int course, string na, int id, string mail)
    : Person(na, id, mail) {
    (void)course;
    department = dept;
    courseCount = 0;
    assignedCourses = nullptr;
}

// Copy constructor: duplicates the assigned-courses array
Instructor::Instructor(const Instructor& other)
    : Person(other), department(other.department),
      assignedCourses(other.courseCount > 0 ? new string[other.courseCount] : nullptr),
      courseCount(other.courseCount) {
    for (int i = 0; i < courseCount; ++i) {
        assignedCourses[i] = other.assignedCourses[i];
    }
}

Instructor::~Instructor() {
    delete[] assignedCourses;
}

string Instructor::getInstructorName() const
{
    return getName();
}

string Instructor::getDepartment() const {
    return department;
}

void Instructor::addAssignedCourse(const string& courseCode) {
    string* grown = new string[courseCount + 1];
    for (int i = 0; i < courseCount; i++) {
        grown[i] = assignedCourses[i];
    }
    grown[courseCount] = courseCode;
    delete[] assignedCourses;
    assignedCourses = grown;
    courseCount++;
}

// Adds a new assignment to the shared list. The array is taken by reference so
// the caller sees the grown array (the original freed the caller's array and
// left it pointing at released memory).
bool Instructor::createAssignment(Assignment*& assigns, int& countofassignment, const string& assignmentID) {
    for (int i = 0; i < countofassignment; i++) {
        if (assigns[i].getAssignmentID() == assignmentID) {
            cout << "Assignment Already Exists\n";
            return false;
        }
    }

    // Ask for the details first, so nothing changes if input ends half-way
    int number = 0;
    cout << "Enter the assignment Max marks: ";
    while (!(cin >> number) || number <= 0) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a positive number: ";
    }
    string description;
    cout << "Enter the assignment description: ";
    if (!getline(cin >> ws, description)) return false;
    string dueDate;
    cout << "Enter the assignment due date (DD-MM-YYYY): ";
    if (!(cin >> dueDate)) return false;

    Assignment* newassigns = new Assignment[countofassignment + 1];
    for (int i = 0; i < countofassignment; i++)
    {
        newassigns[i] = assigns[i];
    }
    newassigns[countofassignment] = Assignment(assignmentID, description, number, dueDate);
    delete[] assigns;
    assigns = newassigns;
    countofassignment++;
    return true;
}

void Instructor::monitorStudentProgress(const Student& student) const {
    student.checkProgress();
}

int Instructor::getCourseCount() const {
    return courseCount;
}

void Instructor::issueCertificate(Student& student, const string& courseCode) {
    const int before = student.getCertificateCount();
    student.Issuedcertificate(courseCode);
    if (student.getCertificateCount() > before) {
        ofstream file(paths::NOTIFICATIONS, ios::app);
        if (file) {
            file << paths::today() << "  " << name << " issued a " << courseCode << " certificate to "
                 << student.getName() << "\n";
        }
    }
}

void Instructor::displayInfo() const {
    cout << "Instructor: " << getName() << " (ID " << getID() << ")\n";
    cout << "Email: " << getEmail() << "\n";
    cout << "Department: " << department << "\n";
    cout << "Assigned courses (" << courseCount << "):\n";
    if (courseCount == 0) {
        cout << "  none yet (an admin assigns courses)\n";
    }
    for (int i = 0; i < courseCount; i++) {
        cout << "  - " << assignedCourses[i] << "\n";
    }
}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::sendNotification(const string& message) {
    ofstream file(paths::NOTIFICATIONS, ios::app);

    if (!file) {
        cout << "Failed to open " << paths::NOTIFICATIONS << " for writing.\n";
        return;
    }
    file << paths::today() << "  From instructor " << name << ": " << message << "\n";
    cout << "Notification sent.\n";
}

string Instructor::operator()(const string& attributeName) const {
    if (attributeName == "Name") {
        return name;
    }
    if (attributeName == "Department") {
        return department;
    }
    if (attributeName == "Email") {
        return getEmail();
    }
    return "Invalid attribute!";
}

string* Instructor::operator()(const string& attributeName, int sigma) const {
    (void)sigma;   // only there to tell this overload apart from the one above
    if (attributeName == "AssignedCourses") {
        return assignedCourses;
    }
    cout << "In-valid";
    return nullptr;
}

string Instructor::operator[](int index) const {
    switch (index) {
        case 0: return name;
        case 1: return department;
        case 2: return email;
        default: return "Invalid";
    }
}

Instructor& Instructor::operator=(const Instructor& other) {
    if (this == &other) {
        return *this;
    }

    Person::operator=(other);
    department = other.department;

    delete[] assignedCourses;
    courseCount = other.courseCount;
    assignedCourses = (courseCount > 0) ? new string[courseCount] : nullptr;
    for (int i = 0; i < courseCount; ++i) {
        assignedCourses[i] = other.assignedCourses[i];
    }

    return *this;
}

bool Instructor::operator==(const Instructor& other) const {
    if (name != other.name || ID != other.ID || email != other.email || department != other.department || courseCount != other.courseCount) {
        return false;
    }
    for (int i = 0; i < courseCount; ++i) {
        if (assignedCourses[i] != other.assignedCourses[i]) {
            return false;
        }
    }
    return true;
}
