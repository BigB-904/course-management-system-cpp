#include "Assignment.h"
#include "Paths.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

Assignment::Assignment(const string& id, const string& desc, int maxScore, const string& dueDate)
    : assignmentID(id), description(desc), maxScore(maxScore), dueDate(dueDate) {}

void Assignment::displayAssignmentDetails() const {
    cout << "Assignment: " << assignmentID << ", Description: " << description
        << ", Max Score: " << maxScore << ", Due Date: " << dueDate << endl;
}

Assignment::Assignment() {
    assignmentID = "";
    description = "";
    maxScore = 0;
    dueDate = "";
}

void Assignment::setAssignmentID(string id) {
    assignmentID = id;   // (the original also overwrote the description here)
}

string Assignment::getDescription() {
    return description;
}
string Assignment::getDuDate() {
    return dueDate;
}
int Assignment::getMaxNumber() {
    return maxScore;
}

string& Assignment::getAssignmentID() {
    return assignmentID;
}

void Assignment::setDueDate(string dd) {
    dueDate = dd;
}
void Assignment::setDescripton(string d) {
    description = d;
}

void Assignment::setmaxScore(int max) {
    maxScore = max;
}

void Assignment::submit(const string& studentName) const {
    ofstream file(paths::SUBMISSIONS, ios::app);
    if (!file) {
        cout << "Failed to open " << paths::SUBMISSIONS << " for writing.\n";
        return;
    }
    file << paths::today() << "  " << studentName << " submitted assignment " << assignmentID
         << " (" << description << ", due " << dueDate << ")\n";
    cout << "Submitted " << assignmentID << " (" << description << ").\n";
}
