#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>

using namespace std;

struct Student {
    string name;
    int m1, m2, m3;
    int total;
    double avg;
    char grade;
    int rank;
};

char calcGrade(double avg) {
    if (avg >= 90) return 'A';
    if (avg >= 75) return 'B';
    if (avg >= 60) return 'C';
    if (avg >= 40) return 'D';
    return 'F';
}

int getValidInt(string prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        cin >> val;
        if (cin.fail() || val < minVal || val > maxVal) {
            cout << "Invalid input. Enter a number between " << minVal << " and " << maxVal << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
    }
}

bool compareRank(const Student &a, const Student &b) {
    return a.total > b.total;
}

bool compareName(const Student &a, const Student &b) {
    return a.name < b.name;
}

void assignRanks(vector<Student> &students) {
    sort(students.begin(), students.end(), compareRank);
    for (int i = 0; i < students.size(); i++) {
        if (i > 0 && students[i].total == students[i - 1].total) {
            students[i].rank = students[i - 1].rank;
        } else {
            students[i].rank = i + 1;
        }
    }
}

void displayReport(const vector<Student> &students) {
    cout << "\n--- Report Cards ---\n";
    cout << "Rank\tName\t\tTotal\tAvg\tGrade\n";
    cout << fixed << setprecision(1);
    for (int i = 0; i < students.size(); i++) {
        cout << students[i].rank << "\t"
             << students[i].name << "\t\t"
             << students[i].total << "\t"
             << students[i].avg << "\t"
             << students[i].grade << "\n";
    }
}

int main() {
    int n = getValidInt("Enter number of students: ", 1, 100);
    vector<Student> students(n);

    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << " name: ";
        getline(cin, students[i].name);
        while (students[i].name.empty()) {
            cout << "Name cannot be empty. Enter name: ";
            getline(cin, students[i].name);
        }

        students[i].m1 = getValidInt("Subject 1 marks (0-100): ", 0, 100);
        students[i].m2 = getValidInt("Subject 2 marks (0-100): ", 0, 100);
        students[i].m3 = getValidInt("Subject 3 marks (0-100): ", 0, 100);

        students[i].total = students[i].m1 + students[i].m2 + students[i].m3;
        students[i].avg = students[i].total / 3.0;
        students[i].grade = calcGrade(students[i].avg);
    }

    assignRanks(students);

    int choice;
    do {
        cout << "\n1. View Report (Sorted by Rank)\n";
        cout << "2. View Report (Sorted by Name)\n";
        cout << "3. Exit\n";
        choice = getValidInt("Enter choice: ", 1, 3);

        if (choice == 1) {
            sort(students.begin(), students.end(), compareRank);
            displayReport(students);
        } else if (choice == 2) {
            sort(students.begin(), students.end(), compareName);
            displayReport(students);
        }
    } while (choice != 3);

    return 0;
}
