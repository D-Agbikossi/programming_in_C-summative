/*
 * menu.c
 * Menu and user interface functions
 */

#include "student.h"

// Clear input buffer
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Display main menu
void display_menu(void) {
    printf("\n");
    printf("========================================\n");
    printf("    STUDENT MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("1.  Add Student\n");
    printf("2.  Display All Students\n");
    printf("3.  Update Student\n");
    printf("4.  Delete Student\n");
    printf("5.  Search Students\n");
    printf("6.  Sort Students\n");
    printf("7.  Statistical Analysis\n");
    printf("8.  Generate Reports\n");
    printf("9.  Save Data to File\n");
    printf("10. Load Data from File\n");
    printf("0.  Exit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

// Get user choice
int get_choice(void) {
    int choice;
    if (scanf("%d", &choice) == 1) {
        clear_input_buffer();
        return choice;
    }
    clear_input_buffer();
    return -1;
}

// Search menu
void search_menu(void) {
    printf("\n=== SEARCH STUDENTS ===\n");
    printf("1. Linear Search by ID\n");
    printf("2. Linear Search by Name\n");
    printf("3. Binary Search by ID (requires sorted data)\n");
    printf("Enter choice: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    switch (choice) {
        case 1:
            linear_search_by_id();
            break;
        case 2:
            linear_search_by_name();
            break;
        case 3:
            binary_search_by_id();
            break;
        default:
            printf("ERROR: Invalid choice.\n");
    }
}

// Statistical analysis menu
void statistics_menu(void) {
    printf("\n=== STATISTICAL ANALYSIS ===\n");
    printf("1. Compute Class Average GPA\n");
    printf("2. Compute Median GPA\n");
    printf("3. Find Highest and Lowest GPA\n");
    printf("Enter choice: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    switch (choice) {
        case 1:
            compute_class_average();
            break;
        case 2:
            compute_median_gpa();
            break;
        case 3:
            find_highest_lowest_gpa();
            break;
        default:
            printf("ERROR: Invalid choice.\n");
    }
}

// Reports menu
void reports_menu(void) {
    printf("\n=== GENERATE REPORTS ===\n");
    printf("1. Top N Students Overall\n");
    printf("2. Top Student Per Course\n");
    printf("3. Course-wise Average GPA\n");
    printf("Enter choice: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    switch (choice) {
        case 1:
            top_n_students();
            break;
        case 2:
            top_student_per_course();
            break;
        case 3:
            course_wise_average();
            break;
        default:
            printf("ERROR: Invalid choice.\n");
    }
}

