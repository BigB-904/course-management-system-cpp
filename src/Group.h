#pragma once
#include <iostream>
#include <string>
using namespace std;

// Group: study groups for peer collaboration.
// The static members belong to the class, not to any one group:
//   inc         hands out group IDs (1, 2, 3, ...) and is never reused
//   liveGroups  counts how many Group objects exist right now
// handleDiscussions() is static too: it posts to a group's discussion board
// without being called on a particular Group object.
class Group {
private:
    static int inc;
    static int liveGroups;
    string* members;
    int memberCount;
    int grpID;

public:
    //constructors
    Group();
    Group(const Group& other);              // copies keep the same group ID
    Group& operator=(const Group& other);
    ~Group();

    //getters and Setters and Member ftns
    bool addMember(const string& member);
    bool hasMember(const string& member) const;
    static int getInc() { return inc; }
    static int getLiveGroups() { return liveGroups; }
    int getMemberCount() const { return memberCount; }
    int getGroupID() const { return grpID; }
    string* getMembers() const { return members; }
    void displayGroupMembers() const;

    // Posts a message to the group's discussion board (saved to a file)
    static void handleDiscussions(const Group& group, const string& author, const string& message);

    Group& operator+(const string& member);   // group + "Name" adds a member
    Group& operator-(const string& member);   // group - "Name" removes a member
    bool operator==(const Group& other) const { return grpID == other.grpID; }

    friend ostream& operator<<(ostream& out, const Group& group);
    friend istream& operator>>(istream& in, Group& group);
};
