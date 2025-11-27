/*
 * search_sort.c
 * Search and sorting algorithm implementations
 */

#include "student.h"

// Linear search by ID
void linear_search_by_id(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    int id;
    printf("\n=== LINEAR SEARCH BY ID ===\n");
    printf("Enter Student ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    int index = find_student_by_id(id);
    if (index != -1) {
        printf("\nStudent found:\n");
        display_student(&students[index]);
    } else {
        printf("\nStudent with ID %d not found.\n", id);
    }
}

// Linear search by name
void linear_search_by_name(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    char name[MAX_NAME_LEN];
    printf("\n=== LINEAR SEARCH BY NAME ===\n");
    printf("Enter Student Name to search: ");
    if (fgets(name, MAX_NAME_LEN, stdin) == NULL) {
        printf("ERROR: Failed to read name.\n");
        return;
    }
    name[strcspn(name, "\n")] = 0;
    
    int index = find_student_by_name(name);
    if (index != -1) {
        printf("\nStudent found:\n");
        display_student(&students[index]);
    } else {
        printf("\nStudent with name '%s' not found.\n", name);
    }
}

// Binary search by ID (requires sorted array)
void binary_search_by_id(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    // First, sort by ID
    printf("Sorting by ID for binary search...\n");
    bubble_sort_by_id();
    
    int id;
    printf("\n=== BINARY SEARCH BY ID ===\n");
    printf("Enter Student ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("ERROR: Invalid input.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();
    
    int left = 0, right = num_students - 1;
    int found = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (students[mid].id == id) {
            found = mid;
            break;
        } else if (students[mid].id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    if (found != -1) {
        printf("\nStudent found:\n");
        display_student(&students[found]);
    } else {
        printf("\nStudent with ID %d not found.\n", id);
    }
}

// Bubble Sort by ID
void bubble_sort_by_id(void) {
    for (int i = 0; i < num_students - 1; i++) {
        for (int j = 0; j < num_students - i - 1; j++) {
            if (students[j].id > students[j + 1].id) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort by Name
void bubble_sort_by_name(void) {
    for (int i = 0; i < num_students - 1; i++) {
        for (int j = 0; j < num_students - i - 1; j++) {
            if (strcasecmp(students[j].name, students[j + 1].name) > 0) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort by GPA
void bubble_sort_by_gpa(void) {
    for (int i = 0; i < num_students - 1; i++) {
        for (int j = 0; j < num_students - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

// Insertion Sort by ID
void insertion_sort_by_id(void) {
    for (int i = 1; i < num_students; i++) {
        Student key = students[i];
        int j = i - 1;
        
        while (j >= 0 && students[j].id > key.id) {
            students[j + 1] = students[j];
            j--;
        }
        students[j + 1] = key;
    }
}

// Insertion Sort by Name
void insertion_sort_by_name(void) {
    for (int i = 1; i < num_students; i++) {
        Student key = students[i];
        int j = i - 1;
        
        while (j >= 0 && strcasecmp(students[j].name, key.name) > 0) {
            students[j + 1] = students[j];
            j--;
        }
        students[j + 1] = key;
    }
}

// Insertion Sort by GPA
void insertion_sort_by_gpa(void) {
    for (int i = 1; i < num_students; i++) {
        Student key = students[i];
        int j = i - 1;
        
        while (j >= 0 && students[j].gpa < key.gpa) {
            students[j + 1] = students[j];
            j--;
        }
        students[j + 1] = key;
    }
}

// Sort menu
void sort_students(void) {
    if (num_students == 0) {
        printf("\nNo students in the system.\n");
        return;
    }
    
    printf("\n=== SORT STUDENTS ===\n");
    printf("1. Sort by ID (Bubble Sort)\n");
    printf("2. Sort by ID (Insertion Sort)\n");
    printf("3. Sort by Name (Bubble Sort)\n");
    printf("4. Sort by Name (Insertion Sort)\n");
    printf("5. Sort by GPA (Bubble Sort - Descending)\n");
    printf("6. Sort by GPA (Insertion Sort - Descending)\n");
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
            bubble_sort_by_id();
            printf("Students sorted by ID (Bubble Sort).\n");
            break;
        case 2:
            insertion_sort_by_id();
            printf("Students sorted by ID (Insertion Sort).\n");
            break;
        case 3:
            bubble_sort_by_name();
            printf("Students sorted by Name (Bubble Sort).\n");
            break;
        case 4:
            insertion_sort_by_name();
            printf("Students sorted by Name (Insertion Sort).\n");
            break;
        case 5:
            bubble_sort_by_gpa();
            printf("Students sorted by GPA (Bubble Sort - Descending).\n");
            break;
        case 6:
            insertion_sort_by_gpa();
            printf("Students sorted by GPA (Insertion Sort - Descending).\n");
            break;
        default:
            printf("ERROR: Invalid choice.\n");
            return;
    }
    
    display_all_students();
}

