/*
 * student.c
 * Student CRUD operations and validation functions
 */

#include "student.h"

// Global variables definition
Student *students = NULL;
int num_students = 0;
int capacity = 0;

// Expand capacity if needed
void expand_capacity(void) {
    if (num_students >= capacity) {
        capacity *= 2;
        students = (Student *)realloc(students, capacity * sizeof(Student));
        if (students == NULL) {
            printf("ERROR: Memory reallocation failed!\n");
            exit(1);
        }
    }
}

// Validate student ID (must be unique and positive)
int validate_id(int id) {
    if (id <= 0) {
        printf("ERROR: Student ID must be a positive number.\n");
        return 0;
    }
    
    for (int i = 0; i < num_students; i++) {
        if (students[i].id == id) {
            printf("ERROR: Student ID %d already exists.\n", id);
            return 0;
        }
    }
    return 1;
}

// Validate age
int validate_age(int age) {
    if (age < 1 || age > 150) {
        printf("ERROR: Age must be between 1 and 150.\n");
        return 0;
    }
    return 1;
}

// Validate grade
int validate_grade(float grade) {
    if (grade < MIN_GRADE || grade > MAX_GRADE) {
        printf("ERROR: Grade must be between %d and %d.\n", MIN_GRADE, MAX_GRADE);
        return 0;
    }
    return 1;
}

// Calculate GPA for a student
void calculate_gpa(Student *s) {
    if (s->num_subjects == 0) {
        s->gpa = 0.0;
        return;
    }
    
    float sum = 0.0;
    for (int i = 0; i < s->num_subjects; i++) {
        sum += s->grades[i];
    }
    s->gpa = sum / s->num_subjects;
}

// Add a new student
int add_student(void) {
    Student new_student;
    
    printf("\n=== ADD NEW STUDENT ===\n");
    
    // Get ID
    printf("Enter Student ID: ");
    if (scanf("%d", &new_student.id) != 1) {
        printf("ERROR: Invalid input for ID.\n");
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    
    if (!validate_id(new_student.id)) {
        return 0;
    }
    
    // Get Name
    printf("Enter Name: ");
    if (fgets(new_student.name, MAX_NAME_LEN, stdin) == NULL) {
        printf("ERROR: Failed to read name.\n");
        return 0;
    }
    new_student.name[strcspn(new_student.name, "\n")] = 0;
    
    if (strlen(new_student.name) == 0) {
        printf("ERROR: Name cannot be empty.\n");
        return 0;
    }
    
    // Get Age
    printf("Enter Age: ");
    if (scanf("%d", &new_student.age) != 1) {
        printf("ERROR: Invalid input for age.\n");
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    
    if (!validate_age(new_student.age)) {
        return 0;
    }
    
    // Get Course
    printf("Enter Course: ");
    if (fgets(new_student.course, MAX_COURSE_LEN, stdin) == NULL) {
        printf("ERROR: Failed to read course.\n");
        return 0;
    }
    new_student.course[strcspn(new_student.course, "\n")] = 0;
    
    if (strlen(new_student.course) == 0) {
        printf("ERROR: Course cannot be empty.\n");
        return 0;
    }
    
    // Get Grades
    printf("Enter number of subjects (max %d): ", MAX_SUBJECTS);
    if (scanf("%d", &new_student.num_subjects) != 1) {
        printf("ERROR: Invalid input for number of subjects.\n");
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    
    if (new_student.num_subjects < 1 || new_student.num_subjects > MAX_SUBJECTS) {
        printf("ERROR: Number of subjects must be between 1 and %d.\n", MAX_SUBJECTS);
        return 0;
    }
    
    printf("Enter grades for %d subjects:\n", new_student.num_subjects);
    for (int i = 0; i < new_student.num_subjects; i++) {
        printf("  Subject %d: ", i + 1);
        if (scanf("%f", &new_student.grades[i]) != 1) {
            printf("ERROR: Invalid input for grade.\n");
            clear_input_buffer();
            return 0;
        }
        clear_input_buffer();
        
        if (!validate_grade(new_student.grades[i])) {
            return 0;
        }
    }
    
    // Calculate GPA
    calculate_gpa(&new_student);
    
    // Add to array
    expand_capacity();
    students[num_students] = new_student;
    num_students++;
    
    printf("\nStudent added successfully!\n");
    printf("Calculated GPA: %.2f\n", new_student.gpa);
    
    return 1;
}

// Display a single student
void display_student(const Student *s) {
    if (s == NULL) {
        printf("ERROR: Invalid student pointer.\n");
        return;
    }
    
    printf("\n----------------------------------------\n");
    printf("Student ID:     %d\n", s->id);
    printf("Name:           %s\n", s->name);
    printf("Age:            %d\n", s->age);
    printf("Course:         %s\n", s->course);
    printf("Number of Subjects: %d\n", s->num_subjects);
    printf("Grades:         ");
    for (int i = 0; i < s->num_subjects; i++) {
        printf("%.2f", s->grades[i]);
        if (i < s->num_subjects - 1) printf(", ");
    }
    printf("\n");
    printf("GPA:            %.2f\n", s->gpa);
    printf("----------------------------------------\n");
}

// Display all students
void display_all_students(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    printf("\n=== ALL STUDENTS ===\n");
    printf("Total students: %d\n\n", num_students);
    
    for (int i = 0; i < num_students; i++) {
        printf("Student %d:\n", i + 1);
        display_student(&students[i]);
    }
}

// Find student by ID (returns index or -1)
int find_student_by_id(int id) {
    for (int i = 0; i < num_students; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Find student by name (returns index or -1)
int find_student_by_name(const char *name) {
    for (int i = 0; i < num_students; i++) {
        if (strcasecmp(students[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Update student information
void update_student(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    int id;
    printf("\n=== UPDATE STUDENT ===\n");
    printf("Enter Student ID to update: ");
    if (scanf("%d", &id) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    int index = find_student_by_id(id);
    if (index == -1) {
        printf("ERROR: Student with ID %d not found.\n", id);
        return;
    }
    
    Student *s = &students[index];
    printf("\nCurrent information:\n");
    display_student(s);
    
    printf("\nEnter new information (press Enter to keep current value):\n");
    
    // Update Name
    char temp[MAX_NAME_LEN];
    printf("Enter new Name [%s]: ", s->name);
    if (fgets(temp, MAX_NAME_LEN, stdin) != NULL && strlen(temp) > 1) {
        temp[strcspn(temp, "\n")] = 0;
        if (strlen(temp) > 0) {
            strncpy(s->name, temp, MAX_NAME_LEN - 1);
            s->name[MAX_NAME_LEN - 1] = '\0';
        }
    }
    
    // Update Age
    printf("Enter new Age [%d]: ", s->age);
    char age_str[20];
    if (fgets(age_str, sizeof(age_str), stdin) != NULL && strlen(age_str) > 1) {
        int new_age = atoi(age_str);
        if (new_age > 0 && validate_age(new_age)) {
            s->age = new_age;
        }
    }
    
    // Update Course
    printf("Enter new Course [%s]: ", s->course);
    if (fgets(temp, MAX_COURSE_LEN, stdin) != NULL && strlen(temp) > 1) {
        temp[strcspn(temp, "\n")] = 0;
        if (strlen(temp) > 0) {
            strncpy(s->course, temp, MAX_COURSE_LEN - 1);
            s->course[MAX_COURSE_LEN - 1] = '\0';
        }
    }
    
    // Update Grades
    printf("Update grades? (y/n): ");
    char choice;
    scanf(" %c", &choice);
    clear_input_buffer();
    
    if (choice == 'y' || choice == 'Y') {
        printf("Enter number of subjects (max %d): ", MAX_SUBJECTS);
        int num_subjects;
        if (scanf("%d", &num_subjects) == 1 && num_subjects >= 1 && num_subjects <= MAX_SUBJECTS) {
            s->num_subjects = num_subjects;
            printf("Enter grades for %d subjects:\n", num_subjects);
            for (int i = 0; i < num_subjects; i++) {
                printf("  Subject %d: ", i + 1);
                float grade;
                if (scanf("%f", &grade) == 1 && validate_grade(grade)) {
                    s->grades[i] = grade;
                }
            }
            clear_input_buffer();
            calculate_gpa(s);
        } else {
            clear_input_buffer();
        }
    }
    
    printf("\nStudent updated successfully!\n");
    printf("Updated GPA: %.2f\n", s->gpa);
}

// Delete a student
void delete_student(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    int id;
    printf("\n=== DELETE STUDENT ===\n");
    printf("Enter Student ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    int index = find_student_by_id(id);
    if (index == -1) {
        printf("ERROR: Student with ID %d not found.\n", id);
        return;
    }
    
    printf("\nStudent to be deleted:\n");
    display_student(&students[index]);
    
    printf("Are you sure you want to delete this student? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    clear_input_buffer();
    
    if (confirm == 'y' || confirm == 'Y') {
        // Shift all elements after index to the left
        for (int i = index; i < num_students - 1; i++) {
            students[i] = students[i + 1];
        }
        num_students--;
        printf("Student deleted successfully!\n");
    } else {
        printf("Deletion cancelled.\n");
    }
}

