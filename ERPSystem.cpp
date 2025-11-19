#include "ERPSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <iomanip>
#include <cctype> // for isdigit checks

using namespace std;

// --- Helper to split strings by delimiter ---
vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

// Generate advanced dummy data with MULTIPLE courses per student
void ERPSystem::generateCSV(int count) {
    ofstream file("students.csv");
    if (!file.is_open()) return;

    // Updated Header: Contains specific columns for Current vs Previous
    file << "Name,RollNo,Branch,Year,CurrentCourses,PreviousCourses\n";
    
    for (int i = 0; i < count; i++) {
        string rNo, currentCoursesStr, prevCoursesStr;
        
        // Q2: Simulate different University standards
        bool isIIIT = (i % 2 == 0);

        if (isIIIT) {
            // IIIT Style: String Roll (MT2025...) + String Courses
            rNo = "MT" + to_string(202500 + i);
            // Generate 2 Current Courses
            currentCoursesStr = "CSE30" + to_string(i%5) + ";CSE32" + to_string(i%5);
            // Generate 2 Previous Courses with Grades (Format Code:Grade)
            prevCoursesStr = "CSE101:" + to_string(8.0 + (i%20)/10.0) + ";" +
                             "MTH201:" + to_string(7.5 + (i%25)/10.0);
        } else {
            // IIT Style: Integer Roll (2025...) + Integer Courses
            rNo = to_string(202500 + i);
            // Generate 2 Current Courses
            currentCoursesStr = "30" + to_string(i%5) + ";32" + to_string(i%5);
            // Generate 2 Previous Courses with Grades
            prevCoursesStr = "101:" + to_string(8.0 + (i%20)/10.0) + ";" +
                             "201:" + to_string(7.5 + (i%25)/10.0);
        }

        file << "Student" << i << "," 
             << rNo << "," 
             << (isIIIT ? "CSE" : "ECE") << "," 
             << "2025" << ","
             << currentCoursesStr << "," 
             << prevCoursesStr << "\n"; 
    }
    file.close();
    cout << "Generated 'students.csv' with " << count << " detailed records (Current & Previous courses).\n";
}

// Load data with Parsing Logic for Lists
void ERPSystem::loadFromCSV() {
    masterData.clear();
    sortedView.clear();
    courseIndex.clear();

    ifstream file("students.csv");
    string line, word;
    
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        vector<string> row;
        while (getline(ss, word, ',')) {
            row.push_back(word);
        }

        // We expect 6 columns: Name, RollNo, Branch, Year, CurrentCourses, PreviousCourses
        if (row.size() >= 6) {
            // Instantiate Student object
            StudentType s(row[0], row[1], row[2], stoi(row[3]));
            
            // 1. Parse Current Courses (Delimited by ';')
            // We assign Grade = 0.0 to indicate "Current/In-Progress"
            vector<string> currentList = split(row[4], ';');
            for (const string& code : currentList) {
                s.addCourse(code, 0.0f);
            }

            // 2. Parse Previous Courses (Delimited by ';' and then ':')
            // Format: "Code:Grade"
            vector<string> prevList = split(row[5], ';');
            for (const string& item : prevList) {
                size_t sep = item.find(':');
                if (sep != string::npos) {
                    string code = item.substr(0, sep);
                    float grade = stof(item.substr(sep + 1));
                    s.addCourse(code, grade);
                }
            }
            
            masterData.push_back(s);
        }
    }

    // Rebuild pointers and index
    for (auto& s : masterData) {
        sortedView.push_back(&s); // Q4: Store pointer for sorted view
        for(const auto& c : s.getCourses()) {
            // Q5: Build Index
            // Note: We index ALL courses. searchHighGrades will filter out the 0.0 grades later.
            courseIndex[c.code].push_back({c.grade, &s});
        }
    }
    cout << "Loaded " << masterData.size() << " records successfully.\n";
}

// Merge Logic
void ERPSystem::merge(vector<StudentType*>& left, vector<StudentType*>& right, vector<StudentType*>& result) {
    size_t i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i]->getRollNo() < right[j]->getRollNo()) {
            result.push_back(left[i++]);
        } else {
            result.push_back(right[j++]);
        }
    }
    while (i < left.size()) result.push_back(left[i++]);
    while (j < right.size()) result.push_back(right[j++]);
}

// Thread Logic
void ERPSystem::threadSort(vector<StudentType*>* subVec, int threadID) {
    auto start = chrono::high_resolution_clock::now();
    
    std::sort(subVec->begin(), subVec->end(), [](StudentType* a, StudentType* b) {
        return a->getRollNo() < b->getRollNo(); // Sort by Roll Number
    });

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    
    static mutex logMutex;
    lock_guard<mutex> lock(logMutex);
    cout << "[Thread " << threadID << "] Sorted " << subVec->size() 
         << " records in " << duration.count() << " ms.\n";
}

// Q3: Parallel Sort
void ERPSystem::performParallelSort() {
    if (sortedView.empty()) { cout << "No data.\n"; return; }

    cout << "\n=== Q3: Parallel Sorting (2 Threads) ===\n";

    size_t mid = sortedView.size() / 2;
    vector<StudentType*> leftPart(sortedView.begin(), sortedView.begin() + mid);
    vector<StudentType*> rightPart(sortedView.begin() + mid, sortedView.end());

    thread t1(&ERPSystem::threadSort, this, &leftPart, 1);
    thread t2(&ERPSystem::threadSort, this, &rightPart, 2);

    t1.join();
    t2.join();

    sortedView.clear();
    merge(leftPart, rightPart, sortedView);
    cout << "Merge Complete. Data is now sorted.\n";
}

// Standard views
void ERPSystem::showInsertionOrder() {
    cout << "\n--- Insertion Order (First 10) ---\n";
    int count = 0;
    for (auto& s : masterData) {
        if(count++ > 10) break;
        s.display();
    }
}

void ERPSystem::showSortedOrder() {
    cout << "\n--- Sorted Order (First 10) ---\n";
    int count = 0;
    for (auto* s : sortedView) {
        if(count++ > 10) break;
        s->display();
    }
}

// Q4 Advanced: Side-by-Side Comparison using Two Iterators
void ERPSystem::showSideBySideComparison() {
    cout << "\n==================================================================================\n";
    cout << "                        Q4: SIDE-BY-SIDE ITERATOR COMPARISON                       \n";
    cout << "==================================================================================\n";
    cout << "This proves we maintain TWO separate views (Iterators) on the SAME data.\n";
    cout << "Left: Insertion Order (masterData) | Right: Sorted Order (sortedView)\n";
    cout << "----------------------------------------------------------------------------------\n";
    cout << left << setw(40) << "INSERTION ORDER (Iterator 1)" << " | " << setw(40) << "SORTED ORDER (Iterator 2)" << endl;
    cout << "----------------------------------------------------------------------------------\n";

    int limit = 20; // Show first 20 for demo
    
    // Iterator 1: For Insertion Order
    auto itInsert = masterData.begin();
    
    // Iterator 2: For Sorted Order
    auto itSort = sortedView.begin();

    for (int i = 0; i < limit && itInsert != masterData.end() && itSort != sortedView.end(); ++i) {
        // Format Left Side (Insertion)
        string leftStr = itInsert->getRollNo() + " (" + itInsert->getName().substr(0, 8) + "...)";
        
        // Format Right Side (Sorted)
        string rightStr = (*itSort)->getRollNo() + " (" + (*itSort)->getName().substr(0, 8) + "...)";

        cout << left << setw(40) << leftStr << " | " << setw(40) << rightStr << endl;

        // Advance both iterators independently
        ++itInsert;
        ++itSort;
    }
    cout << "----------------------------------------------------------------------------------\n";
}

// Q5 Advanced: Search with Complexity Analysis
void ERPSystem::searchHighGrades(string courseCode) {
    cout << "\n=== Q5: Fast Search & Complexity Analysis ===\n";
    
    auto start = chrono::high_resolution_clock::now();
    
    // 1. Check Index (Map Lookup)
    if (courseIndex.find(courseCode) == courseIndex.end()) {
        cout << "Course '" << courseCode << "' not found in index.\n";
        return;
    }

    // 2. Retrieve bucket
    const auto& bucket = courseIndex[courseCode];
    bool found = false;
    
    cout << "Searching in bucket for course: " << courseCode << "...\n";
    for (const auto& entry : bucket) {
        // Ignore Grade 0.0 (Current Courses)
        if (entry.first >= 9.0) {
            cout << "MATCH: " << entry.second->getName() 
                 << " [" << entry.second->getRollNo() << "] "
                 << " Grade: " << entry.first << endl;
            found = true;
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, micro> duration = end - start;

    if(!found) cout << "No students with Grade >= 9 found in this course.\n";

    // Complexity Explanation
    cout << "\n------------------------------------------------\n";
    cout << "Performance Analysis:\n";
    cout << "------------------------------------------------\n";
    cout << "Total Students in DB  : " << masterData.size() << endl;
    cout << "Students in this Course: " << bucket.size() << endl;
    cout << "Search Time Taken     : " << duration.count() << " microseconds\n";
    cout << "Theoretical Complexity: O(log K) or O(1) to find the bucket.\n";
    cout << "Reasoning             : We used a Hash Map / Balanced Tree (std::map).\n";
    cout << "                        Instead of scanning all 3000 records (O(N)),\n";
    cout << "                        we jumped directly to the " << bucket.size() << " records\n";
    cout << "                        relevant to " << courseCode << ".\n";
    cout << "------------------------------------------------\n";
}

// --- NEW FEATURE 1: Search Student by Roll Number with Detail Categorization ---
void ERPSystem::searchStudentByRollNo(string rollNo) {
    cout << "\n=== Student Record Search ===\n";
    bool found = false;

    // Search in masterData (Insertion Order List)
    for (const auto& student : masterData) {
        if (student.getRollNo() == rollNo) {
            cout << "----------------------------------------\n";
            cout << "Name      : " << student.getName() << endl;
            cout << "Roll No   : " << student.getRollNo() << endl;
            cout << "----------------------------------------\n";
            
            const auto& courses = student.getCourses();
            
            cout << "\n--- [ CURRENT SEMESTER (In Progress) ] ---\n";
            bool hasCurrent = false;
            for (const auto& c : courses) {
                if (c.grade == 0.0f) { // Marker for current courses
                    cout << "- " << c.code << endl;
                    hasCurrent = true;
                }
            }
            if (!hasCurrent) cout << "(None)\n";

            cout << "\n--- [ PREVIOUS HISTORY (Graded) ] ---\n";
            cout << left << setw(15) << "Course Code" << setw(10) << "Grade" << endl;
            cout << "-------------------------\n";
            bool hasPrev = false;
            for (const auto& c : courses) {
                if (c.grade > 0.0f) {
                    cout << left << setw(15) << c.code << setw(10) << c.grade << endl;
                    hasPrev = true;
                }
            }
            if (!hasPrev) cout << "(None)\n";
            
            cout << "----------------------------------------\n";
            found = true;
            break; 
        }
    }

    if (!found) {
        cout << "Error: Student with Roll No " << rollNo << " not found.\n";
    }
}

// --- NEW FEATURE 2: Show All Courses (Separated by University Type) ---
void ERPSystem::showAllCourses() {
    if (courseIndex.empty()) {
        cout << "No courses indexed. Try loading data first.\n";
        return;
    }

    cout << "\n=== Available Courses (By University Type) ===\n";

    cout << "\n--- IIIT-Delhi Courses (Alphanumeric Codes) ---\n";
    bool iiitFound = false;
    for (const auto& pair : courseIndex) {
        // Check if first character is a letter (e.g., "C" in CSE101)
        if (isalpha(pair.first[0])) {
            cout << pair.first << " ";
            iiitFound = true;
        }
    }
    if (!iiitFound) cout << "(None)";

    cout << "\n\n--- IIT-Delhi Courses (Numeric Codes) ---\n";
    bool iitFound = false;
    for (const auto& pair : courseIndex) {
        // Check if first character is a digit (e.g., "1" in 101)
        if (isdigit(pair.first[0])) {
            cout << pair.first << " ";
            iitFound = true;
        }
    }
    if (!iitFound) cout << "(None)";
    cout << "\n\n==============================================\n";
}