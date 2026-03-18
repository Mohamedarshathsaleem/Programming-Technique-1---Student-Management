/*
 * ================================================================
 * STUDENT MANAGEMENT SYSTEM - Complete C++ Project
 * ================================================================
 * This project integrates all 8 chapters:
 * 1. Problem-Solving: System design and algorithm implementation
 * 2. Elementary Programming: Variables, data types, operators
 * 3. Control Structures: Loops, conditions, menu systems
 * 4. Functions: Modular design with multiple functions
 * 5. Arrays: Dynamic arrays for storing student records
 * 6. Input/Output: File operations, formatted display
 * 7. Pointers: Dynamic memory management
 * 8. Structured Data: Classes and structs for data modeling
 * ================================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstring>
#include <algorithm>

using namespace std;

// ================================================================
// CHAPTER 8: STRUCTURED DATA - Class Definitions
// ================================================================

class Student {
private:
    int studentID;
    string name;
    int age;
    string major;
    float gpa;
    int* courseGrades;  // Dynamic array for course grades
    int numCourses;

public:
    // Constructor
    Student() {
        studentID = 0;
        name = "";
        age = 0;
        major = "";
        gpa = 0.0;
        courseGrades = nullptr;
        numCourses = 0;
    }

    // Parameterized constructor
    Student(int id, string n, int a, string m) {
        studentID = id;
        name = n;
        age = a;
        major = m;
        gpa = 0.0;
        courseGrades = nullptr;
        numCourses = 0;
    }

    // Destructor
    ~Student() {
        if (courseGrades != nullptr) {
            delete[] courseGrades;
        }
    }

    // Setters
    void setStudentID(int id) { studentID = id; }
    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setMajor(string m) { major = m; }
    void setGPA(float g) { gpa = g; }

    // Getters
    int getStudentID() const { return studentID; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getMajor() const { return major; }
    float getGPA() const { return gpa; }
    int getNumCourses() const { return numCourses; }

    // Add course grades using dynamic array
    void addCourseGrades(int grades[], int count) {
        if (courseGrades != nullptr) {
            delete[] courseGrades;
        }
        
        numCourses = count;
        courseGrades = new int[numCourses];
        
        for (int i = 0; i < numCourses; i++) {
            courseGrades[i] = grades[i];
        }
        
        calculateGPA();
    }

    // Calculate GPA based on course grades
    void calculateGPA() {
        if (numCourses == 0) {
            gpa = 0.0;
            return;
        }

        float total = 0.0;
        for (int i = 0; i < numCourses; i++) {
            total += courseGrades[i];
        }
        gpa = total / (numCourses * 25.0); // Convert to 4.0 scale
    }

    // Display student information
    void display() const {
        cout << "\n" << setfill('=') << setw(60) << "" << setfill(' ') << endl;
        cout << "Student ID: " << studentID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Major: " << major << endl;
        cout << "GPA: " << fixed << setprecision(2) << gpa << endl;
        
        if (numCourses > 0) {
            cout << "Course Grades (" << numCourses << " courses): ";
            for (int i = 0; i < numCourses; i++) {
                cout << courseGrades[i];
                if (i < numCourses - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << setfill('=') << setw(60) << "" << setfill(' ') << endl;
    }

    // Get grade summary
    string getPerformanceLevel() const {
        if (gpa >= 3.5) return "Excellent";
        else if (gpa >= 3.0) return "Good";
        else if (gpa >= 2.5) return "Average";
        else if (gpa >= 2.0) return "Below Average";
        else return "Poor";
    }
};

// Statistics structure
struct Statistics {
    int totalStudents;
    float averageGPA;
    float highestGPA;
    float lowestGPA;
    int excellentCount;
    int goodCount;
    int averageCount;
    int poorCount;
};

// ================================================================
// CHAPTER 4 & 7: FUNCTIONS WITH POINTERS
// ================================================================

class StudentManagementSystem {
private:
    Student** students;  // Array of pointers to Student objects
    int capacity;
    int count;
    const string filename = "students_data.txt";

    // Resize array when needed (Dynamic memory management)
    void resize() {
        capacity *= 2;
        Student** temp = new Student*[capacity];
        
        for (int i = 0; i < count; i++) {
            temp[i] = students[i];
        }
        
        delete[] students;
        students = temp;
    }

public:
    // Constructor
    StudentManagementSystem() {
        capacity = 10;
        count = 0;
        students = new Student*[capacity];
    }

    // Destructor
    ~StudentManagementSystem() {
        for (int i = 0; i < count; i++) {
            delete students[i];
        }
        delete[] students;
    }

    // Add new student
    void addStudent() {
        if (count >= capacity) {
            resize();
        }

        int id, age, numCourses;
        string name, major;

        cout << "\n--- Add New Student ---\n";
        cout << "Enter Student ID: ";
        cin >> id;
        cin.ignore();

        // Check if ID already exists
        if (findStudentByID(id) != -1) {
            cout << "Error: Student ID already exists!\n";
            return;
        }

        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Major: ";
        getline(cin, major);

        students[count] = new Student(id, name, age, major);

        cout << "Enter number of courses: ";
        cin >> numCourses;

        if (numCourses > 0) {
            int* grades = new int[numCourses];
            cout << "Enter grades for " << numCourses << " courses:\n";
            
            for (int i = 0; i < numCourses; i++) {
                cout << "Course " << (i + 1) << " grade (0-100): ";
                cin >> grades[i];
                
                // Validation
                while (grades[i] < 0 || grades[i] > 100) {
                    cout << "Invalid grade! Enter again (0-100): ";
                    cin >> grades[i];
                }
            }

            students[count]->addCourseGrades(grades, numCourses);
            delete[] grades;
        }

        count++;
        cout << "\nStudent added successfully!\n";
    }

    // Find student by ID
    int findStudentByID(int id) {
        for (int i = 0; i < count; i++) {
            if (students[i]->getStudentID() == id) {
                return i;
            }
        }
        return -1;
    }

    // Display all students
    void displayAllStudents() {
        if (count == 0) {
            cout << "\nNo students in the system.\n";
            return;
        }

        cout << "\n" << setfill('=') << setw(80) << "" << setfill(' ') << endl;
        cout << "                    ALL STUDENTS RECORDS\n";
        cout << setfill('=') << setw(80) << "" << setfill(' ') << endl;

        cout << left << setw(10) << "ID" 
             << setw(20) << "Name" 
             << setw(8) << "Age" 
             << setw(20) << "Major" 
             << setw(8) << "GPA" 
             << setw(15) << "Performance" << endl;
        cout << setfill('-') << setw(80) << "" << setfill(' ') << endl;

        for (int i = 0; i < count; i++) {
            cout << left << setw(10) << students[i]->getStudentID()
                 << setw(20) << students[i]->getName()
                 << setw(8) << students[i]->getAge()
                 << setw(20) << students[i]->getMajor()
                 << setw(8) << fixed << setprecision(2) << students[i]->getGPA()
                 << setw(15) << students[i]->getPerformanceLevel() << endl;
        }
        cout << setfill('=') << setw(80) << "" << setfill(' ') << endl;
    }

    // Search student by ID
    void searchStudent() {
        int id;
        cout << "\nEnter Student ID to search: ";
        cin >> id;

        int index = findStudentByID(id);
        if (index != -1) {
            students[index]->display();
        } else {
            cout << "Student not found!\n";
        }
    }

    // Update student information
    void updateStudent() {
        int id;
        cout << "\nEnter Student ID to update: ";
        cin >> id;

        int index = findStudentByID(id);
        if (index == -1) {
            cout << "Student not found!\n";
            return;
        }

        int choice;
        cout << "\nWhat do you want to update?\n";
        cout << "1. Name\n";
        cout << "2. Age\n";
        cout << "3. Major\n";
        cout << "4. Course Grades\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string name;
                cout << "Enter new name: ";
                getline(cin, name);
                students[index]->setName(name);
                break;
            }
            case 2: {
                int age;
                cout << "Enter new age: ";
                cin >> age;
                students[index]->setAge(age);
                break;
            }
            case 3: {
                string major;
                cout << "Enter new major: ";
                getline(cin, major);
                students[index]->setMajor(major);
                break;
            }
            case 4: {
                int numCourses;
                cout << "Enter number of courses: ";
                cin >> numCourses;
                
                int* grades = new int[numCourses];
                for (int i = 0; i < numCourses; i++) {
                    cout << "Course " << (i + 1) << " grade: ";
                    cin >> grades[i];
                }
                
                students[index]->addCourseGrades(grades, numCourses);
                delete[] grades;
                break;
            }
            default:
                cout << "Invalid choice!\n";
                return;
        }

        cout << "Student updated successfully!\n";
    }

    // Delete student
    void deleteStudent() {
        int id;
        cout << "\nEnter Student ID to delete: ";
        cin >> id;

        int index = findStudentByID(id);
        if (index == -1) {
            cout << "Student not found!\n";
            return;
        }

        delete students[index];

        // Shift remaining students
        for (int i = index; i < count - 1; i++) {
            students[i] = students[i + 1];
        }

        count--;
        cout << "Student deleted successfully!\n";
    }

    // Calculate and display statistics
    void displayStatistics() {
        if (count == 0) {
            cout << "\nNo students in the system.\n";
            return;
        }

        Statistics stats;
        stats.totalStudents = count;
        stats.averageGPA = 0.0;
        stats.highestGPA = students[0]->getGPA();
        stats.lowestGPA = students[0]->getGPA();
        stats.excellentCount = 0;
        stats.goodCount = 0;
        stats.averageCount = 0;
        stats.poorCount = 0;

        float totalGPA = 0.0;

        for (int i = 0; i < count; i++) {
            float gpa = students[i]->getGPA();
            totalGPA += gpa;

            if (gpa > stats.highestGPA) stats.highestGPA = gpa;
            if (gpa < stats.lowestGPA) stats.lowestGPA = gpa;

            string performance = students[i]->getPerformanceLevel();
            if (performance == "Excellent") stats.excellentCount++;
            else if (performance == "Good") stats.goodCount++;
            else if (performance == "Average") stats.averageCount++;
            else stats.poorCount++;
        }

        stats.averageGPA = totalGPA / count;

        cout << "\n" << setfill('=') << setw(60) << "" << setfill(' ') << endl;
        cout << "                  SYSTEM STATISTICS\n";
        cout << setfill('=') << setw(60) << "" << setfill(' ') << endl;
        cout << "Total Students: " << stats.totalStudents << endl;
        cout << "Average GPA: " << fixed << setprecision(2) << stats.averageGPA << endl;
        cout << "Highest GPA: " << stats.highestGPA << endl;
        cout << "Lowest GPA: " << stats.lowestGPA << endl;
        cout << "\nPerformance Distribution:\n";
        cout << "  Excellent (GPA >= 3.5): " << stats.excellentCount << endl;
        cout << "  Good (GPA >= 3.0): " << stats.goodCount << endl;
        cout << "  Average (GPA >= 2.5): " << stats.averageCount << endl;
        cout << "  Poor (GPA < 2.5): " << stats.poorCount << endl;
        cout << setfill('=') << setw(60) << "" << setfill(' ') << endl;
    }

    // Sort students by GPA (descending)
    void sortByGPA() {
        if (count == 0) {
            cout << "\nNo students to sort.\n";
            return;
        }

        // Bubble sort
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (students[j]->getGPA() < students[j + 1]->getGPA()) {
                    Student* temp = students[j];
                    students[j] = students[j + 1];
                    students[j + 1] = temp;
                }
            }
        }

        cout << "\nStudents sorted by GPA (highest to lowest).\n";
        displayAllStudents();
    }

    // Search students by major
    void searchByMajor() {
        string major;
        cout << "\nEnter major to search: ";
        cin.ignore();
        getline(cin, major);

        bool found = false;
        cout << "\nStudents in " << major << ":\n";
        cout << setfill('-') << setw(80) << "" << setfill(' ') << endl;

        for (int i = 0; i < count; i++) {
            if (students[i]->getMajor() == major) {
                students[i]->display();
                found = true;
            }
        }

        if (!found) {
            cout << "No students found in this major.\n";
        }
    }

    // Save data to file
    void saveToFile() {
        ofstream outFile(filename);
        
        if (!outFile) {
            cout << "Error opening file for writing!\n";
            return;
        }

        outFile << count << endl;

        for (int i = 0; i < count; i++) {
            outFile << students[i]->getStudentID() << endl;
            outFile << students[i]->getName() << endl;
            outFile << students[i]->getAge() << endl;
            outFile << students[i]->getMajor() << endl;
            outFile << students[i]->getGPA() << endl;
            outFile << students[i]->getNumCourses() << endl;
        }

        outFile.close();
        cout << "\nData saved successfully to " << filename << "!\n";
    }

    // Load data from file
    void loadFromFile() {
        ifstream inFile(filename);
        
        if (!inFile) {
            cout << "No previous data found. Starting fresh.\n";
            return;
        }

        // Clear existing data
        for (int i = 0; i < count; i++) {
            delete students[i];
        }
        count = 0;

        int totalStudents;
        inFile >> totalStudents;
        inFile.ignore();

        for (int i = 0; i < totalStudents; i++) {
            int id, age, numCourses;
            string name, major;
            float gpa;

            inFile >> id;
            inFile.ignore();
            getline(inFile, name);
            inFile >> age;
            inFile.ignore();
            getline(inFile, major);
            inFile >> gpa;
            inFile >> numCourses;

            if (count >= capacity) {
                resize();
            }

            students[count] = new Student(id, name, age, major);
            students[count]->setGPA(gpa);
            count++;
        }

        inFile.close();
        cout << "\nData loaded successfully! " << count << " students loaded.\n";
    }
};

// ================================================================
// CHAPTER 3: CONTROL STRUCTURES - Menu System
// ================================================================

void displayMenu() {
    cout << "\n" << setfill('=') << setw(60) << "" << setfill(' ') << endl;
    cout << "        STUDENT MANAGEMENT SYSTEM - MAIN MENU\n";
    cout << setfill('=') << setw(60) << "" << setfill(' ') << endl;
    cout << "1.  Add New Student\n";
    cout << "2.  Display All Students\n";
    cout << "3.  Search Student by ID\n";
    cout << "4.  Update Student Information\n";
    cout << "5.  Delete Student\n";
    cout << "6.  Display Statistics\n";
    cout << "7.  Sort Students by GPA\n";
    cout << "8.  Search Students by Major\n";
    cout << "9.  Save Data to File\n";
    cout << "10. Load Data from File\n";
    cout << "0.  Exit\n";
    cout << setfill('=') << setw(60) << "" << setfill(' ') << endl;
    cout << "Enter your choice: ";
}

// ================================================================
// MAIN FUNCTION - Program Entry Point
// ================================================================

int main() {
    StudentManagementSystem sms;
    int choice;
    bool running = true;

    cout << "\n";
    cout << setfill('*') << setw(60) << "" << setfill(' ') << endl;
    cout << "***     WELCOME TO STUDENT MANAGEMENT SYSTEM     ***\n";
    cout << setfill('*') << setw(60) << "" << setfill(' ') << endl;
    cout << "\nThis system demonstrates:\n";
    cout << "- Problem Solving & Algorithm Design\n";
    cout << "- Data Types & Variables\n";
    cout << "- Control Structures (loops, conditions)\n";
    cout << "- Functions & Modular Programming\n";
    cout << "- Arrays & Dynamic Memory\n";
    cout << "- File I/O Operations\n";
    cout << "- Pointer Management\n";
    cout << "- Object-Oriented Programming\n";
    cout << setfill('*') << setw(60) << "" << setfill(' ') << endl;

    // Try to load existing data
    sms.loadFromFile();

    // Main program loop
    while (running) {
        displayMenu();
        cin >> choice;

        // Input validation
        while (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number: ";
            cin >> choice;
        }

        switch (choice) {
            case 1:
                sms.addStudent();
                break;
            case 2:
                sms.displayAllStudents();
                break;
            case 3:
                sms.searchStudent();
                break;
            case 4:
                sms.updateStudent();
                break;
            case 5:
                sms.deleteStudent();
                break;
            case 6:
                sms.displayStatistics();
                break;
            case 7:
                sms.sortByGPA();
                break;
            case 8:
                sms.searchByMajor();
                break;
            case 9:
                sms.saveToFile();
                break;
            case 10:
                sms.loadFromFile();
                break;
            case 0:
                cout << "\nDo you want to save data before exiting? (y/n): ";
                char saveChoice;
                cin >> saveChoice;
                if (saveChoice == 'y' || saveChoice == 'Y') {
                    sms.saveToFile();
                }
                cout << "\nThank you for using Student Management System!\n";
                cout << "Goodbye!\n\n";
                running = false;
                break;
            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

        if (running && choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    return 0;
}
