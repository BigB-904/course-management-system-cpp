#pragma once
#include <iostream>
#include <string>
using namespace std;

class Certificate {
private:
    string certificateID;
    string issueDate;
    string courseTitle;
    string recipient;

public:
    //constructors
    Certificate(const std::string& id, const std::string& date, const std::string& course, const std::string& recipient);

    void displayCertificateDetails() const;
    string getCertificateID() const { return certificateID; }
    string getIssueDate() const { return issueDate; }
    string getCourseTitle() const { return courseTitle; }
    string getRecipient() const { return recipient; }

    // Setters
    void setCertificateID(const string& id) { certificateID = id; }
    void setIssueDate(const string& date) { issueDate = date; }
    void setCourseTitle(const string& course) { courseTitle = course; }
    void setRecipient(const string& rec) { recipient = rec; }
    //Operator Overloading
    bool operator==(const Certificate& other) const {
        if (certificateID != other.certificateID || issueDate != other.issueDate || courseTitle != other.courseTitle || recipient != other.recipient)
        {
            return false;
        }
        return true;
    }
    Certificate(const Certificate& other) {
        certificateID = other.certificateID;
        issueDate = other.issueDate;
        courseTitle = other.courseTitle;
        recipient = other.recipient;
    } 
    friend ostream& operator<<(ostream& os, const Certificate& cert) {
        os << cert.certificateID << endl
            << cert.issueDate << endl
            << cert.courseTitle << endl
            << cert.recipient;
        return os;
    }
    friend istream& operator>>(istream& is, Certificate& cert) {
        getline(is, cert.certificateID);
        getline(is, cert.issueDate);
        getline(is, cert.courseTitle);
        getline(is, cert.recipient);
        return is;
    }
};

