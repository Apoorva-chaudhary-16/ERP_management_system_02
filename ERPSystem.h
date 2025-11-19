#ifndef ERPSYSTEM_H
#define ERPSYSTEM_H

#include "Student.h"
#include <vector>
#include <string>
#include <map>
#include <mutex>

using namespace std;

// We use string for CourseCodeType to support both "101" (IIT) and "CSE101" (IIIT)
// This satisfies Q2's requirement to handle different data types in a unified system.
using RollType = string;
using CourseType = string;
using StudentType = Student<RollType, CourseType>;

class ERPSystem {
private:
    vector<StudentType> masterData;           // Stores actual objects (Insertion Order)
    vector<StudentType*> sortedView;          // Stores pointers (Sorted Order) - No Data Copying
    
    // Q5: Index for fast search (Course Code -> List of Students)
    // Using a Map allows O(log N) or O(1) lookup depending on implementation
    map<CourseType, vector<pair<float, StudentType*>>> courseIndex;

    // Helper for merge sort
    void merge(vector<StudentType*>& left, vector<StudentType*>& right, vector<StudentType*>& result);
    
    // Helper for threading
    void threadSort(vector<StudentType*>* subVec, int threadID);

public:
    void generateCSV(int count);
    void loadFromCSV();
    void performParallelSort(); // Q3
    
    void showInsertionOrder();  // Q4: Standard View
    void showSortedOrder();     // Q4: Standard View
    void showSideBySideComparison(); // Q4: Advanced View (Parallel Iterators)
    
    void searchHighGrades(string courseCode); // Q5: With Complexity Analysis

    // --- NEW FEATURES ---
    void searchStudentByRollNo(string rollNo); // Search specific student details
    void showAllCourses();                     // List all IIT vs IIIT courses
};

#endif