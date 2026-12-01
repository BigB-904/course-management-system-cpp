#pragma once
#include <iostream>
#include <string>
#include <cstring>

using namespace std;

class Module {
private:
    string moduleTitle;
    string moduleID;
    string* contentSections;
    int sectionCount;

public:
    //constructors
    Module();
    Module(const string& title, const string& id);
    ~Module();
    Module(const Module& other);   // deep copy of the content sections
    void addContentSection(const string& content);
    void displayModuleDetails() const;
    //Getters
    string getModuleTitle() const;
    string getModuleID() const;
    int getSectionCount() const;
    string* getContentSections() const; 

    // Setters
    void setModuleTitle(const string& title);
    void setModuleID(const string& id);
    void setContentSections(string* sections, int count); 
    // Overloaded Operators
    bool operator==(const Module& other) const;
    Module& operator=(const Module& other);

    friend ostream& operator<<(ostream& out, const Module& module);
    friend istream& operator>>(istream& in, Module& module);
};

