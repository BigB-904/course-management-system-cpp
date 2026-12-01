#include "Certificate.h"
#include <iostream>
using namespace std;


Certificate::Certificate(const string& id, const string& date, const string& course, const string& recipient)
    : certificateID(id), issueDate(date), courseTitle(course), recipient(recipient) {}

void Certificate::displayCertificateDetails() const {
    cout << "Certificate: " << certificateID << ", Course: " << courseTitle << ", Recipient: " << recipient << ", Issue Date: " << issueDate << endl;
}
