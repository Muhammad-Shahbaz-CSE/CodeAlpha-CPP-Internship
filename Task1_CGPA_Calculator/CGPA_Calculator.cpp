
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

struct Course {
    string name;
    double gradePoint;
    double creditHours;
};

int main() {
    int n, i, choice;
    double totalCredits = 0, totalPoints = 0;
    double previousCGPA = 0, previousCredits = 0;
    double semesterGPA, overallCGPA;

    vector<Course> courses;

    cout << "===== CGPA CALCULATOR =====" << endl;
    cout << "Enter number of courses: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of courses." << endl;
        return 0;
    }

    for (i = 0; i < n; i++) {
        Course c;

        cout << "\nCourse " << i + 1 << endl;
        cout << "Enter course name (one word): ";
        cin >> c.name;

        cout << "Enter grade point (0 to 4): ";
        cin >> c.gradePoint;

        cout << "Enter credit hours: ";
        cin >> c.creditHours;

        if (c.gradePoint < 0 || c.gradePoint > 4 || c.creditHours <= 0) {
            cout << "Invalid grade point or credit hours." << endl;
            return 0;
        }

        courses.push_back(c);

        totalCredits += c.creditHours;
        totalPoints += c.gradePoint * c.creditHours;
    }

    semesterGPA = totalPoints / totalCredits;

    cout << "\nPrevious semester record available? (1 = Yes, 0 = No): ";
    cin >> choice;

    if (choice == 1) {
        cout << "Enter previous CGPA: ";
        cin >> previousCGPA;

        cout << "Enter previous completed credit hours: ";
        cin >> previousCredits;

        if (previousCGPA < 0 || previousCGPA > 4 || previousCredits < 0) {
            cout << "Invalid previous record." << endl;
            return 0;
        }
    }

    overallCGPA = (previousCGPA * previousCredits + totalPoints) /
                  (previousCredits + totalCredits);

    cout << "\n========== RESULT ==========" << endl;

    cout << left << setw(20) << "Course"
         << setw(15) << "Grade Point"
         << setw(15) << "Credit Hours"
         << "Weighted Points" << endl;

    for (i = 0; i < (int)courses.size(); i++) {
        cout << left << setw(20) << courses[i].name
             << setw(15) << fixed << setprecision(2) << courses[i].gradePoint
             << setw(15) << courses[i].creditHours
             << courses[i].gradePoint * courses[i].creditHours << endl;
    }

    cout << "\nTotal Credit Hours: " << totalCredits << endl;
    cout << "Total Weighted Points: " << totalPoints << endl;
    cout << "Semester GPA: " << fixed << setprecision(2) << semesterGPA << endl;
    cout << "Overall CGPA: " << fixed << setprecision(2) << overallCGPA << endl;

    return 0;
}
