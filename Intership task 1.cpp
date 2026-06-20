#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

struct Course
{
    string name;
    string letterGrade;
    double gradePoint;
    int creditHours;
};

double letterToPoint(const string& grade)
{
    if (grade == "A+" || grade == "A") return 4.0;
    if (grade == "A-") return 3.7;
    if (grade == "B+") return 3.3;
    if (grade == "B") return 3.0;
    if (grade == "B-") return 2.7;
    if (grade == "C+") return 2.3;
    if (grade == "C") return 2.0;
    if (grade == "C-") return 1.7;
    if (grade == "D+") return 1.3;
    if (grade == "D") return 1.0;
    if (grade == "F") return 0.0;

    return -1.0; 

int main()
{
    int numCourses;
    vector<Course> courses;

    cout << "========== CGPA / GPA CALCULATOR ==========\n\n";

    cout << "Enter number of courses taken this semester: ";

    while (!(cin >> numCourses) || numCourses <= 0)
    {
        cout << "Invalid input. Enter a positive integer: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    double totalGradePoints = 0.0;
    int totalCreditHours = 0;

    for (int i = 0; i < numCourses; i++)
    {
        Course c;

        cout << "\n----- Course " << i + 1 << " -----\n";

        cin.ignore(10000, '\n');

        cout << "Course Name: ";
        getline(cin, c.name);

        if (c.name.empty())
        {
            c.name = "Course";
        }

        double point;

        do
        {
            cout << "Grade (A+, A, A-, B+, B, B-, C+, C, C-, D+, D, F): ";
            cin >> c.letterGrade;

            point = letterToPoint(c.letterGrade);

            if (point < 0)
            {
                cout << "Invalid grade entered. Please try again.\n";
            }

        } while (point < 0);

        c.gradePoint = point;

        do
        {
            cout << "Credit Hours: ";
            cin >> c.creditHours;

            if (c.creditHours <= 0)
            {
                cout << "Credit hours must be positive.\n";
            }

        } while (c.creditHours <= 0);

        totalGradePoints += c.gradePoint * c.creditHours;
        totalCreditHours += c.creditHours;

        courses.push_back(c);
    }

    double gpa = totalGradePoints / totalCreditHours;

    cout << "\n========== SEMESTER SUMMARY ==========\n\n";

    cout << left
        << setw(25) << "Course"
        << setw(10) << "Grade"
        << setw(10) << "Credits"
        << "Points\n";

    cout << string(60, '-') << endl;

    for (const auto& c : courses)
    {
        cout << left
            << setw(25) << c.name
            << setw(10) << c.letterGrade
            << setw(10) << c.creditHours
            << fixed << setprecision(2)
            << (c.gradePoint * c.creditHours)
            << endl;
    }

    cout << string(60, '-') << endl;

    cout << "\nTotal Credit Hours : " << totalCreditHours << endl;
    cout << fixed << setprecision(2);
    cout << "Semester GPA       : " << gpa << endl;

    char includePrev;

    cout << "\nDo you want to calculate Overall CGPA? (Y/N): ";
    cin >> includePrev;

    if (includePrev == 'Y' || includePrev == 'y')
    {
        double prevCGPA;
        int prevCreditHours;

        cout << "Enter Previous CGPA (0 - 4): ";
        cin >> prevCGPA;

        while (prevCGPA < 0 || prevCGPA > 4.0)
        {
            cout << "Invalid CGPA. Enter between 0 and 4: ";
            cin >> prevCGPA;
        }

        cout << "Enter Previous Completed Credit Hours: ";
        cin >> prevCreditHours;

        while (prevCreditHours < 0)
        {
            cout << "Credit hours cannot be negative. Enter again: ";
            cin >> prevCreditHours;
        }

        double overallPoints =
            (prevCGPA * prevCreditHours) + totalGradePoints;

        int overallCredits =
            prevCreditHours + totalCreditHours;

        double overallCGPA =
            overallPoints / overallCredits;

        cout << "\n========== OVERALL RESULT ==========\n";

        cout << "Total Credit Hours : "
            << overallCredits << endl;

        cout << fixed << setprecision(2);

        cout << "Overall CGPA       : "
            << overallCGPA << endl;
    }
    else
    {
        cout << "\nFinal GPA (Current Semester Only): "
            << fixed << setprecision(2)
            << gpa << endl;
    }

    cout << "\nThank you for using the CGPA Calculator!\n";

    return 0;
}