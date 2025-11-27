# Student Management System using Structures

A comprehensive C program that manages student records with dynamic memory allocation, file-based persistent storage, CRUD operations, search and sorting algorithms, and statistical analysis capabilities.

## Features

### Dynamic Data Management
- **Structures**: Uses `Student` structure to store:
  - ID, Name, Age, Course
  - Grades array (up to 10 subjects)
  - GPA (automatically calculated)
- **Dynamic Memory Allocation**: Uses `malloc`, `realloc`, and `free` to handle variable number of records at runtime
- **Automatic Capacity Expansion**: System automatically expands memory as needed

### Persistent Storage
- **Binary File I/O**: Saves and loads data from `students.dat` (binary format)
- **Data Integrity**: Handles file read/write errors gracefully
- **Automatic Saving**: Data is saved after each modification operation

### CRUD Operations
- **Create**: Add new student records with validation
- **Read**: Display individual or all student records
- **Update**: Modify existing student information
- **Delete**: Remove student records with confirmation

### Search Algorithms
- **Linear Search by ID**: Sequential search through unsorted data
- **Linear Search by Name**: Case-insensitive name search
- **Binary Search by ID**: Efficient search on sorted data (automatically sorts before searching)

### Sorting Algorithms
- **Bubble Sort**: Implemented for ID, Name, and GPA
- **Insertion Sort**: Implemented for ID, Name, and GPA
- **Sorting Options**:
  - Sort by ID (ascending)
  - Sort by Name (alphabetical)
  - Sort by GPA (descending)

### Statistical and Analytical Features
- **Class Average GPA**: Computes average GPA across all students
- **Median GPA**: Calculates median GPA value
- **Highest/Lowest GPA**: Identifies students with extreme GPA values
- **Top N Students**: Displays top performers overall
- **Top Student Per Course**: Finds best student in each course
- **Course-wise Average GPA**: Calculates average GPA for each course

### Error Handling and Validation
- **Input Validation**:
  - Validates student ID (must be unique and positive)
  - Validates age (1-150 range)
  - Validates grades (0-100 range)
  - Validates number of subjects (1-10)
- **Error Messages**: Clear, user-friendly error messages
- **File Error Handling**: Graceful handling of file I/O errors
- **Memory Error Handling**: Checks for allocation failures

### User Interface
- **Menu-Driven Interface**: Easy-to-navigate text menu
- **Sub-menus**: Organized sub-menus for search, sort, statistics, and reports
- **Clear Display**: Formatted output for better readability

## Requirements

- **Compiler**: GCC or any C compiler supporting C99 standard
- **Operating System**: Any system with a C compiler (Linux, Windows, macOS)
- **Standard Libraries**: stdio.h, stdlib.h, string.h, ctype.h

## Project Structure

The project is organized into modular source files:

```
student_management_system/
├── student.h           # Header file with structures and function prototypes
├── main.c              # Main program entry point
├── student.c           # Student CRUD operations and validation
├── file_io.c           # File input/output operations
├── search_sort.c       # Search and sorting algorithms
├── statistics.c        # Statistical analysis functions
├── menu.c              # Menu and user interface functions
├── Makefile            # Build automation
├── README.md           # This file
└── students.dat        # Data file (created automatically)
```

## Compilation

Compile all source files together:
```bash
gcc -Wall -Wextra -std=c99 -o student_management main.c student.c file_io.c search_sort.c statistics.c menu.c
```

Or compile individually and link:
```bash
gcc -Wall -Wextra -std=c99 -c main.c
gcc -Wall -Wextra -std=c99 -c student.c
gcc -Wall -Wextra -std=c99 -c file_io.c
gcc -Wall -Wextra -std=c99 -c search_sort.c
gcc -Wall -Wextra -std=c99 -c statistics.c
gcc -Wall -Wextra -std=c99 -c menu.c
gcc -o student_management main.o student.o file_io.o search_sort.o statistics.o menu.o
```

## Usage

### Running the Program

```bash
./student_management
```

### Main Menu Options

1. **Add Student** - Add a new student record
2. **Display All Students** - Show all student records
3. **Update Student** - Modify existing student information
4. **Delete Student** - Remove a student record
5. **Search Students** - Search for students (sub-menu)
6. **Sort Students** - Sort records (sub-menu)
7. **Statistical Analysis** - View statistics (sub-menu)
8. **Generate Reports** - Generate analytical reports (sub-menu)
9. **Save Data to File** - Manually save data
10. **Load Data from File** - Manually load data
0. **Exit** - Exit program (auto-saves)

### Search Menu (Option 5)

1. Linear Search by ID
2. Linear Search by Name
3. Binary Search by ID (automatically sorts data first)

### Sort Menu (Option 6)

1. Sort by ID (Bubble Sort)
2. Sort by ID (Insertion Sort)
3. Sort by Name (Bubble Sort)
4. Sort by Name (Insertion Sort)
5. Sort by GPA (Bubble Sort - Descending)
6. Sort by GPA (Insertion Sort - Descending)

### Statistical Analysis Menu (Option 7)

1. Compute Class Average GPA
2. Compute Median GPA
3. Find Highest and Lowest GPA

### Reports Menu (Option 8)

1. Top N Students Overall
2. Top Student Per Course
3. Course-wise Average GPA

## Module Descriptions

### student.h
- Contains structure definitions (`Student`)
- Defines constants (MAX_NAME_LEN, MAX_SUBJECTS, etc.)
- Declares all function prototypes
- Exports global variable declarations

### main.c
- Contains the `main()` function
- Program entry point
- Handles main menu loop and user interaction

### student.c
- Student CRUD operations (Create, Read, Update, Delete)
- Input validation functions
- GPA calculation
- Student display functions
- Memory management (expand_capacity)

### file_io.c
- File save/load operations
- System initialization (`initialize_system()`)
- System cleanup (`cleanup_system()`)
- Binary file I/O operations

### search_sort.c
- Linear search implementations (by ID, by Name)
- Binary search implementation (by ID)
- Bubble sort implementations (by ID, Name, GPA)
- Insertion sort implementations (by ID, Name, GPA)
- Sort menu function

### statistics.c
- Class average GPA calculation
- Median GPA calculation
- Highest/lowest GPA finder
- Top N students report
- Top student per course
- Course-wise average GPA

### menu.c
- Main menu display
- Sub-menus (search, statistics, reports)
- User input handling
- Input buffer clearing

## Data File Format

The program uses binary file format (`students.dat`) for efficient storage:
- First 4 bytes: Integer count of students
- Followed by: Array of Student structures

## Example Usage

### Adding a Student

```
1. Select option 1 (Add Student)
2. Enter Student ID: 1001
3. Enter Name: John Doe
4. Enter Age: 20
5. Enter Course: Computer Science
6. Enter number of subjects: 5
7. Enter grades: 85, 90, 88, 92, 87
8. GPA is automatically calculated: 88.40
```

### Searching for a Student

```
1. Select option 5 (Search Students)
2. Select option 1 (Linear Search by ID)
3. Enter Student ID: 1001
4. Student information is displayed
```

### Generating Reports

```
1. Select option 8 (Generate Reports)
2. Select option 1 (Top N Students Overall)
3. Enter number: 5
4. Top 5 students by GPA are displayed
```

## Algorithm Details

### Bubble Sort
- Time Complexity: O(n²)
- Space Complexity: O(1)
- Stable: Yes
- Used for: ID, Name, GPA sorting

### Insertion Sort
- Time Complexity: O(n²) worst case, O(n) best case
- Space Complexity: O(1)
- Stable: Yes
- Used for: ID, Name, GPA sorting

### Linear Search
- Time Complexity: O(n)
- Space Complexity: O(1)
- Used for: ID and Name searching

### Binary Search
- Time Complexity: O(log n)
- Space Complexity: O(1)
- Requires: Sorted data
- Used for: ID searching (after sorting)

## GPA Calculation

GPA is automatically calculated when:
- A new student is added
- Student grades are updated

Formula:
```
GPA = (Sum of all grades) / (Number of subjects)
```

## Data Validation Rules

- **Student ID**: Must be positive integer, must be unique
- **Name**: Cannot be empty
- **Age**: Must be between 1 and 150
- **Course**: Cannot be empty
- **Number of Subjects**: Must be between 1 and 10
- **Grades**: Must be between 0 and 100

## Error Handling

The program handles various error conditions:
- Invalid user input
- Duplicate student IDs
- File I/O errors
- Memory allocation failures
- Out-of-range values

All errors display clear, user-friendly messages.

## Notes

- Data is automatically saved after each modification (add, update, delete)
- Data is automatically loaded when the program starts
- The program uses case-insensitive string comparison for names and courses
- Binary file format ensures efficient storage and fast loading
- Memory is dynamically allocated and automatically managed

## Author

Denaton Agbikossi

