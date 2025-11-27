/*
 * data_management.c
 * Dynamic memory management for datasets
 */

#include "math_engine.h"

// Global dataset
Dataset dataset = {NULL, 0, 0};

// Create a new dataset with initial capacity
Dataset* create_dataset(int initial_capacity) {
    Dataset *ds = (Dataset*)malloc(sizeof(Dataset));
    if (ds == NULL) {
        print_error("Memory allocation failed for dataset structure");
        return NULL;
    }
    
    ds->capacity = (initial_capacity > 0) ? initial_capacity : 10;
    ds->size = 0;
    ds->data = (double*)malloc(ds->capacity * sizeof(double));
    
    if (ds->data == NULL) {
        print_error("Memory allocation failed for dataset data");
        free(ds);
        return NULL;
    }
    
    return ds;
}

// Destroy dataset and free all memory
void destroy_dataset(Dataset *ds) {
    if (ds != NULL) {
        if (ds->data != NULL) {
            free(ds->data);
            ds->data = NULL;
        }
        free(ds);
    }
}

// Expand dataset capacity if needed
static void expand_dataset(Dataset *ds) {
    if (ds->size >= ds->capacity) {
        int new_capacity = ds->capacity * 2;
        double *new_data = (double*)realloc(ds->data, new_capacity * sizeof(double));
        
        if (new_data == NULL) {
            print_error("Memory reallocation failed");
            return;
        }
        
        ds->data = new_data;
        ds->capacity = new_capacity;
    }
}

// Add element to the end of dataset
int add_element(Dataset *ds, double value) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    expand_dataset(ds);
    ds->data[ds->size] = value;
    ds->size++;
    
    return 1;
}

// Insert element at specific index
int insert_element(Dataset *ds, int index, double value) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    if (!validate_index(index, ds->size + 1)) {
        print_error("Invalid index for insertion");
        return 0;
    }
    
    expand_dataset(ds);
    
    // Shift elements to the right
    for (int i = ds->size; i > index; i--) {
        ds->data[i] = ds->data[i - 1];
    }
    
    ds->data[index] = value;
    ds->size++;
    
    return 1;
}

// Remove element at specific index
int remove_element(Dataset *ds, int index) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    if (is_empty(ds)) {
        print_error("Dataset is empty");
        return 0;
    }
    
    if (!validate_index(index, ds->size)) {
        print_error("Invalid index for removal");
        return 0;
    }
    
    // Shift elements to the left
    for (int i = index; i < ds->size - 1; i++) {
        ds->data[i] = ds->data[i + 1];
    }
    
    ds->size--;
    
    return 1;
}

// Modify element at specific index
int modify_element(Dataset *ds, int index, double new_value) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    if (!validate_index(index, ds->size)) {
        print_error("Invalid index for modification");
        return 0;
    }
    
    ds->data[index] = new_value;
    return 1;
}

// Display all elements in dataset
void display_dataset(const Dataset *ds) {
    if (ds == NULL || ds->data == NULL) {
        print_error("Invalid dataset");
        return;
    }
    
    if (is_empty(ds)) {
        printf("Dataset is empty.\n");
        return;
    }
    
    printf("\n=== Dataset Contents ===\n");
    printf("Size: %d, Capacity: %d\n\n", ds->size, ds->capacity);
    
    for (int i = 0; i < ds->size; i++) {
        printf("[%d] %.2f", i, ds->data[i]);
        if ((i + 1) % 5 == 0) {
            printf("\n");
        } else if (i < ds->size - 1) {
            printf("  ");
        }
    }
    printf("\n\n");
}

// Clear all elements from dataset
void clear_dataset(Dataset *ds) {
    if (ds != NULL) {
        ds->size = 0;
    }
}

// Check if dataset is empty
bool is_empty(const Dataset *ds) {
    return (ds == NULL || ds->size == 0);
}

// Initialize global dataset
void initialize_dataset(void) {
    if (dataset.data == NULL) {
        dataset.capacity = 10;
        dataset.size = 0;
        dataset.data = (double*)malloc(dataset.capacity * sizeof(double));
        if (dataset.data == NULL) {
            print_error("Failed to initialize dataset");
            exit(1);
        }
    }
}

// Cleanup global dataset
void cleanup_dataset(void) {
    if (dataset.data != NULL) {
        free(dataset.data);
        dataset.data = NULL;
        dataset.size = 0;
        dataset.capacity = 0;
    }
}

