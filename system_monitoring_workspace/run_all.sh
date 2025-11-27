
**Create run_all.sh:**
```bash
#!/bin/bash

echo "========================================="
echo "   SYSTEM MONITORING WORKSPACE"
echo "========================================="
echo "This script will help you run all projects"
echo ""

echo "Please select a project to run:"
echo "1. System Monitoring Shell Script"
echo "2. Student Management System (C)"
echo "3. Math Data Processing Engine (C)"
echo "4. Web Scraper (Python)"
echo "5. Run ALL projects sequentially"
echo "6. Exit"
echo ""

read -p "Enter your choice (1-6): " choice

case $choice in
    1)
        cd project2_system_monitor
        ./run_project.sh
        ;;
    2)
        cd project3_student_management
        ./run_project.sh
        ;;
    3)
        cd project4_math_engine
        ./run_project.sh
        ;;
    4)
        cd project5_web_scraper
        ./run_project.sh
        ;;
    5)
        echo "Running all projects sequentially..."
        cd project2_system_monitor && ./run_project.sh
        cd ../project3_student_management && ./run_project.sh
        cd ../project4_math_engine && ./run_project.sh
        cd ../project5_web_scraper && ./run_project.sh
        ;;
    6)
        echo "Goodbye!"
        exit 0
        ;;
    *)
        echo "Invalid choice. Please run the script again."
        ;;
esac