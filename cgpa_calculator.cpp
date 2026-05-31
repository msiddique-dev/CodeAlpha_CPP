#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

// Convert letter grade to grade points
double gradeToPoints(string grade) {
    if (grade == "A+" || grade == "A")  return 4.0;
    if (grade == "A-")                   return 3.7;
    if (grade == "B+")                   return 3.3;
    if (grade == "B")                    return 3.0;
    if (grade == "B-")                   return 2.7;
    if (grade == "C+")                   return 2.3;
    if (grade == "C")                    return 2.0;
    if (grade == "C-")                   return 1.7;
    if (grade == "D")                    return 1.0;
    if (grade == "F")                    return 0.0;
    return -1; // invalid
}

struct Course {
    string name;
    string grade;
    int creditHours;
    double gradePoints;
};

double calculateGPA(vector<Course>& courses) {
    double totalPoints = 0;
    int totalCredits = 0;
    for (auto& c : courses) {
        totalPoints += c.gradePoints * c.creditHours;
        totalCredits += c.creditHours;
    }
    if (totalCredits == 0) return 0;
    return totalPoints / totalCredits;
}

void displayTable(vector<Course>& courses) {
    cout << "\n" << string(55, '-') << endl;
    cout << left << setw(20) << "Course"
         << setw(8)  << "Grade"
         << setw(10) << "Credits"
         << setw(12) << "Points" << endl;
    cout << string(55, '-') << endl;
    for (auto& c : courses) {
        cout << left << setw(20) << c.name
             << setw(8)  << c.grade
             << setw(10) << c.creditHours
             << setw(12) << fixed << setprecision(2) << c.gradePoints << endl;
    }
    cout << string(55, '-') << endl;
}

int main() {
    cout << "========================================" << endl;
    cout << "        CGPA CALCULATOR - CodeAlpha     " << endl;
    cout << "========================================" << endl;

    int numSemesters;
    cout << "\nEnter number of semesters: ";
    cin >> numSemesters;

    vector<double> semesterGPAs;
    vector<int> semesterCredits;
    double totalWeightedGPA = 0;
    int totalCreditsAll = 0;

    for (int s = 1; s <= numSemesters; s++) {
        cout << "\n--- Semester " << s << " ---" << endl;
        int numCourses;
        cout << "Number of courses: ";
        cin >> numCourses;
        cin.ignore();

        vector<Course> courses;

        for (int i = 1; i <= numCourses; i++) {
            Course c;
            cout << "\nCourse " << i << " name: ";
            getline(cin, c.name);

            cout << "Grade (A+/A/A-/B+/B/B-/C+/C/C-/D/F): ";
            cin >> c.grade;

            // Validate grade
            while (gradeToPoints(c.grade) == -1) {
                cout << "Invalid grade! Enter again: ";
                cin >> c.grade;
            }

            cout << "Credit hours: ";
            cin >> c.creditHours;
            cin.ignore();

            c.gradePoints = gradeToPoints(c.grade);
            courses.push_back(c);
        }

        displayTable(courses);

        double gpa = calculateGPA(courses);
        int totalCreds = 0;
        for (auto& c : courses) totalCreds += c.creditHours;

        semesterGPAs.push_back(gpa);
        semesterCredits.push_back(totalCreds);
        totalWeightedGPA += gpa * totalCreds;
        totalCreditsAll += totalCreds;

        cout << "Semester " << s << " GPA: " << fixed << setprecision(2) << gpa << endl;
    }

    double cgpa = totalCreditsAll > 0 ? totalWeightedGPA / totalCreditsAll : 0;

    cout << "\n========================================" << endl;
    cout << "         SEMESTER SUMMARY               " << endl;
    cout << "========================================" << endl;
    for (int i = 0; i < (int)semesterGPAs.size(); i++) {
        cout << "Semester " << i+1 << " GPA: "
             << fixed << setprecision(2) << semesterGPAs[i]
             << "  (" << semesterCredits[i] << " credits)" << endl;
    }
    cout << "----------------------------------------" << endl;
    cout << "Overall CGPA: " << fixed << setprecision(2) << cgpa << endl;

    // Grade remark
    cout << "Remark: ";
    if      (cgpa >= 3.7) cout << "Outstanding! Dean's List";
    else if (cgpa >= 3.3) cout << "Excellent!";
    else if (cgpa >= 3.0) cout << "Very Good";
    else if (cgpa >= 2.5) cout << "Good";
    else if (cgpa >= 2.0) cout << "Satisfactory";
    else                  cout << "Needs Improvement";
    cout << "\n========================================" << endl;

    return 0;
}
