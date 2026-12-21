//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Charles Cohen
// Description : Advising Assistance Program
//              Reads course data from a CSV file, stores the courses in a
//              vector, and provides a menu to load the data, print the
//              sorted course list, and print course information with
//              prerequisites.
//============================================================================

#include <iostream>
#include <cctype>
#include <limits>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

//============================================================================
// Global definitions
//============================================================================

// A structure to hold the information for one course.
struct Course {
    string courseNumber;       // The course number (e.g., CSCI300).
    string courseName;         // The course title (e.g., Introduction to Algorithms).
    vector<string> prerequisites; // The course numbers of the prerequisites.
};

// The vector that stores all of the course objects.
vector<Course> courseList;

// A flag that determines whether the course data has been loaded.
bool dataLoaded = false;

//============================================================================
// Function prototypes
//============================================================================

// Splits a CSV line into its comma-separated fields.
vector<string> splitCSV(const string& line);

// Trims leading and trailing whitespace from a string, returning an empty
// string when nothing remains.
string trim(const string& str);

// Compares two strings without regard to case, so course lookups work with
// any letter casing.
bool equalsIgnoreCase(const string& a, const string& b);

// Loads all course records from a CSV file into the courseList vector.
// Returns false if the file cannot be opened or a line is malformed.
bool loadCourseFile(const string& filename);

// Sorts the courseList vector alphanumerically by course number, from
// lowest to highest.
void sortCourseList();

// Prints the full course list: the course number and title of every course,
// one course per line.
void printCourseList();

// Finds a course by course number (case-insensitive) and prints the course
// title along with its prerequisites. Prints a message if no matching
// course is found.
void printCourseInformation(const string& courseNumber);

//============================================================================
// Function definitions
//============================================================================

// Splits a line on commas, preserving empty fields so that lines with
// missing prerequisites (e.g., trailing commas) are handled correctly.
vector<string> splitCSV(const string& line) {
    vector<string> fields;
    string field;
    istringstream stream(line);
    while (getline(stream, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

// Trims leading and trailing whitespace from a string, returning an empty
// string when nothing remains.
string trim(const string& str) {
    int start = 0;
    int end = (int)str.length() - 1;
    while (start <= end && isspace((unsigned char)str[start])) {
        start++;
    }
    while (end >= start && isspace((unsigned char)str[end])) {
        end--;
    }
    if (start > end) {
        return "";
    }
    return str.substr(start, end - start + 1);
}

// Compares two strings without regard to case, so course lookups work with
// any letter casing.
bool equalsIgnoreCase(const string& a, const string& b) {
    if (a.length() != b.length()) {
        return false;
    }
    for (size_t i = 0; i < a.length(); i++) {
        if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i])) {
            return false;
        }
    }
    return true;
}

// Loads all course records from a CSV file into the courseList vector.
// Returns false if the file cannot be opened or a line is malformed.
bool loadCourseFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file: " << filename << endl;
        return false;
    }

    // Clear the vector so that reloading a file replaces the old data.
    courseList.clear();

    string line;
    while (getline(file, line)) {
        // Remove carriage returns from Windows-style files.
        if (!line.empty() && line[line.length() - 1] == '\r') {
            line = line.substr(0, line.length() - 1);
        }

        // Skip lines that contain only whitespace.
        if (trim(line).empty()) {
            continue;
        }

        vector<string> fields = splitCSV(line);
        if (fields.size() < 2) {
            cout << "Error: Invalid file format, each line must contain a course number and a course name." << endl;
            return false;
        }

        Course course;
        course.courseNumber = trim(fields[0]);
        course.courseName = trim(fields[1]);

        // Any remaining fields are prerequisites; skip empty fields so
        // courses with no prerequisites load correctly.
        for (size_t i = 2; i < fields.size(); i++) {
            if (!trim(fields[i]).empty()) {
                course.prerequisites.push_back(trim(fields[i]));
            }
        }

        courseList.push_back(course);
    }

    dataLoaded = true;
    return true;
}

// Sorts the courseList vector alphanumerically by course number, from
// lowest to highest.
void sortCourseList() {
    sort(courseList.begin(), courseList.end(),
         [](const Course& a, const Course& b) {
             return a.courseNumber < b.courseNumber;
         });
}

// Prints the full course list: the course number and title of every course,
// one course per line.
void printCourseList() {
    sortCourseList();
    for (size_t i = 0; i < courseList.size(); i++) {
        cout << courseList[i].courseNumber << ", " << courseList[i].courseName << endl;
    }
}

// Finds a course by course number (case-insensitive) and prints the course
// title along with its prerequisites. Prints a message if no matching
// course is found.
void printCourseInformation(const string& courseNumber) {
    Course* found = nullptr;
    for (size_t i = 0; i < courseList.size(); i++) {
        if (equalsIgnoreCase(courseList[i].courseNumber, courseNumber)) {
            found = &courseList[i];
            break;
        }
    }

    // If the course was not found...
    if (found == nullptr) {
        cout << "Course not found." << endl;
        return;
    }

    // Print the course number and course name.
    cout << found->courseNumber << ", " << found->courseName << endl;

    // Print the prerequisites.
    cout << "Prerequisites: ";
    if (found->prerequisites.empty()) {
        cout << "None" << endl;
    } else {
        for (size_t i = 0; i < found->prerequisites.size(); i++) {
            cout << found->prerequisites[i];
            if (i < found->prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

//============================================================================
// Menu and main program loop
//============================================================================

// Prints the menu of available options.
void printMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
}

int main() {
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    // Main program loop. Keep running until the user enters 9.
    while (choice != 9) {
        printMenu();
        cout << "What would you like to do? ";
        if (!(cin >> choice)) {
            // The user did not enter an integer.
            cout << "Please enter a valid option." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            // Ask for the file name and load the course data into the vector.
            string filename;
            cout << "Enter the file name: ";
            cin >> filename;
            loadCourseFile(filename);
        } else if (choice == 2) {
            // Print the sorted list of all loaded courses.
            if (!dataLoaded) {
                cout << "Error: Please load the course data first." << endl;
            } else {
                cout << "Here is a sample schedule:" << endl;
                printCourseList();
            }
        } else if (choice == 3) {
            // Ask for a course number and print that course's information.
            if (!dataLoaded) {
                cout << "Error: Please load the course data first." << endl;
            } else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                cin >> courseNumber;
                printCourseInformation(courseNumber);
            }
        } else if (choice != 9) {
            // Display an error message for any option other than 1, 2, 3, or 9.
            cout << choice << " is not a valid option." << endl;
        }
    }

    // Print a farewell message after the user enters 9.
    cout << "Thank you for using the course planner!" << endl;

    return 0;
}
