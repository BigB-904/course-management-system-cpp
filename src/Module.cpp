#include "Module.h"
#include <string>
#include <cstring>


Module::Module() : moduleTitle("Untitled"), moduleID("Unknown"), contentSections(nullptr), sectionCount(0) {}

Module::Module(const string& title, const string& id) : moduleTitle(title), moduleID(id), contentSections(nullptr), sectionCount(0) {}

Module::~Module() {
    delete[] contentSections;
}

// Copy constructor: allocates its own array first (the original wrote through
// an uninitialised pointer here)
Module::Module(const Module& other)
    : moduleTitle(other.moduleTitle), moduleID(other.moduleID),
      contentSections(other.sectionCount > 0 ? new string[other.sectionCount] : nullptr),
      sectionCount(other.sectionCount) {
    for (int i = 0; i < sectionCount; i++)
    {
        contentSections[i] = other.contentSections[i];
    }
}


void Module::addContentSection(const string& content) {
    string* temp = new string[sectionCount + 1];
    for (int i = 0; i < sectionCount; i++) {
        *(temp+i) = contentSections[i];
    }
    *(temp + sectionCount) = content;

    delete[] contentSections;
    contentSections = temp;
    sectionCount++;

    cout << "Content section added: " << content << endl;
}

void Module::displayModuleDetails() const {
    cout << "Module Title: " << moduleTitle << endl;
    cout << "Module ID: " << moduleID << endl;
    cout << "Content Sections (" << sectionCount << "):" << endl;
    for (int i = 0; i < sectionCount; i++) {
        cout << i + 1 << ". " << contentSections[i] << endl;
    }
}

bool Module::operator==(const Module& other) const {
    return moduleID == other.moduleID;
}

string Module::getModuleTitle() const {
    return moduleTitle;
}

string Module::getModuleID() const {
    return moduleID;
}

int Module::getSectionCount() const {
    return sectionCount;
}

string* Module::getContentSections() const {
    return contentSections;
}

void Module::setModuleTitle(const string& title) {
    moduleTitle = title;
}

void Module::setModuleID(const string& id) {
    moduleID = id;
}

void Module::setContentSections(string* sections, int count) {
    delete[] contentSections;

    sectionCount = count;
    if (count > 0) {
        contentSections = new string[count];
        for (int i = 0; i < count; ++i) {
            contentSections[i] = sections[i];
        }
    }
    else {
        contentSections = nullptr;
    }
}

Module& Module::operator=(const Module& other) {
    if (this != &other) {
        moduleTitle = other.moduleTitle;
        moduleID = other.moduleID;

        delete[] contentSections;

        sectionCount = other.sectionCount;
        contentSections = (sectionCount > 0) ? new string[sectionCount] : nullptr;
        for (int i = 0; i < sectionCount; i++) {
            contentSections[i] = other.contentSections[i];
        }
    }
    return *this;
}

ostream& operator<<(ostream& out, const Module& module) {
    out << "Module Title: " << module.moduleTitle << endl;
    out << "Module ID: " << module.moduleID << endl;
    out << "Sections (" << module.sectionCount << "):" << endl;
    for (int i = 0; i < module.sectionCount; ++i) {
        out << "  " << (i + 1) << ". " << module.contentSections[i] << endl;
    }
    return out;
}

istream& operator>>(istream& in, Module& module) {
    cout << "Enter Module Title: ";
    getline(in, module.moduleTitle);

    cout << "Enter Module ID: ";
    getline(in, module.moduleID);

    cout << "Enter number of sections: ";
    in >> module.sectionCount;
    in.ignore();

    delete[] module.contentSections; 
    if (module.sectionCount > 0) {
        module.contentSections = new string[module.sectionCount];
        cout << "Enter section details:" << endl;
        for (int i = 0; i < module.sectionCount; ++i) {
            cout << "  Section " << (i + 1) << ": ";
            getline(in, module.contentSections[i]);
        }
    }
    else {
        module.contentSections = nullptr;
    }

    return in;
}
