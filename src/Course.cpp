#include "Course.h"
#include "Paths.h"
#include <iostream>
#include <string>
#include <cstring>

using namespace std;

Course::Course()
    : courseTitle("MultivariableCalculus"), courseCode("MT1008"),
    description("Maths"), modules(nullptr), moduleCount(0),
    enrolledStudents(nullptr), studentCount(0), instructorID("None") {}

Course::~Course() {
    if (modules) delete[] modules;
    if (enrolledStudents) delete[] enrolledStudents;
}

// The roster starts empty (students join with enrollStudent()), so stdcount is
// only kept for the original signature.
Course::Course(string ttl, string code, string descrip, int modulecount, int stdcount, string instructorid, Module* modulestr) {
    (void)stdcount;
    courseTitle = ttl;
    courseCode = code;
    description = descrip;
    moduleCount = (modulestr != nullptr && modulecount > 0) ? modulecount : 0;
    studentCount = 0;
    instructorID = instructorid;

    modules = (moduleCount > 0) ? new Module[moduleCount] : nullptr;
    for (int i = 0; i < moduleCount; i++)
    {
        modules[i] = modulestr[i];
    }

    enrolledStudents = nullptr;
}


// Copy constructor: deep copy (members listed in declaration order)
Course::Course(const Course& other)
    : courseTitle(other.courseTitle), courseCode(other.courseCode),
    description(other.description), moduleCount(other.moduleCount),
    studentCount(other.studentCount), instructorID(other.instructorID) {
    modules = (moduleCount > 0) ? new Module[moduleCount] : nullptr;
    for (int i = 0; i < moduleCount; ++i) {
        modules[i] = other.modules[i];
    }

    enrolledStudents = (studentCount > 0) ? new string[studentCount] : nullptr;
    for (int i = 0; i < studentCount; ++i) {
        enrolledStudents[i] = other.enrolledStudents[i];
    }
}

void Course::setCourseTitle(const string& title) {
    courseTitle = title;
}

void Course::setCourseCode(const string& code) {
    courseCode.assign(code);
}

void Course::setCourseDescription(const string& desc) {
    description = desc;
}

void Course::setInstructorID(const string& id) {
    instructorID = id;
}

string Course::getCourseTitle() const {
    return courseTitle;
}

string Course::getCourseCode() const {
    return courseCode;
}

string Course::getCourseDescription() const {
    return description;
}

string Course::getInstructorID() const {
    return instructorID;
}

void Course::addModule(const Module& module) {
    Module* newModules = new Module[moduleCount + 1];

    for (int i = 0; i < moduleCount; i++) {
        *(newModules + i) = modules[i];
    }
    *(newModules + moduleCount) = module;

    delete[] modules;
    modules = newModules;
    ++moduleCount;

    cout << "Module added: ( " << module.getModuleTitle() << " )" << endl;
}

bool Course::enrollStudent(const string& studentID) {
    for (int i = 0; i < studentCount; i++) {
        if (enrolledStudents[i] == studentID) {
            cout << studentID << " is already enrolled in " << courseCode << ".\n";
            return false;
        }
    }
    string* newStudents = new string[studentCount + 1];
    if(studentCount>0)
    for (int i = 0; i < studentCount; i++) {
        *(newStudents + i) = enrolledStudents[i];
    }
    *(newStudents + studentCount) = studentID;

    delete[] enrolledStudents;
    enrolledStudents = newStudents;
    ++studentCount;

    cout << "Student enrolled: " << studentID << endl;
    return true;
}

bool Course::removeStudent(const string& studentID) {
    if (studentCount == 0) {   // the original allocated new string[-1] here
        cout << "Student " << studentID << " not found in course.\n";
        return false;
    }
    bool found = false;
    string* newStudents = (studentCount > 1) ? new string[studentCount - 1] : nullptr;
    int newIndex = 0;

    for (int i = 0; i < studentCount; i++) {
        if (enrolledStudents[i] == studentID) {
            found = true;
            continue;
        }
        if (newIndex < studentCount - 1) {
            *(newStudents + newIndex) = enrolledStudents[i];
            newIndex++;
        }
    }

    if (!found) {
        cout << "Student " << studentID << " not found in course.\n";
        delete[] newStudents;
        return false;
    }

    delete[] enrolledStudents;
    enrolledStudents = newStudents;
    --studentCount;

    cout << "Student removed: " << studentID << endl;
    return true;
}

void Course::assignInstructor(const string& instructorID) {
    this->instructorID = instructorID;
    cout << "Instructor assigned: " << instructorID << endl;
    ofstream file(paths::COURSE_LOG, std::ios::app);

    if (!file) {
        std::cout << "Failed to open " << paths::COURSE_LOG << " for writing." << std::endl;
        return;
    }

    file << paths::today() << "  Instructor " << instructorID << " assigned to " << courseCode
         << " (" << courseTitle << ")" << std::endl;
    file.close();
}

void Course::displayCourseDetails() const {
    cout << "Course Title: " << courseTitle << "\nCourse Code: " << courseCode
        << "\nDescription: " << description << "\nInstructor ID: " << instructorID
        << "\nModules (" << moduleCount << "):\n";

    for (int i = 0; i < moduleCount; i++) {
        cout << " - Module " << i + 1 << ": ";
        modules[i].displayModuleDetails();
    }

    cout << "\nEnrolled Students (" << studentCount << "):\n";
    for (int i = 0; i < studentCount; i++) {
        cout << " - " << enrolledStudents[i] << endl;
    }
}

// course + "Name": enrolls the student and returns the course itself, so calls
// can be chained (course + "A" + "B")
Course& Course::operator+(const string& studentID) {
    enrollStudent(studentID);
    return *this;
}

// course - "Name": removes the student from the roster
Course& Course::operator-(const string& studentID) {
    removeStudent(studentID);
    return *this;
}

bool Course::operator==(const Course& other) const {
    if (courseTitle != other.courseTitle || courseCode != other.courseCode ||
        description != other.description || instructorID != other.instructorID) {
        return false;
    }

    if (moduleCount != other.moduleCount || studentCount != other.studentCount) {
        return false;
    }

    for (int i = 0; i < moduleCount; i++) {
        if (!(modules[i] == other.modules[i])) {
            return false;
        }
    }

    for (int i = 0; i < studentCount; i++) {
        if (enrolledStudents[i] != other.enrolledStudents[i]) {
            return false;
        }
    }

    return true;
}

void Course::setStudentCount(int count) {
    if (count >= 0) { 
        studentCount = count;
    }
    else {
        cerr << "Error: Student count cannot be negative!" << endl;
    }
}

void Course::setModuleCount(int count) {
    if (count >= 0) { 
        moduleCount = count;
    }
    else {
        cerr << "Error: Module count cannot be negative!" << endl;
    }
}

int Course::getStudentCount() const {
    return studentCount;
}

int Course::getModuleCount() const {
    return moduleCount;
}

Course& Course::operator=(const Course& other) {
    if (this == &other) {
        return *this; 
    }

    if (modules) {
        delete[] modules;
    }
    if (enrolledStudents) {
        delete[] enrolledStudents;
    }

    courseTitle = other.courseTitle;
    courseCode = other.courseCode;
    description = other.description;
    instructorID = other.instructorID;

    moduleCount = other.moduleCount;
    if (moduleCount > 0) {
        modules = new Module[moduleCount];
        for (int i = 0; i < moduleCount; i++) {
            modules[i] = other.modules[i];
        }
    }
    else {
        modules = nullptr;
    }

    studentCount = other.studentCount;
    if (studentCount > 0) {
        enrolledStudents = new string[studentCount];
        for (int i = 0; i < studentCount; i++) {
            enrolledStudents[i] = other.enrolledStudents[i];
        }
    }
    else {
        enrolledStudents = nullptr;
    }

    return *this;
}

void Course::getStudents() const {
    if (studentCount == 0 || enrolledStudents == nullptr) {
        cout << "No students are enrolled in the course." << endl;
        return;
    }

    cout << "Enrolled Students:" << endl;
    for (int i = 0; i < studentCount; ++i) {
        cout << "- " << enrolledStudents[i] << endl;
    }
}

void Course::getModules() const {
    if (moduleCount == 0 || modules == nullptr) {
        cout << "No modules are assigned to the course." << endl;
        return;
    }

    cout << "Modules in the Course:" << endl;
    for (int i = 0; i < moduleCount; ++i) {
        cout << "- Module " << (i + 1) << ": " << modules[i].getModuleTitle() << endl;
    }
}

ostream& operator<<(std::ostream& out, const Course& other) {
    out << "Course name: " << other.getCourseTitle() << endl;
    out << "Course code: " << other.getCourseCode() << endl;
    out << "Description: " << other.getCourseDescription() << endl;
    out << "Instructor: " << other.getInstructorID() << endl;
    out << "Enrolled students: " << other.getStudentCount() << endl;
    return out;
}