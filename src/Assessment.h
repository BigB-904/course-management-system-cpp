#pragma once
#include <iostream>
#include <string>
using namespace std;

class Assessment {
private:
    string assessmentID;
    string assessmentType;
    int totalMarks;
    int score = -1;   // -1 until the assessment has been taken

public:
    //constructors
    Assessment(const string& id, const string& type, int marks);
    int takeAssessment();   // a short multiple-choice quiz; returns the score
    void viewScore() const;
    void displayAssessmentDetails() const;
    string getAssessmentID() const;
    string getAssessmentType() const;
    int getTotalMarks() const;

    // Setters
    void setAssessmentID(const string& id);
    void setAssessmentType(const string& type);
    void setTotalMarks(int marks);
    //Operator Overloading
    bool operator==(const Assessment& other) const {
        return assessmentID == other.assessmentID && assessmentType == other.assessmentType &&
               totalMarks == other.totalMarks;
    }
    Assessment(const Assessment& other) {
        assessmentID = other.assessmentID;
        assessmentType = other.assessmentType;
        totalMarks = other.totalMarks;
        score = other.score;
    }
    friend ostream& operator<<(ostream& os, const Assessment& assessment) {
        os << "ID: " << assessment.assessmentID << endl
           << "Type: " << assessment.assessmentType << endl
           << "Total Marks: " << assessment.totalMarks << endl;
        return os;
    }
    friend istream& operator>>(istream& is, Assessment& assessment) {
        string id, type, marksStr;

        cout << "Enter Assessment ID: ";
        getline(is, id);

        cout << "Enter Assessment Type: ";
        getline(is, type);

        cout << "Enter Total Marks: ";
        getline(is, marksStr);
        int marks = 0;
        try {
            marks = stoi(marksStr);
        } catch (const exception&) {
            marks = 0;
        }

        assessment.setAssessmentID(id);
        assessment.setAssessmentType(type);
        assessment.setTotalMarks(marks);

        return is;
    }
};
