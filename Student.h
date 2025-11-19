#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Helper struct to store course details
template <typename CourseCodeType>
struct Course {
    CourseCodeType code;
    float grade;
};

// Q1: Template class to handle various data types
template <typename RollType, typename CourseCodeType>
class Student {
private:
    string name;
    RollType rollNo;
    string branch;
    int startYear;
    vector<Course<CourseCodeType>> courses;

public:
    // Constructor
    Student(string n, RollType r, string b, int y) 
        : name(n), rollNo(r), branch(b), startYear(y) {}

    // Getters
    RollType getRollNo() const { return rollNo; }
    string getName() const { return name; }
    
    void addCourse(CourseCodeType code, float grade) {
        courses.push_back({code, grade});
    }

    const vector<Course<CourseCodeType>>& getCourses() const {
        return courses;
    }

    // Operator overload for sorting
    bool operator<(const Student& other) const {
        return rollNo < other.rollNo;
    }

    // Display function
    void display() const {
        cout << left << setw(20) << name 
             << setw(15) << rollNo 
             << setw(10) << branch 
             << setw(10) << startYear << " | Courses: " << courses.size() << endl;
    }
};

#endif