// Course Management System: a console app for an online learning platform.
// Admins manage courses and instructors, instructors set assignments and issue
// certificates, and students enroll, submit work, take quizzes and collaborate
// in study groups.
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

#include "Admin.h"
#include "Assessment.h"
#include "Assignment.h"
#include "Certificate.h"
#include "Course.h"
#include "Group.h"
#include "Instructor.h"
#include "Notification.h"
#include "Paths.h"
#include "Student.h"

using namespace std;

// ── Input helpers ─────────────────────────────────────────────────────────────
// Every prompt goes through these, so letters typed where a number is expected
// can't send a menu into an endless loop, and end of input exits cleanly.

// Reads a whole line (names, titles and messages may contain spaces)
static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin >> ws, line)) return "";
    return line;
}

// Reads a number; returns -1 at end of input
static int readChoice(const string& prompt) {
    while (true) {
        cout << prompt;
        int value;
        if (cin >> value) return value;
        if (cin.eof()) return -1;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
    }
}

static bool equalsIgnoreCase(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    return true;
}

// ── Login ─────────────────────────────────────────────────────────────────────
// Each accounts file has one "email password" pair per line ('#' starts a
// comment). The email and password must be on the same line. Returns the email
// on success, or "" if the details don't match.
static string login(const string& accountsFile, const string& role) {
    const string email = readLine(role + " email: ");
    const string password = readLine("Password: ");
    ifstream file(accountsFile);
    if (!file) {
        cout << "Cannot open " << accountsFile << ". Run the program from the project folder.\n";
        return "";
    }
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream fields(line);
        string fileEmail, filePassword;
        fields >> fileEmail >> filePassword;
        if (equalsIgnoreCase(fileEmail, email) && filePassword == password) return fileEmail;
    }
    cout << "Wrong email or password.\n";
    return "";
}

// ── Lookups ───────────────────────────────────────────────────────────────────
static int findCourse(const Course* courses, int count, const string& code) {
    for (int i = 0; i < count; i++)
        if (equalsIgnoreCase(courses[i].getCourseCode(), code)) return i;
    return -1;
}

static int findStudentByName(const Student* students, int count, const string& name) {
    for (int i = 0; i < count; i++)
        if (equalsIgnoreCase(students[i].getName(), name)) return i;
    return -1;
}

template <typename T>
static int findByEmail(const T* people, int count, const string& email) {
    for (int i = 0; i < count; i++)
        if (equalsIgnoreCase(people[i].getEmail(), email)) return i;
    return -1;
}

static int findInstructorByName(const Instructor* instructors, int count, const string& name) {
    for (int i = 0; i < count; i++)
        if (equalsIgnoreCase(instructors[i].getInstructorName(), name)) return i;
    return -1;
}

static int findGroup(Group* const* groups, int count, int groupID) {
    for (int i = 0; i < count; i++)
        if (groups[i]->getGroupID() == groupID) return i;
    return -1;
}

static void listCourses(const Course* courses, int count) {
    if (count == 0) {
        cout << "There are no courses yet.\n";
        return;
    }
    cout << "Courses:\n";
    for (int i = 0; i < count; i++) {
        cout << "  " << courses[i].getCourseCode() << "  " << courses[i].getCourseTitle()
             << "  (instructor: " << courses[i].getInstructorID() << ", "
             << courses[i].getStudentCount() << " enrolled)\n";
    }
}

static void listStudentNames(const Student* students, int count) {
    cout << "Students:";
    for (int i = 0; i < count; i++)
        cout << (i ? ", " : " ") << students[i].getName();
    cout << "\n";
}

// ── Admin ─────────────────────────────────────────────────────────────────────
static void adminMenu(Admin& admin, Course*& courses, int& courseCount, Instructor* instructors, int instructorCount,
                      Student* students, int studentCount) {
    cout << "\nWelcome, " << admin.getName() << ".\n";
    while (true) {
        cout << "\n--- Admin Operations ---\n"
                "1. Add course\n"
                "2. Remove course\n"
                "3. Assign instructor\n"
                "4. Generate report\n"
                "5. Issue certificate\n"
                "6. Send notification\n"
                "7. Courses two students share (&)\n"
                "8. All courses of two students (|)\n"
                "9. List all courses\n"
                "10. List all users (polymorphism)\n"
                "0. Log out\n";
        const int choice = readChoice("Enter your choice: ");
        if (choice <= 0) return;

        switch (choice) {
        case 1: {
            const string title = readLine("Course title: ");
            const string code = readLine("Course code: ");
            if (findCourse(courses, courseCount, code) >= 0) {
                cout << "A course with code " << code << " already exists.\n";
                break;
            }
            const string description = readLine("Description: ");
            Course* grown = new Course[courseCount + 1];
            for (int i = 0; i < courseCount; i++)
                grown[i] = courses[i];
            grown[courseCount].setCourseTitle(title);
            grown[courseCount].setCourseCode(code);
            grown[courseCount].setCourseDescription(description);
            grown[courseCount].setInstructorID("None");
            delete[] courses;
            courses = grown;
            courseCount++;
            admin.addCourse(title, code);
            break;
        }
        case 2: {
            listCourses(courses, courseCount);
            const string code = readLine("Code of the course to remove: ");
            const int index = findCourse(courses, courseCount, code);
            if (index < 0) {   // the original replaced the whole list with blank courses here
                cout << "No course with code " << code << ".\n";
                break;
            }
            Course* shrunk = (courseCount > 1) ? new Course[courseCount - 1] : nullptr;
            for (int i = 0, j = 0; i < courseCount; i++)
                if (i != index) shrunk[j++] = courses[i];
            delete[] courses;
            courses = shrunk;
            courseCount--;
            admin.removeCourse(code);
            break;
        }
        case 3: {
            listCourses(courses, courseCount);
            const string code = readLine("Course code: ");
            const int ci = findCourse(courses, courseCount, code);
            if (ci < 0) {
                cout << "No course with code " << code << ".\n";
                break;
            }
            if (courses[ci].getInstructorID() != "None" && courses[ci].getInstructorID() != "") {
                cout << code << " already has an instructor: " << courses[ci].getInstructorID() << ".\n";
                break;
            }
            cout << "Instructors:";
            for (int i = 0; i < instructorCount; i++)
                cout << (i ? ", " : " ") << instructors[i].getInstructorName();
            cout << "\n";
            const string name = readLine("Instructor name: ");
            const int ii = findInstructorByName(instructors, instructorCount, name);
            if (ii < 0) {
                cout << "No instructor named " << name << ".\n";
                break;
            }
            courses[ci].assignInstructor(instructors[ii].getInstructorName());
            instructors[ii].addAssignedCourse(courses[ci].getCourseCode());   // aggregation link
            admin.assignInstructor(courses[ci].getCourseCode(), instructors[ii].getInstructorName());
            break;
        }
        case 4:
            admin.generateReport(courses, courseCount, studentCount, instructorCount);
            break;
        case 5: {
            listStudentNames(students, studentCount);
            const string name = readLine("Student name: ");
            const int si = findStudentByName(students, studentCount, name);
            if (si < 0) {
                cout << "Student doesn't exist\n";
                break;
            }
            const string code = readLine("Course code: ");
            if (!students[si].isEnrolledIn(code)) {
                cout << students[si].getName() << " isn't enrolled in " << code << ".\n";
                break;
            }
            if (!students[si].checkCourseCompletedOrNot()) {
                cout << students[si].getName() << " hasn't completed " << code << " yet.\n";
                break;
            }
            students[si].Issuedcertificate(code);
            admin.manageCertificates(students[si].getName(), code);
            const int ci = findCourse(courses, courseCount, code);
            Certificate certificate("C-" + code + "-" + to_string(students[si].getStudentID()), paths::today(),
                                    ci >= 0 ? courses[ci].getCourseTitle() : code, students[si].getName());
            certificate.displayCertificateDetails();
            break;
        }
        case 6:
            admin.sendNotification(readLine("Message: "));
            break;
        case 7:
        case 8: {
            listStudentNames(students, studentCount);
            const int a = findStudentByName(students, studentCount, readLine("First student: "));
            const int b = findStudentByName(students, studentCount, readLine("Second student: "));
            if (a < 0 || b < 0) {
                cout << "Both students must exist.\n";
                break;
            }
            if (choice == 7)
                students[a] & students[b];   // intersection
            else
                students[a] | students[b];   // union
            break;
        }
        case 9:
            listCourses(courses, courseCount);
            break;
        case 10: {
            // Base-class pointers to different derived objects: each call runs
            // the derived class's own getRole() and displayInfo()
            const int total = instructorCount + studentCount;
            Person** everyone = new Person*[total];
            for (int i = 0; i < instructorCount; i++)
                everyone[i] = &instructors[i];
            for (int i = 0; i < studentCount; i++)
                everyone[instructorCount + i] = &students[i];
            for (int i = 0; i < total; i++)
                cout << "  " << everyone[i]->getRole() << ": " << everyone[i]->getName() << " <"
                     << everyone[i]->getEmail() << ">\n";
            delete[] everyone;
            break;
        }
        default:
            cout << "Invalid choice! Try again.\n";
            break;
        }
    }
}

// ── Instructor ────────────────────────────────────────────────────────────────
static void instructorMenu(Instructor& me, Assignment*& assignments, int& assignmentCount, Student* students,
                           int studentCount) {
    cout << "\nWelcome, " << me.getInstructorName() << ".\n";
    while (true) {
        cout << "\n--- Instructor Operations ---\n"
                "1. Create assignment\n"
                "2. Monitor a student's progress\n"
                "3. Issue certificate\n"
                "4. Send notification to students\n"
                "5. My profile and courses\n"
                "0. Log out\n";
        const int choice = readChoice("Enter your choice: ");
        if (choice <= 0) return;

        switch (choice) {
        case 1: {
            const string id = readLine("Assignment ID: ");
            if (me.createAssignment(assignments, assignmentCount, id)) {
                me + id;   // operator+ announces the new assignment
                cout << "Assignment Uploaded\n";
            }
            break;
        }
        case 2: {
            listStudentNames(students, studentCount);
            const int si = findStudentByName(students, studentCount, readLine("Student name: "));
            if (si < 0) {
                cout << "Student doesn't exist\n";
                break;
            }
            me.monitorStudentProgress(students[si]);
            break;
        }
        case 3: {
            listStudentNames(students, studentCount);
            const int si = findStudentByName(students, studentCount, readLine("Student name: "));
            if (si < 0) {
                cout << "Student doesn't exist\n";
                break;
            }
            const string code = readLine("Course code: ");
            if (!students[si].isEnrolledIn(code)) {
                cout << students[si].getName() << " isn't enrolled in " << code << ".\n";
                break;
            }
            if (!students[si].checkCourseCompletedOrNot()) {
                cout << students[si].getName() << " hasn't completed " << code << " yet.\n";
                break;
            }
            me.issueCertificate(students[si], code);
            break;
        }
        case 4:
            me.sendNotification(readLine("Message: "));
            break;
        case 5:
            me.displayInfo();
            break;
        default:
            cout << "Invalid choice! Try again.\n";
            break;
        }
    }
}

// ── Student ───────────────────────────────────────────────────────────────────
static void studentMenu(Student& me, Course* courses, int courseCount, Assignment* assignments, int assignmentCount,
                        Group**& groups, int& groupCount) {
    cout << "\nWelcome, " << me.getName() << ".\n";
    while (true) {
        cout << "\n--- Student Operations ---\n"
                "1. Enroll in a course\n"
                "2. Submit an assignment\n"
                "3. Take the OOP quiz\n"
                "4. My profile and progress\n"
                "5. My certificates\n"
                "6. Create a study group\n"
                "7. Join a study group\n"
                "8. View a study group\n"
                "9. Post to a group discussion\n"
                "0. Log out\n";
        const int choice = readChoice("Enter your choice: ");
        if (choice <= 0) return;   // the original quit the whole program here

        switch (choice) {
        case 1: {
            listCourses(courses, courseCount);
            const string code = readLine("Course code: ");
            const int ci = findCourse(courses, courseCount, code);
            if (ci < 0) {
                cout << "No course with code " << code << ".\n";
                break;
            }
            if (me.enrollInCourse(courses[ci].getCourseCode(), courses[ci]))
                cout << "Enrolled successfully" << endl;
            break;
        }
        case 2: {
            if (assignmentCount == 0) {
                cout << "No assignments have been set.\n";
                break;
            }
            for (int i = 0; i < assignmentCount; i++) {
                cout << "  ";
                assignments[i].displayAssignmentDetails();
            }
            const string id = readLine("Assignment ID: ");
            bool found = false;
            for (int i = 0; i < assignmentCount && !found; i++) {
                if (assignments[i].getAssignmentID() == id) {
                    assignments[i].submit(me.getName());
                    found = true;
                }
            }
            if (!found) cout << "No assignment " << id << ".\n";
            break;
        }
        case 3: {
            Assessment quiz("Q-OOP", "OOP basics quiz", 30);
            const int score = quiz.takeAssessment();
            ofstream file(paths::SUBMISSIONS, ios::app);
            if (file) file << paths::today() << "  " << me.getName() << " scored " << score << "/30 on the OOP quiz\n";
            break;
        }
        case 4:
            me.displayInfo();
            break;
        case 5:
            me.viewCertificates();
            break;
        case 6: {
            // Groups are held by pointer: growing the list only copies
            // pointers, so the one new Group takes the next ID
            Group** grown = new Group*[groupCount + 1];
            for (int i = 0; i < groupCount; i++)
                grown[i] = groups[i];
            grown[groupCount] = new Group();
            delete[] groups;
            groups = grown;
            Group& created = *groups[groupCount++];
            created + me.getName();   // operator+ adds the creator as the first member
            cout << "Created group " << created.getGroupID() << " with you as its first member.\n";
            break;
        }
        case 7:
        case 8:
        case 9: {
            if (groupCount == 0) {
                cout << "There are no study groups yet.\n";
                break;
            }
            cout << "Groups:";
            for (int i = 0; i < groupCount; i++)
                cout << " " << groups[i]->getGroupID() << " (" << groups[i]->getMemberCount() << " members)";
            cout << "\n";
            const int gi = findGroup(groups, groupCount, readChoice("Group ID: "));
            if (gi < 0) {
                cout << "No such group.\n";
                break;
            }
            Group& group = *groups[gi];
            if (choice == 7) {
                if (group.addMember(me.getName())) cout << "Successfully added to group " << group.getGroupID() << ".\n";
            } else if (choice == 8) {
                group.displayGroupMembers();
            } else if (!group.hasMember(me.getName())) {
                cout << "Join the group before posting in it.\n";
            } else {
                Group::handleDiscussions(group, me.getName(), readLine("Message: "));   // static member
            }
            break;
        }
        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }
    }
}

int main() {
    // CMS_SEED makes the simulated course completion repeatable (for testing)
    const char* seed = getenv("CMS_SEED");
    srand(seed ? (unsigned)atoi(seed) : (unsigned)time(nullptr));

    std::error_code ec;
    std::filesystem::create_directories(paths::OUTPUT_DIR, ec);

    // ── Sample data (all names and emails are made up) ───────────────────────
    Admin admin("A-001", "SystemOperation", "ComputerScience", "Hira Aslam", 1, "admin@example.com");

    int instructorCount = 5;
    Instructor* instructors = new Instructor[instructorCount];
    instructors[0] = Instructor("ComputerScience", 0, "Sara Khan", 800, "sara.khan@example.com");
    instructors[1] = Instructor("ComputerScience", 0, "Omar Farooq", 801, "omar.farooq@example.com");
    instructors[2] = Instructor("ElectricalEngineering", 0, "Nadia Hussain", 802, "nadia.hussain@example.com");
    instructors[3] = Instructor("Mathematics", 0, "Imran Qureshi", 803, "imran.qureshi@example.com");
    instructors[4] = Instructor("Humanities", 0, "Ayesha Siddiqui", 804, "ayesha.siddiqui@example.com");

    int studentCount = 6;
    Student* students = new Student[studentCount];
    students[0] = Student(3.2f, "01-09-2024", 0, 0, 0, 1001, "Ali Raza", "ali.raza@student.example.com", nullptr, nullptr);
    students[1] = Student(3.6f, "01-09-2024", 0, 0, 0, 1002, "Fatima Noor", "fatima.noor@student.example.com", nullptr, nullptr);
    students[2] = Student(2.9f, "01-09-2024", 0, 0, 0, 1003, "Hamza Tariq", "hamza.tariq@student.example.com", nullptr, nullptr);
    students[3] = Student(3.4f, "01-09-2024", 0, 0, 0, 1004, "Zainab Akhtar", "zainab.akhtar@student.example.com", nullptr, nullptr);
    students[4] = Student(3.1f, "01-09-2024", 0, 0, 0, 1005, "Usman Ghani", "usman.ghani@student.example.com", nullptr, nullptr);
    students[5] = Student(3.8f, "01-09-2024", 0, 0, 0, 1006, "Maryam Iqbal", "maryam.iqbal@student.example.com", nullptr, nullptr);

    // Course and Module show composition: modules are copied into the course
    Module oopModules[2] = {Module("Classes and Objects", "M1"), Module("Inheritance and Polymorphism", "M2")};
    string sections1[2] = {"Constructors and destructors", "Access specifiers"};
    string sections2[2] = {"Virtual functions", "Abstract classes"};
    oopModules[0].setContentSections(sections1, 2);
    oopModules[1].setContentSections(sections2, 2);

    int courseCount = 10;
    Course* courses = new Course[courseCount];
    courses[0] = Course("Multivariable Calculus", "MT1008", "Maths", 0, 0, "None", nullptr);
    courses[1] = Course("Computer Programming", "CS1003", "Basic computing", 0, 0, "None", nullptr);
    courses[2] = Course("Software Engineering", "SE1003", "Basic software engineering", 0, 0, "None", nullptr);
    courses[3] = Course("Digital Logic Design", "EE1003", "DLD", 0, 0, "None", nullptr);
    courses[4] = Course("Programming Fundamentals", "CS1002", "Basic programming", 0, 0, "None", nullptr);
    courses[5] = Course("Object Oriented Programming", "CS1004", "OOP", 2, 0, "None", oopModules);
    courses[6] = Course("English Writing", "BS1003", "Basic English", 0, 0, "None", nullptr);
    courses[7] = Course("Islamic Studies", "IS1005", "Basic Islamic studies", 0, 0, "None", nullptr);
    courses[8] = Course("Quran and Seerah", "IS1003", "Quran and Seerah", 0, 0, "None", nullptr);
    courses[9] = Course("Cloud Computing", "CS1008", "Advanced computing", 0, 0, "None", nullptr);

    int assignmentCount = 3;
    Assignment* assignments = new Assignment[assignmentCount];
    assignments[0] = Assignment("A1", "Classes and objects", 10, "15-09-2024");
    assignments[1] = Assignment("A2", "Operator overloading", 10, "29-09-2024");
    assignments[2] = Assignment("A3", "Inheritance hierarchy", 20, "13-10-2024");

    int groupCount = 1;
    Group** groups = new Group*[groupCount];
    groups[0] = new Group();
    *groups[0] + "Ali Raza" + "Fatima Noor";   // chained operator+

    // ── Main menu ─────────────────────────────────────────────────────────────
    cout << "=== Course Management System ===\n"
            "Demo accounts are listed in data/*.txt (for example admin@example.com / admin123).\n";
    while (true) {
        cout << "\n--- Main Menu ---\n"
                "1. Login as Admin\n"
                "2. Login as Instructor\n"
                "3. Login as Student\n"
                "0. Exit\n";
        const int choice = readChoice("Enter your choice: ");
        if (choice <= 0) break;

        if (choice == 1) {
            if (!login(paths::ADMINS, "Admin").empty())
                adminMenu(admin, courses, courseCount, instructors, instructorCount, students, studentCount);
        } else if (choice == 2) {
            const string email = login(paths::INSTRUCTORS, "Instructor");
            if (email.empty()) continue;
            const int index = findByEmail(instructors, instructorCount, email);
            if (index < 0)
                cout << "No instructor profile for " << email << ".\n";
            else
                instructorMenu(instructors[index], assignments, assignmentCount, students, studentCount);
        } else if (choice == 3) {
            const string email = login(paths::STUDENTS, "Student");
            if (email.empty()) continue;
            const int index = findByEmail(students, studentCount, email);
            if (index < 0)
                cout << "No student profile for " << email << ".\n";
            else
                studentMenu(students[index], courses, courseCount, assignments, assignmentCount, groups, groupCount);
        } else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    cout << "Exiting program...\n";
    delete[] instructors;
    delete[] students;
    delete[] courses;
    delete[] assignments;
    for (int i = 0; i < groupCount; i++)
        delete groups[i];
    delete[] groups;
    return 0;
}
