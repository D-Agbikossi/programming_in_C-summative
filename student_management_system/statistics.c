/*
 * statistics.c
 * Statistical analysis and reporting functions
 */

#include "student.h"

// Compute class average GPA
void compute_class_average(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    float sum = 0.0;
    for (int i = 0; i < num_students; i++) {
        sum += students[i].gpa;
    }
    
    float average = sum / num_students;
    printf("\n=== CLASS AVERAGE GPA ===\n");
    printf("Average GPA: %.2f\n", average);
    printf("Total students: %d\n", num_students);
}

// Compute median GPA
void compute_median_gpa(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    // Create a temporary array for GPAs
    float *gpas = (float *)malloc(num_students * sizeof(float));
    if (gpas == NULL) {
        printf("ERROR: Memory allocation failed.\n");
        return;
    }
    
    for (int i = 0; i < num_students; i++) {
        gpas[i] = students[i].gpa;
    }
    
    // Sort GPAs (simple bubble sort)
    for (int i = 0; i < num_students - 1; i++) {
        for (int j = 0; j < num_students - i - 1; j++) {
            if (gpas[j] > gpas[j + 1]) {
                float temp = gpas[j];
                gpas[j] = gpas[j + 1];
                gpas[j + 1] = temp;
            }
        }
    }
    
    float median;
    if (num_students % 2 == 0) {
        median = (gpas[num_students / 2 - 1] + gpas[num_students / 2]) / 2.0;
    } else {
        median = gpas[num_students / 2];
    }
    
    printf("\n=== MEDIAN GPA ===\n");
    printf("Median GPA: %.2f\n", median);
    
    free(gpas);
}

// Find highest and lowest GPA
void find_highest_lowest_gpa(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    float highest = students[0].gpa;
    float lowest = students[0].gpa;
    int highest_idx = 0;
    int lowest_idx = 0;
    
    for (int i = 1; i < num_students; i++) {
        if (students[i].gpa > highest) {
            highest = students[i].gpa;
            highest_idx = i;
        }
        if (students[i].gpa < lowest) {
            lowest = students[i].gpa;
            lowest_idx = i;
        }
    }
    
    printf("\n=== HIGHEST AND LOWEST GPA ===\n");
    printf("Highest GPA: %.2f\n", highest);
    printf("Student:\n");
    display_student(&students[highest_idx]);
    
    printf("\nLowest GPA: %.2f\n", lowest);
    printf("Student:\n");
    display_student(&students[lowest_idx]);
}

// Display top N students
void top_n_students(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    int n;
    printf("\n=== TOP N STUDENTS ===\n");
    printf("Enter number of top students to display: ");
    if (scanf("%d", &n) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    if (n <= 0) {
        printf("ERROR: Number must be positive.\n");
        return;
    }
    
    if (n > num_students) {
        n = num_students;
        printf("Only %d students available. Displaying all.\n", num_students);
    }
    
    // Sort by GPA (descending)
    bubble_sort_by_gpa();
    
    printf("\nTop %d Students (by GPA):\n", n);
    for (int i = 0; i < n; i++) {
        printf("\nRank %d:\n", i + 1);
        display_student(&students[i]);
    }
}

// Top student per course
void top_student_per_course(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    printf("\n=== TOP STUDENT PER COURSE ===\n");
    
    // Get unique courses
    char courses[100][MAX_COURSE_LEN];
    int num_courses = 0;
    
    for (int i = 0; i < num_students; i++) {
        int found = 0;
        for (int j = 0; j < num_courses; j++) {
            if (strcasecmp(students[i].course, courses[j]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            strncpy(courses[num_courses], students[i].course, MAX_COURSE_LEN - 1);
            courses[num_courses][MAX_COURSE_LEN - 1] = '\0';
            num_courses++;
        }
    }
    
    // Find top student for each course
    for (int c = 0; c < num_courses; c++) {
        float max_gpa = -1.0;
        int top_idx = -1;
        
        for (int i = 0; i < num_students; i++) {
            if (strcasecmp(students[i].course, courses[c]) == 0) {
                if (students[i].gpa > max_gpa) {
                    max_gpa = students[i].gpa;
                    top_idx = i;
                }
            }
        }
        
        if (top_idx != -1) {
            printf("\nCourse: %s\n", courses[c]);
            printf("Top Student:\n");
            display_student(&students[top_idx]);
        }
    }
}

// Course-wise average GPA
void course_wise_average(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    printf("\n=== COURSE-WISE AVERAGE GPA ===\n");
    
    // Get unique courses
    char courses[100][MAX_COURSE_LEN];
    int num_courses = 0;
    
    for (int i = 0; i < num_students; i++) {
        int found = 0;
        for (int j = 0; j < num_courses; j++) {
            if (strcasecmp(students[i].course, courses[j]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            strncpy(courses[num_courses], students[i].course, MAX_COURSE_LEN - 1);
            courses[num_courses][MAX_COURSE_LEN - 1] = '\0';
            num_courses++;
        }
    }
    
    // Calculate average for each course
    for (int c = 0; c < num_courses; c++) {
        float sum = 0.0;
        int count = 0;
        
        for (int i = 0; i < num_students; i++) {
            if (strcasecmp(students[i].course, courses[c]) == 0) {
                sum += students[i].gpa;
                count++;
            }
        }
        
        if (count > 0) {
            float avg = sum / count;
            printf("Course: %s\n", courses[c]);
            printf("  Average GPA: %.2f\n", avg);
            printf("  Number of students: %d\n\n", count);
        }
    }
}

