/*
 * file_io.c
 * File input/output operations
 */

#include "math_engine.h"

// Load data from file
int load_from_file(const char *filename) {
    if (filename == NULL || strlen(filename) == 0) {
        print_error("Invalid filename");
        return 0;
    }
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        print_error("Cannot open file for reading");
        return 0;
    }
    
    // Clear existing dataset
    clear_dataset(&dataset);
    
    double value;
    int count = 0;
    char line[256];
    
    // Read values from file
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Skip empty lines and comments (lines starting with #)
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        
        // Try to parse as double
        if (sscanf(line, "%lf", &value) == 1) {
            if (!add_element(&dataset, value)) {
                print_error("Failed to add element from file");
                fclose(fp);
                return 0;
            }
            count++;
        }
    }
    
    fclose(fp);
    
    if (count > 0) {
        char msg[256];
        snprintf(msg, sizeof(msg), "Loaded %d values from %s", count, filename);
        print_success(msg);
        return 1;
    } else {
        print_error("No valid data found in file");
        return 0;
    }
}

// Save data to file
int save_to_file(const char *filename) {
    if (filename == NULL || strlen(filename) == 0) {
        print_error("Invalid filename");
        return 0;
    }
    
    if (is_empty(&dataset)) {
        print_error("Dataset is empty. Nothing to save.");
        return 0;
    }
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        print_error("Cannot open file for writing");
        return 0;
    }
    
    // Write header comment
    fprintf(fp, "# Dataset exported from Math and Data Processing Engine\n");
    fprintf(fp, "# Size: %d\n", dataset.size);
    fprintf(fp, "# Format: one value per line\n\n");
    
    // Write data
    for (int i = 0; i < dataset.size; i++) {
        fprintf(fp, "%.6f\n", dataset.data[i]);
    }
    
    fclose(fp);
    
    char msg[256];
    snprintf(msg, sizeof(msg), "Saved %d values to %s", dataset.size, filename);
    print_success(msg);
    return 1;
}

// Display file menu
void display_file_menu(void) {
    printf("\n=== File Operations ===\n");
    printf("1. Load data from file\n");
    printf("2. Save data to file\n");
    printf("3. Back to main menu\n");
    printf("Enter choice: ");
}

