#pragma once
#include <fstream>
#include <iostream>
using namespace std;
#include <string>

class Notification {
private:
    
    string notificationID;
    string message;
    string dateSent;

public:
    //constructors
    Notification(const string& id, const string& message, const string& date);
    string getNotification() { return message; }
    string getDate() { return dateSent; }
    string getNotificationID() { return notificationID; }
    void setNotification(string n) { message = n; }
    void setNotificationID(string n) { notificationID = n; }
    void setDate(string n) { dateSent = n; }
    void displayNotificationDetails() const;

    // Overloaded operators
    bool operator==(const Notification& other) const {
        return notificationID == other.notificationID &&
            message == other.message &&
            dateSent == other.dateSent;
    }

    Notification& operator=(const Notification& other) {
        if (this != &other) {
            notificationID = other.notificationID;
            message = other.message;
            dateSent = other.dateSent;
        }
        return *this;
    }

    friend ostream& operator<<(ostream& os, const Notification& notification) {
        os << "Notification ID: " << notification.notificationID << endl
            << "Message: " << notification.message << endl
            << "Date Sent: " << notification.dateSent;
        return os;
    }

    friend istream& operator>>(istream& is, Notification& notification) {
        string id, msg, date;

        cout << "Enter Notification ID: ";
        getline(is, id);

        cout << "Enter Message: ";
        getline(is, msg);

        cout << "Enter Date Sent: ";
        getline(is, date);

        notification.notificationID = id;
        notification.message = msg;
        notification.dateSent = date;

        return is;
    }
};
