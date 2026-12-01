#include "Assessment.h"
#include <iostream>
#include <limits>

Assessment::Assessment(const std::string& id, const std::string& type, int marks)
    : assessmentID(id), assessmentType(type), totalMarks(marks) {}

void Assessment::displayAssessmentDetails() const {
    std::cout << "Assessment: " << assessmentID << ", Type: " << assessmentType << ", Total Marks: " << totalMarks << std::endl;
}

void Assessment::setAssessmentID(const string& id) { assessmentID = id; }
void Assessment::setAssessmentType(const string& type) { assessmentType = type; }
void Assessment::setTotalMarks(int marks) { totalMarks = marks; }
string Assessment::getAssessmentID() const { return assessmentID; }
string Assessment::getAssessmentType() const { return assessmentType; }
int Assessment::getTotalMarks() const { return totalMarks; }

int Assessment::takeAssessment() {
    struct Question {
        const char* text;
        const char* options[3];
        int answer;   // 1-based
    };
    static const Question questions[] = {
        {"Which keyword lets a derived class override a member function?", {"static", "virtual", "const"}, 2},
        {"A class with at least one pure virtual function is...", {"abstract", "static", "final"}, 1},
        {"Which relationship means the part cannot exist without the whole?",
         {"aggregation", "association", "composition"}, 3},
    };
    const int count = (int)(sizeof questions / sizeof questions[0]);

    cout << assessmentType << " (" << assessmentID << "), " << count << " questions:\n";
    int correct = 0;
    for (int q = 0; q < count; q++) {
        cout << "\n" << q + 1 << ". " << questions[q].text << "\n";
        for (int o = 0; o < 3; o++)
            cout << "   " << o + 1 << ") " << questions[q].options[o] << "\n";
        cout << "Your answer: ";
        int answer = 0;
        while (!(cin >> answer) || answer < 1 || answer > 3) {
            if (cin.eof()) {
                score = correct * totalMarks / count;
                return score;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Choose 1, 2 or 3: ";
        }
        if (answer == questions[q].answer) correct++;
    }
    score = correct * totalMarks / count;
    viewScore();
    return score;
}

void Assessment::viewScore() const {
    if (score < 0)
        cout << "Not taken yet.\n";
    else
        cout << "Score: " << score << "/" << totalMarks << endl;
}
