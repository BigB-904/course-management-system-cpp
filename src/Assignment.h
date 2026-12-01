#pragma once
#include <iostream>
#include <string>
#include <cstring>


using namespace std;

class Assignment {
private:
    string assignmentID;
    string description;
    int maxScore;
    string dueDate;

public:
    //constructors
    Assignment();

    Assignment(const string& id, const string& desc, int maxScore, const string& dueDate);
    //Getters and Setters
    string& getAssignmentID();
    string getDescription();
    string getDuDate();
    int getMaxNumber();
    void displayAssignmentDetails() const;
    void setmaxScore(int max);
    void setAssignmentID(string id);
    void setDueDate(string dd);
    void setDescripton(string d);
    //Overloaded Operators
    bool operator==(const Assignment& other) const {
        return assignmentID == other.assignmentID &&
            description == other.description &&
            maxScore == other.maxScore &&
            dueDate == other.dueDate;
    }
    friend ostream& operator<<(ostream& os, const Assignment& assignment) {
        os << "Assignment ID: " << assignment.assignmentID << endl
            << "Description: " << assignment.description << endl
            << "Max Score: " << assignment.maxScore << endl
            << "Due Date: " << assignment.dueDate;
        return os;
    }
    friend istream& operator>>(istream& is, Assignment& assignment) {
        string id, desc, dueDateStr;
        int maxScore;

        cout << "Enter Assignment ID: ";
        getline(is, id);

        cout << "Enter Description: ";
        getline(is, desc);

        cout << "Enter Max Score: ";
        is >> maxScore;
        is.ignore(); // Ignore newline character

        cout << "Enter Due Date: ";
        getline(is, dueDateStr);

        assignment.assignmentID = id;
        assignment.description = desc;
        assignment.maxScore = maxScore;
        assignment.dueDate = dueDateStr;

        return is;
    }
    Assignment(const Assignment& other) = default;
    Assignment& operator=(const Assignment& other)
    {
        this->assignmentID = other.assignmentID;
        this->description = other.description;
        this->maxScore = other.maxScore;
        this->dueDate = other.dueDate;

        return *this;
    }

    // Records a student's submission in the submissions file
    void submit(const string& studentName) const;
};



