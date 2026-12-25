#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

const double MAX_GRADE = 10.0;  // change to 4.0 for a 4-point scale

struct Course {
    double grade;
    double credits;
};

// Keeps asking until the user enters a number within [low, high]
double readNumber(const string &prompt, double low, double high) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            return value;
        }
        if (cin.eof()) {
            cout << "\nInput ended unexpectedly.\n";
            exit(1);
        }
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int readWholeNumber(const string &prompt, int low, int high) {
    while (true) {
        double value = readNumber(prompt, low, high);
        if (value == static_cast<int>(value)) {
            return static_cast<int>(value);
        }
        cout << "Please enter a whole number.\n";
    }
}

int main() {
    cout << "===== CGPA Calculator =====\n";

    int count = readWholeNumber("Number of courses this semester: ", 1, 50);

    vector<Course> courses(count);
    double semesterCredits = 0, semesterPoints = 0;

    for (int i = 0; i < count; i++) {
        cout << "\nCourse " << i + 1 << "\n";
        courses[i].grade = readNumber("  Grade point: ", 0, MAX_GRADE);
        courses[i].credits = readNumber("  Credit hours: ", 0.5, 30);

        semesterCredits += courses[i].credits;
        semesterPoints += courses[i].grade * courses[i].credits;
    }

    cout << "\nPrevious record (enter 0 credits if this is your first semester)\n";
    double previousCredits = readNumber("  Total previous credits: ", 0, 1000);
    double previousCgpa = 0;
    if (previousCredits > 0) {
        previousCgpa = readNumber("  Previous CGPA: ", 0, MAX_GRADE);
    }

    double gpa = semesterPoints / semesterCredits;
    double totalCredits = previousCredits + semesterCredits;
    double totalPoints = previousCgpa * previousCredits + semesterPoints;
    double cgpa = totalPoints / totalCredits;

    cout << fixed << setprecision(2);
    cout << "\n=========== Result ===========\n";
    cout << left << setw(8) << "Course" << setw(8) << "Grade"
         << setw(9) << "Credits" << "Points\n";
    for (int i = 0; i < count; i++) {
        cout << setw(8) << i + 1 << setw(8) << courses[i].grade
             << setw(9) << courses[i].credits
             << courses[i].grade * courses[i].credits << "\n";
    }

    cout << "\nSemester credits:      " << semesterCredits
         << "\nSemester grade points: " << semesterPoints
         << "\nSemester GPA:          " << gpa
         << "\nTotal credits:         " << totalCredits
         << "\nOverall CGPA:          " << cgpa << "\n";

    return 0;
}
