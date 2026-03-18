# STUDENT MANAGEMENT SYSTEM - USER MANUAL

## Table of Contents
1. Getting Started
2. Menu Options Explained
3. Step-by-Step Tutorials
4. Troubleshooting
5. Tips and Best Practices

---

## 1. GETTING STARTED

### System Requirements
- C++ compiler (g++ or equivalent)
- Linux/Mac/Windows OS
- Basic command line knowledge

### Installation
1. Download the `student_management_system.cpp` file
2. Open terminal/command prompt
3. Navigate to the file location
4. Compile: `g++ -o student_system student_management_system.cpp -std=c++11`
5. Run: `./student_system`

### First Time Setup
- On first run, the system creates a fresh database
- You can start adding students immediately
- Data can be saved for future sessions

---

## 2. MENU OPTIONS EXPLAINED

### Main Menu
```
1.  Add New Student          - Register a new student
2.  Display All Students     - View complete student list
3.  Search Student by ID     - Find specific student details
4.  Update Student Info      - Modify existing records
5.  Delete Student           - Remove a student record
6.  Display Statistics       - View system analytics
7.  Sort Students by GPA     - Arrange by academic performance
8.  Search by Major          - Find students in specific major
9.  Save Data to File        - Store data permanently
10. Load Data from File      - Retrieve saved data
0.  Exit                     - Close the application
```

---

## 3. STEP-BY-STEP TUTORIALS

### Tutorial 1: Adding Your First Student

**Step 1:** Launch the program
```bash
./student_system
```

**Step 2:** Select option `1` (Add New Student)

**Step 3:** Enter student details:
```
Enter Student ID: 1001
Enter Name: Alice Johnson
Enter Age: 20
Enter Major: Computer Science
```

**Step 4:** Enter course information:
```
Enter number of courses: 3
Course 1 grade (0-100): 85
Course 2 grade (0-100): 90
Course 3 grade (0-100): 88
```

**Step 5:** Confirmation
- System calculates GPA automatically
- Student added successfully message appears

**Result:** Student is now in the system!

---

### Tutorial 2: Viewing All Students

**Purpose:** See all registered students at once

**Steps:**
1. From main menu, select `2`
2. A formatted table displays:
   - Student ID
   - Name
   - Age
   - Major
   - GPA
   - Performance Level

**Example Output:**
```
ID        Name                Age     Major               GPA      Performance    
--------------------------------------------------------------------------------
1001      Alice Johnson       20      Computer Science    3.41     Good          
1002      Bob Smith          21      Mathematics         3.67     Excellent     
```

---

### Tutorial 3: Searching for a Student

#### By ID (Option 3)

**Steps:**
1. Select `3` from menu
2. Enter Student ID (e.g., 1001)
3. System displays complete student record

**Use Case:** Quick lookup when you know the ID

#### By Major (Option 8)

**Steps:**
1. Select `8` from menu
2. Enter major name (e.g., "Computer Science")
3. System displays all students in that major

**Use Case:** Finding all students in a specific program

---

### Tutorial 4: Updating Student Information

**Scenario:** Student changed their major

**Steps:**
1. Select `4` (Update Student)
2. Enter Student ID: `1001`
3. Choose what to update:
   ```
   1. Name
   2. Age
   3. Major
   4. Course Grades
   ```
4. For major change, select `3`
5. Enter new major: `Data Science`
6. Confirmation message appears

**Note:** GPA remains unchanged unless you update course grades

---

### Tutorial 5: Understanding Statistics

**Purpose:** Get overview of all students' performance

**Steps:**
1. Select `6` (Display Statistics)
2. View comprehensive report:

**Statistics Shown:**
- Total number of students
- Average GPA across all students
- Highest GPA in system
- Lowest GPA in system
- Performance distribution:
  - Excellent (≥ 3.5)
  - Good (≥ 3.0)
  - Average (≥ 2.5)
  - Poor (< 2.5)

**Example:**
```
Total Students: 25
Average GPA: 3.23
Highest GPA: 3.98
Lowest GPA: 2.15

Performance Distribution:
  Excellent (GPA >= 3.5): 8
  Good (GPA >= 3.0): 10
  Average (GPA >= 2.5): 5
  Poor (GPA < 2.5): 2
```

---

### Tutorial 6: Sorting Students

**Purpose:** Rank students by academic performance

**Steps:**
1. Select `7` (Sort Students by GPA)
2. System automatically sorts (highest to lowest)
3. Sorted list displays immediately

**Benefits:**
- Identify top performers
- See GPA distribution
- Award scholarships to top students

---

### Tutorial 7: Saving Your Work

**IMPORTANT:** Always save before exiting!

**Method 1: Manual Save**
1. Select `9` (Save Data to File)
2. Confirmation: "Data saved successfully"
3. File created: `students_data.txt`

**Method 2: Save on Exit**
1. Select `0` (Exit)
2. Prompt: "Do you want to save? (y/n)"
3. Type `y` and press Enter
4. Data saved automatically

**What Gets Saved:**
- All student records
- Current GPA calculations
- Number of courses per student

---

### Tutorial 8: Loading Previous Data

**Purpose:** Continue from where you left off

**Automatic Loading:**
- System loads saved data on startup automatically
- Message: "Data loaded successfully! X students loaded."

**Manual Loading:**
- Select `10` (Load Data from File)
- Useful if you want to reload after making changes

**Note:** Loading overwrites current session data!

---

## 4. TROUBLESHOOTING

### Problem: "Student ID already exists"
**Cause:** Trying to add student with duplicate ID  
**Solution:** Use a different, unique ID number

### Problem: "Invalid grade! Enter again"
**Cause:** Grade entered is not between 0-100  
**Solution:** Enter a valid grade (0-100)

### Problem: "No previous data found"
**Cause:** First time running or data file deleted  
**Solution:** This is normal! Start adding students

### Problem: "Error opening file"
**Cause:** File permissions or disk space issue  
**Solution:** Check write permissions in current directory

### Problem: Program crashes on input
**Cause:** Invalid input type (e.g., text instead of number)  
**Solution:** System validates input; just re-enter correctly

---

## 5. TIPS AND BEST PRACTICES

### Student ID Management
✅ Use sequential IDs (1001, 1002, 1003...)  
✅ Or use meaningful IDs (year + number: 2024001)  
❌ Don't reuse deleted IDs immediately

### Entering Names
✅ Use full names: "John Michael Smith"  
✅ Include middle names if needed  
❌ Avoid special characters: @, #, $

### Grade Entry
✅ Double-check grades before entering  
✅ Use whole numbers (85, 90) or decimals (85.5)  
✅ Remember: Grades affect GPA calculation

### Data Management
✅ Save frequently (after major changes)  
✅ Backup `students_data.txt` regularly  
✅ Keep records of deleted students separately

### Performance Tips
✅ Sort by GPA before generating reports  
✅ Use "Search by Major" for department-specific data  
✅ Check statistics regularly to monitor trends

### Major Naming
✅ Use consistent capitalization  
✅ Use full names: "Computer Science" not "CS"  
✅ Be consistent: "Math" vs "Mathematics"

---

## QUICK REFERENCE CARD

| Task | Menu Option |
|------|-------------|
| Add student | 1 |
| View all | 2 |
| Find by ID | 3 |
| Update info | 4 |
| Delete | 5 |
| Statistics | 6 |
| Sort by GPA | 7 |
| Find by major | 8 |
| Save | 9 |
| Load | 10 |
| Exit | 0 |

---

## KEYBOARD SHORTCUTS

- **Enter**: Confirm input
- **Ctrl+C**: Force quit (loses unsaved data)
- **Ctrl+Z**: Pause (Unix/Linux)

---

## GPA CONVERSION TABLE

| Percentage | GPA (4.0 scale) | Performance |
|-----------|-----------------|-------------|
| 95-100 | 3.8-4.0 | Excellent |
| 88-94 | 3.5-3.79 | Excellent |
| 80-87 | 3.2-3.49 | Good |
| 75-79 | 3.0-3.19 | Good |
| 70-74 | 2.8-2.99 | Average |
| 63-69 | 2.5-2.79 | Average |
| Below 63 | Below 2.5 | Poor |

---

## SUPPORT AND FEEDBACK

For issues or suggestions:
1. Review this manual
2. Check README.md for technical details
3. Review source code comments
4. Test with sample data using demo.sh

---

**Last Updated:** February 2026  
**Version:** 1.0  
**Platform:** Cross-platform C++11
