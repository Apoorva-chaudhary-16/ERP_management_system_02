#include <iostream>
#include <fstream> // Added to check for file existence
#include "ERPSystem.h"

using namespace std;

int main() {
    ERPSystem erp;
    int choice;

    // Check if the CSV file already exists on the system
    ifstream checkFile("students.csv");
    
    if (checkFile.good()) {
        cout << "\n--------------------------------------------------\n";
        cout << "SYSTEM NOTICE: Found existing 'students.csv'.\n";
        cout << "Loading database from disk...\n";
        cout << "--------------------------------------------------\n";
        checkFile.close();
        erp.loadFromCSV();
    } else {
        cout << "\n--------------------------------------------------\n";
        cout << "SYSTEM NOTICE: No database found.\n";
        cout << "Generating new 'students.csv' with 3000 records...\n";
        cout << "--------------------------------------------------\n";
        erp.generateCSV(3000);
        erp.loadFromCSV();
    }

    do {
        cout << "\n========================================\n";
        cout << "      ADVANCED ERP SYSTEM (OOPD)        \n";
        cout << "========================================\n";
        cout << "1. [Q3] Regenerate & Overwrite Data (CSV)\n";
        cout << "2. [Q3] Perform Parallel Sort (2 Threads)\n";
        cout << "3. [Q4] View Standard Lists (Insertion/Sorted)\n";
        cout << "4. [Q4] Side-by-Side Comparison (Advanced Iterator)\n";
        cout << "5. [Q5] Fast Search (Grade >= 9)\n";
        cout << "6. Search Student Details (Courses/Grades)\n";
        cout << "7. List All Courses (IIIT-Delhi vs IIT-Delhi)\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "WARNING: This will overwrite the existing 'students.csv'.\n";
            erp.generateCSV(3000);
            erp.loadFromCSV();
            break;
        case 2:
            erp.performParallelSort();
            break;
        case 3:
            erp.showInsertionOrder();
            erp.showSortedOrder();
            break;
        case 4:
            erp.showSideBySideComparison();
            break;
        case 5: {
            string code;
            cout << "Enter Course Code (e.g., CSE101 for IIIT, 101 for IIT): ";
            cin >> code;
            erp.searchHighGrades(code);
            break;
        }
        case 6: {
            string rNo;
            cout << "Enter Student Roll No (e.g., MT202500 or 202501): ";
            cin >> rNo;
            erp.searchStudentByRollNo(rNo);
            break;
        }
        case 7:
            erp.showAllCourses();
            break;
        case 8: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 8);

    return 0;
}