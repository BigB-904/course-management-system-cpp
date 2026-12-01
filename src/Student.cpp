#include "Student.h"
#include "Paths.h"
#include <cstdlib>
#include <fstream>
#include <sstream>

using namespace std;

namespace {
// Grows a dynamic array by one element
void appendTo(string*& arr, int& count, const string& value) {
	string* grown = new string[count + 1];
	for (int i = 0; i < count; i++)
	{
		*(grown + i) = arr[i];
	}
	*(grown + count) = value;
	delete[] arr;
	arr = grown;
	count++;
}

void printList(const string& title, const string* items, int count) {
	cout << title << " (" << count << "):\n";
	if (count == 0)
		cout << "  none\n";
	for (int i = 0; i < count; i++)
		cout << "  - " << items[i] << "\n";
}

bool sameArray(const string* a, const string* b, int count) {
	for (int i = 0; i < count; i++)
		if (a[i] != b[i]) return false;
	return true;
}
}  // namespace

string* Student::copyArray(const string* src, int count) {
	if (src == nullptr || count <= 0) return nullptr;
	string* out = new string[count];
	for (int i = 0; i < count; i++)
		out[i] = src[i];
	return out;
}

bool Student::contains(const string* arr, int count, const string& value) {
	for (int i = 0; i < count; i++)
		if (arr[i] == value) return true;
	return false;
}

Student::Student()
	: Person(), GPA(0), enrollmentDate(""), completedCourses(nullptr), certificates(nullptr),
	  enrolledCourse(nullptr), courseCount(0), noOfCertificates(0), enrCourse(0), approve(false) {}

// The arrays passed in are copied, so the caller keeps ownership of its own.
// Enrolled courses always start empty: students enroll from the menu.
Student::Student(float gpa, string enrdate, int crscount, int noofcertificate, int enrcrs, int id, string nm, string e_mail, string* certs, string* compcrs)
	: Person(nm, id, e_mail), GPA(gpa), enrollmentDate(enrdate),
	  completedCourses(copyArray(compcrs, crscount)), certificates(copyArray(certs, noofcertificate)),
	  enrolledCourse(nullptr),
	  courseCount(completedCourses ? crscount : 0), noOfCertificates(certificates ? noofcertificate : 0),
	  enrCourse(0), approve(false)
{
	(void)enrcrs;
}

// Copy constructor: every array is duplicated, so two Students never share memory
Student::Student(const Student& other)
	: Person(other), GPA(other.GPA), enrollmentDate(other.enrollmentDate),
	  completedCourses(copyArray(other.completedCourses, other.courseCount)),
	  certificates(copyArray(other.certificates, other.noOfCertificates)),
	  enrolledCourse(copyArray(other.enrolledCourse, other.enrCourse)),
	  courseCount(other.courseCount), noOfCertificates(other.noOfCertificates),
	  enrCourse(other.enrCourse), approve(other.approve) {}

Student::~Student() {
	delete[] completedCourses;
	delete[] certificates;
	delete[] enrolledCourse;
}

string Student::getstudentName() const {
	return name;
}

bool Student::enrollInCourse(const string& courseCode, Course& crs) {
	if (contains(enrolledCourse, enrCourse, courseCode)) {
		cout << "You are already enrolled in " << courseCode << ".\n";
		return false;
	}
	crs.enrollStudent(getName());      // association: the course keeps its roster
	appendTo(enrolledCourse, enrCourse, courseCode);

	ofstream file(paths::COURSE_LOG, ios::app);
	if (!file) {
		cout << "Failed to open " << paths::COURSE_LOG << " for writing.\n";
		return true;
	}
	file << paths::today() << "  " << name << " enrolled in " << courseCode << "\n";
	return true;
}

void Student::checkProgress() const {
	cout << "Progress of " << name << ":\n";
	printList("Enrolled courses", enrolledCourse, enrCourse);
	printList("Completed courses", completedCourses, courseCount);
	printList("Certificates", certificates, noOfCertificates);
}

void Student::viewCertificates() const {
	printList("Certificates of " + name, certificates, noOfCertificates);
}

void Student::displayInfo() const {
	cout << "Student: " << name << " (ID " << ID << ")\n";
	cout << "Email: " << email << "\n";
	cout << "GPA: " << GPA << "\n";
	cout << "Enrolled since: " << enrollmentDate << "\n";
	printList("Enrolled courses", enrolledCourse, enrCourse);
	printList("Completed courses", completedCourses, courseCount);
	printList("Certificates", certificates, noOfCertificates);
}

string Student::getRole() const {
	return "Student";
}

void Student::sendNotification(const string& message) {
	ofstream file(paths::NOTIFICATIONS, ios::app);
	if (!file) {
		cout << "Failed to open " << paths::NOTIFICATIONS << " for writing.\n";
		return;
	}
	file << paths::today() << "  To student " << name << ": " << message << "\n";
}

float Student::getGPA() const {
	return GPA;
}

void Student::setGPA(float gpa) {
	GPA = gpa;
}

int Student::getStudentID() const {
	return ID;
}

string* Student::getEnrolledCourses() {
	return enrolledCourse;
}

int Student::getEnrollCourseCount() const {
	return enrCourse;
}

int Student::getCertificateCount() const {
	return noOfCertificates;
}

bool Student::isEnrolledIn(const string& courseCode) const {
	return contains(enrolledCourse, enrCourse, courseCode);
}

string Student::getEnrollmentDate() const {
	return enrollmentDate;
}

void Student::setEnrollmentDate(const string& newEnrollmentDate) {
	enrollmentDate = newEnrollmentDate;
}

int Student::getCourseCount() const {
	return courseCount;
}

string* Student::getCompletedCourses() const {
	return completedCourses;
}

string* Student::getCertificates() {
	return certificates;
}

void Student::setCompletedCourses(string* newCompletedCourses, int newCourseCount) {
	delete[] completedCourses;
	completedCourses = copyArray(newCompletedCourses, newCourseCount);
	courseCount = completedCourses ? newCourseCount : 0;
}

void Student::setCertificates(string* Certificate, int certificateCount) {
	delete[] certificates;   // the original deleted completedCourses here by mistake
	certificates = copyArray(Certificate, certificateCount);
	noOfCertificates = certificates ? certificateCount : 0;
}

bool Student::operator==(const Student& other) const {
	return name == other.name && ID == other.ID && email == other.email && GPA == other.GPA &&
	       enrollmentDate == other.enrollmentDate &&
	       courseCount == other.courseCount && sameArray(completedCourses, other.completedCourses, courseCount) &&
	       noOfCertificates == other.noOfCertificates && sameArray(certificates, other.certificates, noOfCertificates) &&
	       enrCourse == other.enrCourse && sameArray(enrolledCourse, other.enrolledCourse, enrCourse);
}

// Assignment operator: deep copy, safe for self-assignment (s = s)
Student& Student::operator=(const Student& other) {
	if (this == &other) {
		return *this;
	}
	Person::operator=(other);
	GPA = other.GPA;
	enrollmentDate = other.enrollmentDate;
	approve = other.approve;

	delete[] completedCourses;
	completedCourses = copyArray(other.completedCourses, other.courseCount);
	courseCount = other.courseCount;

	delete[] certificates;
	certificates = copyArray(other.certificates, other.noOfCertificates);
	noOfCertificates = other.noOfCertificates;

	delete[] enrolledCourse;
	enrolledCourse = copyArray(other.enrolledCourse, other.enrCourse);
	enrCourse = other.enrCourse;

	return *this;
}

// student("name"), student("email"), student("gpa"), student("enrollmentDate")
string Student::operator()(const string& attributeName) const {
	if (attributeName == "name") {
		return name;
	}
	if (attributeName == "email") {
		return email;
	}
	if (attributeName == "gpa") {
		ostringstream out;
		out << GPA;
		return out.str();
	}
	if (attributeName == "enrollmentDate") {
		return enrollmentDate;
	}
	return "Invalid attribute!";
}

// student("EnrolledCourses", 0), student("CompletedCourses", 0), student("Certificates", 0)
string* Student::operator()(const string& attributeName, int sigma) const {
	(void)sigma;   // only there to tell this overload apart from the one above
	if (attributeName == "EnrolledCourses") {
		return enrolledCourse;
	}
	else if (attributeName == "CompletedCourses") {
		return completedCourses;
	}
	else if (attributeName == "Certificates") {
		return certificates;
	}
	cout << "In-valid";
	return nullptr;
}

// student[0] name, student[1] GPA (as in the brief), student[2] email, student[3] enrollment date
string Student::operator[](int index) const {
	switch (index) {
		case 0: return name;
		case 1: return (*this)("gpa");
		case 2: return email;
		case 3: return enrollmentDate;
		default: return "Invalid";
	}
}

// Issues a certificate once the course has been marked complete by
// checkCourseCompletedOrNot(). The course also moves to the completed list.
void Student::Issuedcertificate(string cert) {
	if (!approve) {
		cout << "Course not completed\n";
		return;
	}
	approve = false;   // each completion check covers one certificate
	if (contains(certificates, noOfCertificates, cert)) {
		cout << name << " already has a certificate for " << cert << ".\n";
		return;
	}
	appendTo(certificates, noOfCertificates, cert);
	if (!contains(completedCourses, courseCount, cert))
		appendTo(completedCourses, courseCount, cert);
	cout << "Certificate for " << cert << " issued to " << name << ".\n";
}

// Simulates the course's final evaluation: the student passes half the time
bool Student::checkCourseCompletedOrNot() {
	bool randomValue = rand() % 2;
	if (randomValue)
	{
		approve = true;
	}
	return randomValue;
}

int Student::collectCourses(string*& out) const {
	out = new string[enrCourse + courseCount + 1];
	int n = 0;
	for (int i = 0; i < enrCourse; i++)
		if (!contains(out, n, enrolledCourse[i])) out[n++] = enrolledCourse[i];
	for (int i = 0; i < courseCount; i++)
		if (!contains(out, n, completedCourses[i])) out[n++] = completedCourses[i];
	return n;
}

istream& operator>>(istream& in, Student& student) {
	cout << "Enter GPA: ";
	in >> student.GPA;
	in.ignore();

	cout << "Enter enrollment date: ";
	getline(in, student.enrollmentDate);

	cout << "Enter number of completed courses: ";
	in >> student.courseCount;
	in.ignore();
	if (student.courseCount < 0) student.courseCount = 0;

	delete[] student.completedCourses;
	student.completedCourses = (student.courseCount > 0) ? new string[student.courseCount] : nullptr;
	cout << "Enter completed courses:\n";
	for (int i = 0; i < student.courseCount; ++i) {
		cout << "Course " << i + 1 << ": ";
		getline(in, student.completedCourses[i]);
	}

	cout << "Enter number of certificates: ";
	in >> student.noOfCertificates;
	in.ignore();
	if (student.noOfCertificates < 0) student.noOfCertificates = 0;

	delete[] student.certificates;
	student.certificates = (student.noOfCertificates > 0) ? new string[student.noOfCertificates] : nullptr;
	cout << "Enter certificates:\n";
	for (int i = 0; i < student.noOfCertificates; ++i) {
		cout << "Certificate " << i + 1 << ": ";
		getline(in, student.certificates[i]);
	}

	cout << "Enter number of enrolled courses: ";
	in >> student.enrCourse;
	in.ignore();
	if (student.enrCourse < 0) student.enrCourse = 0;

	delete[] student.enrolledCourse;
	student.enrolledCourse = (student.enrCourse > 0) ? new string[student.enrCourse] : nullptr;
	cout << "Enter enrolled courses:\n";
	for (int i = 0; i < student.enrCourse; ++i) {
		cout << "Course " << i + 1 << ": ";
		getline(in, student.enrolledCourse[i]);
	}

	cout << "Is student approved (1 for true, 0 for false)? ";
	in >> student.approve;

	return in;
}

ostream& operator<<(ostream& out, const Student& student) {
	out << "Student Information:\n";
	out << "Name: " << student.name << " (" << student.email << ")\n";
	out << "GPA: " << student.GPA << "\n";
	out << "Enrollment Date: " << student.enrollmentDate << "\n";
	out << "Completed Courses (" << student.courseCount << "): ";
	for (int i = 0; i < student.courseCount; ++i) {
		out << student.completedCourses[i];
		if (i < student.courseCount - 1) out << ", ";
	}
	out << "\nCertificates (" << student.noOfCertificates << "): ";
	for (int i = 0; i < student.noOfCertificates; ++i) {
		out << student.certificates[i];
		if (i < student.noOfCertificates - 1) out << ", ";
	}
	out << "\nEnrolled Courses (" << student.enrCourse << "): ";
	for (int i = 0; i < student.enrCourse; ++i) {
		out << student.enrolledCourse[i];
		if (i < student.enrCourse - 1) out << ", ";
	}
	out << "\nApproved: " << (student.approve ? "Yes" : "No") << "\n";
	return out;
}

// s1 & s2: intersection, the courses (enrolled or completed) both students share
void operator&(const Student& s1, const Student& s2) {
	string* a = nullptr;
	string* b = nullptr;
	const int na = s1.collectCourses(a);
	const int nb = s2.collectCourses(b);

	cout << "Courses shared by " << s1.name << " and " << s2.name << ":\n";
	bool found = false;
	for (int i = 0; i < na; ++i) {
		if (Student::contains(b, nb, a[i])) {
			cout << "- " << a[i] << "\n";
			found = true;
		}
	}
	if (!found) {
		cout << "No common courses found.\n";
	}
	delete[] a;
	delete[] b;
}

// s1 | s2: union, every course of either student, each listed once
void operator|(const Student& s1, const Student& s2) {
	string* a = nullptr;
	string* b = nullptr;
	const int na = s1.collectCourses(a);
	const int nb = s2.collectCourses(b);

	cout << "All courses of " << s1.name << " and " << s2.name << ":\n";
	for (int i = 0; i < na; ++i)
		cout << "- " << a[i] << "\n";
	for (int i = 0; i < nb; ++i)
		if (!Student::contains(a, na, b[i])) cout << "- " << b[i] << "\n";
	if (na + nb == 0)
		cout << "Neither student has any courses yet.\n";
	delete[] a;
	delete[] b;
}
