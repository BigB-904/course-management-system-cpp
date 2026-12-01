#include "Group.h"
#include "Paths.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

// Static data members are defined once, outside the class
int Group::inc = 0;
int Group::liveGroups = 0;

Group::Group() {
	inc++;
	grpID = inc;
	members = nullptr;
	memberCount = 0;
	liveGroups++;
}

Group::Group(const Group& other)
	: members(other.memberCount > 0 ? new string[other.memberCount] : nullptr),
	  memberCount(other.memberCount), grpID(other.grpID) {
	for (int i = 0; i < memberCount; i++)
		members[i] = other.members[i];
	liveGroups++;
}

Group& Group::operator=(const Group& other) {
	if (this == &other)
		return *this;
	delete[] members;
	memberCount = other.memberCount;
	members = (memberCount > 0) ? new string[memberCount] : nullptr;
	for (int i = 0; i < memberCount; i++)
		members[i] = other.members[i];
	grpID = other.grpID;
	return *this;
}

Group::~Group() {
	delete[] members;
	liveGroups--;
}

bool Group::hasMember(const string& member) const {
	for (int i = 0; i < memberCount; i++)
		if (members[i] == member) return true;
	return false;
}

// The original copied characters of the new name instead of the old members,
// wrote past the end of the array and never stored the result
bool Group::addMember(const string& member) {
	if (hasMember(member)) {
		cout << member << " is already in group " << grpID << ".\n";
		return false;
	}
	string* newmem = new string[memberCount + 1];
	for (int i = 0; i < memberCount; i++)
	{
		*(newmem + i) = members[i];
	}
	*(newmem + memberCount) = member;
	delete[] members;
	members = newmem;
	memberCount++;
	return true;
}

void Group::displayGroupMembers() const {
	cout << "Group ID: " << grpID << endl << "Member Count: " << memberCount << endl << "Members: " << endl;
	for (int i = 0; i < memberCount; i++)
	{
		cout << "  - " << members[i] << endl;
	}
}

void Group::handleDiscussions(const Group& group, const string& author, const string& message) {
	ofstream file(paths::DISCUSSIONS, ios::app);
	if (!file) {
		cout << "Failed to open " << paths::DISCUSSIONS << " for writing.\n";
		return;
	}
	file << paths::today() << "  [Group " << group.grpID << "] " << author << ": " << message << "\n";
	cout << "Posted to group " << group.grpID << "'s discussion.\n";
}

Group& Group::operator+(const string& member) {
	addMember(member);
	return *this;
}

Group& Group::operator-(const string& member) {
	if (!hasMember(member))
		return *this;
	string* temp = (memberCount > 1) ? new string[memberCount - 1] : nullptr;
	int newCount = 0;
	for (int i = 0; i < memberCount; ++i) {
		if (members[i] != member) {
			temp[newCount++] = members[i];
		}
	}
	delete[] members;
	members = temp;
	memberCount = newCount;
	return *this;
}

ostream& operator<<(ostream& out, const Group& group) {
	out << "Group ID: " << group.grpID << endl;
	out << "Members (" << group.memberCount << "):" << endl;
	for (int i = 0; i < group.memberCount; ++i) {
		out << group.members[i] << endl;
	}
	return out;
}

istream& operator>>(istream& in, Group& group) {
	cout << "Enter the number of members in the group: ";
	in >> group.memberCount;
	in.ignore();
	if (group.memberCount < 0) group.memberCount = 0;

	delete[] group.members;
	group.members = (group.memberCount > 0) ? new string[group.memberCount] : nullptr;

	cout << "Enter member names: " << endl;
	for (int i = 0; i < group.memberCount; ++i) {
		cout << "Member " << i + 1 << ": ";
		getline(in, group.members[i]);
	}
	return in;
}
