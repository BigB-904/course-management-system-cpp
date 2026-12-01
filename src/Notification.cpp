#include "Notification.h"
#include "Paths.h"
#include <iostream>
using namespace std;

// Every notification is saved to the notifications file as it is created
Notification::Notification(const std::string& id, const std::string& message, const std::string& date)
    : notificationID(id), message(message), dateSent(date) {
    ofstream file(paths::NOTIFICATIONS, std::ios::app);

    if (!file) {
        std::cout << "Failed to open " << paths::NOTIFICATIONS << " for writing." << std::endl;
        return;
    }

    file << dateSent << "  [" << notificationID << "] System notification: " << message << std::endl;
    file.close();
}

void Notification::displayNotificationDetails() const {
    std::cout << "Notification: " << notificationID << ", Message: " << message << ", Date Sent: " << dateSent << std::endl;
}
