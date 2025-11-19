University ERP System (Advanced C++ Project)

This project is a high-performance University ERP system designed to handle diverse data standards across different universities (e.g., IIIT-Delhi vs. IIT-Delhi). It demonstrates advanced C++ concepts including Templates, Multithreading, Data Abstraction, and STL Containers.

🚀 Features & Assignment Mapping

✅ Q1: Data Abstraction & Templates

Feature: A generic Student class (Student.h) that uses C++ Templates.

Implementation: Can store Roll Numbers as strings (e.g., "MT202500") or integers (e.g., 202501), and Course Codes as strings or numbers. This ensures a single class definition works for any university standard.

✅ Q2: Multi-University Support

Feature: Handling mixed data types in a single runtime environment.

Implementation: The system simulates a hybrid environment where some students follow IIIT-Delhi standards (Alphanumeric codes) and others follow IIT-Delhi standards (Numeric codes). The generateCSV function creates this mixed dataset automatically.

✅ Q3: Parallel Processing

Feature: Multithreaded Sorting.

Implementation: Reading 3000 records from a CSV and sorting them using 2 parallel threads.

Performance: Uses std::thread and std::mutex to sort partitions concurrently and merges them safely, avoiding race conditions.

✅ Q4: Memory Optimization & Iterators

Feature: Multiple Views without Data Copying.

Implementation:

Maintains Insertion Order (via masterData vector).

Maintains Sorted Order (via sortedView vector of pointers).

Advanced Feature: The "Side-by-Side Comparison" option demonstrates iterating through both views simultaneously, proving that no data is duplicated (only light-weight pointers are sorted).

✅ Q5: High-Performance Search

Feature: $O(1)$ / $O(\log N)$ Query Engine.

Implementation: Uses an Inverted Index (std::map<CourseCode, List>) to instantly find students with Grade >= 9.0.

Analysis: The system prints a real-time complexity analysis explaining why this approach beats a linear $O(N)$ scan.

📂 File Structure

Student.h: Template class definition. Handles data encapsulation.

ERPSystem.h: Header file defining the ERP logic, data structures, and threading prototypes.

ERPSystem.cpp: Core implementation. Contains CSV parsing, merge sort logic, threading, and search algorithms.

main.cpp: The interactive menu-driven interface.

Makefile: Automation script for compiling the project on Linux/WSL.

students.csv: The database file (auto-generated). Contains Name, RollNo, Branch, Year, Current Courses, and Previous Courses.

🛠️ How to Compile and Run

Prerequisites

A C++ compiler (g++)

Make utility (standard on Linux/WSL/Mac)

Steps

Compile the Project:
Open your terminal in the project directory and run:

make


Run the Application:

./erp


Clean Build (Optional):
To remove object files and the executable (keeps the CSV data):

make clean


📖 Usage Guide (Menu Options)

[Q3] Regenerate & Overwrite Data:

Generates a fresh students.csv with 3000 records.

Creates mixed data: IIIT-style (String IDs) and IIT-style (Int IDs).

Populates "Current Courses" and "Previous Courses" (with grades).

[Q3] Perform Parallel Sort:

Spawns 2 threads to sort the data by Roll Number.

Displays execution time for each thread.

[Q4] View Standard Lists:

Shows the first 10 records in order of entry vs. sorted order.

[Q4] Side-by-Side Comparison:

Advanced Demo: Prints two columns side-by-side.

Left Column: The data as it was read from CSV.

Right Column: The data sorted by Roll Number.

Proves two independent iterators are active simultaneously.

[Q5] Fast Search:

Enter a course code (e.g., CSE101 or 101).

Finds all students with Grade >= 9.0.

Displays technical complexity analysis.

Search Student Details:

Enter a specific Roll No (e.g., MT202500).

Shows Current Sem Courses (In Progress) separate from Previous History (Graded).

List All Courses:

Scans the database and categorizes available courses into "IIIT-Delhi" (Alphanumeric) and "IIT-Delhi" (Numeric) types.

⚙️ Technical Details

CSV Persistence: The system checks for students.csv on startup. If found, it loads it; otherwise, it generates it. make clean does not delete this file, allowing you to inspect the data manually.

Course Logic:

Current Courses: Stored with a placeholder grade of 0.0.

Previous Courses: Stored with actual grades (e.g., 9.5).
