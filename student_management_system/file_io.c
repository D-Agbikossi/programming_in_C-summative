/*
 * file_io.c
 * File input/output operations for persistent storage
 */

#include "student.h"

// Save data to file (binary format)
void save_to_file(void) {
    FILE *fp = fopen(FILENAME, "wb");
    if (fp == NULL) {
        printf("ERROR: Cannot open file for writing: %s\n", FILENAME);
        return;
    }
    
    // Write number of students first
    if (fwrite(&num_students, sizeof(int), 1, fp) != 1) {
        printf("ERROR: Failed to write student count.\n");
        fclose(fp);
        return;
    }
    
    // Write all student records
    if (num_students > 0) {
        if (fwrite(students, sizeof(Student), num_students, fp) != num_students) {
            printf("ERROR: Failed to write all student records.\n");
            fclose(fp);
            return;
        }
    }
    
    fclose(fp);
    printf("Data saved to %s successfully.\n", FILENAME);
}

// Load data from file (binary format)
void load_from_file(void) {
    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        // File doesn't exist yet, that's okay
        return;
    }
    
    // Read number of students
    int count;
    if (fread(&count, sizeof(int), 1, fp) != 1) {
        printf("ERROR: Failed to read student count from file.\n");
        fclose(fp);
        return;
    }
    
    if (count <= 0) {
        fclose(fp);
        return;
    }
    
    // Ensure we have enough capacity
    while (capacity < count) {
        expand_capacity();
    }
    
    // Read all student records
    if (fread(students, sizeof(Student), count, fp) != count) {
        printf("ERROR: Failed to read all student records from file.\n");
        fclose(fp);
        return;
    }
    
    num_students = count;
    fclose(fp);
}

// Initialize the system
void initialize_system(void) {
    capacity = 10;
    students = (Student *)malloc(capacity * sizeof(Student));
    if (students == NULL) {
        printf("ERROR: Memory allocation failed!\n");
        exit(1);
    }
    load_from_file();
    printf("System initialized. Loaded %d student(s) from file.\n", num_students);
}

// Cleanup and free memory
void cleanup_system(void) {
    save_to_file();
    if (students != NULL) {
        free(students);
        students = NULL;
    }
    printf("System cleaned up. Data saved.\n");
}

