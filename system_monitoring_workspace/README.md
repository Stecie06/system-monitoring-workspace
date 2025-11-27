# System Monitoring Workspace

A comprehensive collection of 4 projects demonstrating various programming concepts, including C programming, shell scripting, multi-threading, and system monitoring.

##  Projects Overview

### 1.  YouTube Video: 
**Youtube Link**: https://youtu.be/Ijbo7LQeVa8

### 2.  Project 2: System Monitoring Shell Script
- **Language**: Bash
- **Description**: Real-time system monitoring tool with CPU, memory, and disk usage tracking
- **Features**: Alert thresholds, logging, interactive menu, color-coded output
- **Run**: `./run_project.sh`

### 3.  Project 3: Student Management System
- **Language**: C
- **Description**: Complete student record management system with file persistence
- **Features**: Structures, file I/O, CRUD operations, GPA calculation, input validation
- **Run**: `gcc -o student_manager student_manager.c && ./student_manager`

### 4.  Project 4: Math Data Processing Engine
- **Language**: C  
- **Description**: Dynamic math operations using function pointers and dynamic memory
- **Features**: Function pointers, dynamic memory allocation, sorting algorithms, interactive menu
- **Run**: `gcc -o math_engine math_engine.c && ./math_engine`

### 5.  Project 5: Multi-threaded Web Scraper
- **Language**: C (pthreads)
- **Description**: Concurrent web scraping simulation using POSIX threads
- **Features**: pthreads, concurrent execution, thread synchronization, performance metrics
- **Run**: `gcc -pthread -o web_scraper web_scraper.c && ./web_scraper`

##  Learning Objectives Demonstrated

### C Programming
-  Structures and pointers
-  Function pointers
-  Dynamic memory allocation (malloc/realloc/free)
-  File I/O operations
-  POSIX threads (pthreads)
-  Error handling and validation

### Shell Scripting
-  Bash scripting
-  System monitoring
-  Process management
-  Logging and redirection
-  User interfaces

##  Quick Start

```bash
# Clone the repository
git clone https://github.com/stecie06/system-monitoring-workspace.git
cd system-monitoring-workspace

# Run individual projects
cd project2_system_monitor && ./run_project.sh
cd project3_student_management && gcc -o student_manager student_manager.c && ./student_manager
cd project4_math_engine && gcc -o math_engine math_engine.c && ./math_engine  

cd project5_web_scraper && gcc -pthread -o web_scraper web_scraper.c && ./web_scraper
