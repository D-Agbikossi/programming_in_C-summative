/*
 * operations.c
 * Mathematical and data processing operations using function pointers
 */

#include "math_engine.h"
#include <math.h>

// Global operations array
Operation operations[10];
int num_operations = 0;

// Math Operations (using function pointers)

// Compute sum of all elements
double compute_sum(double *data, int size) {
    if (data == NULL || size <= 0) {
        return 0.0;
    }
    
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    
    return sum;
}

// Compute average of all elements
double compute_average(double *data, int size) {
    if (data == NULL || size <= 0) {
        return 0.0;
    }
    
    double sum = compute_sum(data, size);
    return sum / size;
}

// Find maximum value
double find_maximum(double *data, int size) {
    if (data == NULL || size <= 0) {
        return 0.0;
    }
    
    double max = data[0];
    for (int i = 1; i < size; i++) {
        if (data[i] > max) {
            max = data[i];
        }
    }
    
    return max;
}

// Find minimum value
double find_minimum(double *data, int size) {
    if (data == NULL || size <= 0) {
        return 0.0;
    }
    
    double min = data[0];
    for (int i = 1; i < size; i++) {
        if (data[i] < min) {
            min = data[i];
        }
    }
    
    return min;
}

// Sort dataset in ascending order (using qsort with function pointer)
int compare_ascending(const void *a, const void *b) {
    double da = *(const double*)a;
    double db = *(const double*)b;
    
    if (da < db) return -1;
    if (da > db) return 1;
    return 0;
}

// Sort dataset in descending order
int compare_descending(const void *a, const void *b) {
    double da = *(const double*)a;
    double db = *(const double*)b;
    
    if (da > db) return -1;
    if (da < db) return 1;
    return 0;
}

// Sort in ascending order
void sort_ascending(double *data, int size) {
    if (data == NULL || size <= 0) {
        return;
    }
    
    qsort(data, size, sizeof(double), compare_ascending);
}

// Sort in descending order
void sort_descending(double *data, int size) {
    if (data == NULL || size <= 0) {
        return;
    }
    
    qsort(data, size, sizeof(double), compare_descending);
}

// Linear search for a value
int search_linear(double *data, int size, double value) {
    if (data == NULL || size <= 0) {
        return -1;
    }
    
    for (int i = 0; i < size; i++) {
        // Use epsilon for floating point comparison
        if (fabs(data[i] - value) < 0.0001) {
            return i;
        }
    }
    
    return -1;
}

// Binary search for a value (requires sorted data)
int search_binary(double *data, int size, double value) {
    if (data == NULL || size <= 0) {
        return -1;
    }
    
    int left = 0;
    int right = size - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (fabs(data[mid] - value) < 0.0001) {
            return mid;
        } else if (data[mid] < value) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
}

// Register all available operations
void register_operations(void) {
    num_operations = 0;
    
    // Operation 1: Sum
    operations[num_operations].id = 1;
    strcpy(operations[num_operations].name, "Sum");
    operations[num_operations].math_func = compute_sum;
    operations[num_operations].data_func = NULL;
    operations[num_operations].search_func = NULL;
    strcpy(operations[num_operations].description, "Compute sum of all elements");
    num_operations++;
    
    // Operation 2: Average
    operations[num_operations].id = 2;
    strcpy(operations[num_operations].name, "Average");
    operations[num_operations].math_func = compute_average;
    operations[num_operations].data_func = NULL;
    operations[num_operations].search_func = NULL;
    strcpy(operations[num_operations].description, "Compute average of all elements");
    num_operations++;
    
    // Operation 3: Maximum
    operations[num_operations].id = 3;
    strcpy(operations[num_operations].name, "Maximum");
    operations[num_operations].math_func = find_maximum;
    operations[num_operations].data_func = NULL;
    operations[num_operations].search_func = NULL;
    strcpy(operations[num_operations].description, "Find maximum value");
    num_operations++;
    
    // Operation 4: Minimum
    operations[num_operations].id = 4;
    strcpy(operations[num_operations].name, "Minimum");
    operations[num_operations].math_func = find_minimum;
    operations[num_operations].data_func = NULL;
    operations[num_operations].search_func = NULL;
    strcpy(operations[num_operations].description, "Find minimum value");
    num_operations++;
    
    // Operation 5: Sort Ascending
    operations[num_operations].id = 5;
    strcpy(operations[num_operations].name, "Sort Ascending");
    operations[num_operations].math_func = NULL;
    operations[num_operations].data_func = sort_ascending;
    operations[num_operations].search_func = NULL;
    strcpy(operations[num_operations].description, "Sort dataset in ascending order");
    num_operations++;
    
    // Operation 6: Sort Descending
    operations[num_operations].id = 6;
    strcpy(operations[num_operations].name, "Sort Descending");
    operations[num_operations].math_func = NULL;
    operations[num_operations].data_func = sort_descending;
    operations[num_operations].search_func = NULL;
    strcpy(operations[num_operations].description, "Sort dataset in descending order");
    num_operations++;
    
    // Operation 7: Linear Search
    operations[num_operations].id = 7;
    strcpy(operations[num_operations].name, "Linear Search");
    operations[num_operations].math_func = NULL;
    operations[num_operations].data_func = NULL;
    operations[num_operations].search_func = search_linear;
    strcpy(operations[num_operations].description, "Search for value using linear search");
    num_operations++;
    
    // Operation 8: Binary Search
    operations[num_operations].id = 8;
    strcpy(operations[num_operations].name, "Binary Search");
    operations[num_operations].math_func = NULL;
    operations[num_operations].data_func = NULL;
    operations[num_operations].search_func = search_binary;
    strcpy(operations[num_operations].description, "Search for value using binary search (requires sorted data)");
    num_operations++;
}

// Find operation by ID
Operation* find_operation_by_id(int id) {
    for (int i = 0; i < num_operations; i++) {
        if (operations[i].id == id) {
            return &operations[i];
        }
    }
    return NULL;
}

// List all available operations
void list_available_operations(void) {
    printf("\n=== Available Operations ===\n");
    for (int i = 0; i < num_operations; i++) {
        printf("%d. %s - %s\n", 
               operations[i].id, 
               operations[i].name, 
               operations[i].description);
    }
    printf("\n");
}

// Execute operation dynamically using function pointers
void execute_operation(int op_id) {
    if (is_empty(&dataset)) {
        print_error("Dataset is empty. Please add data first.");
        return;
    }
    
    Operation *op = find_operation_by_id(op_id);
    if (op == NULL) {
        print_error("Invalid operation ID");
        return;
    }
    
    printf("\n=== Executing: %s ===\n", op->name);
    
    // Execute math operation
    if (op->math_func != NULL) {
        double result = op->math_func(dataset.data, dataset.size);
        print_result(op->name, result);
    }
    // Execute data operation (sorting)
    else if (op->data_func != NULL) {
        // Create a copy for sorting to preserve original
        double *copy = (double*)malloc(dataset.size * sizeof(double));
        if (copy == NULL) {
            print_error("Memory allocation failed");
            return;
        }
        
        memcpy(copy, dataset.data, dataset.size * sizeof(double));
        op->data_func(copy, dataset.size);
        
        printf("Sorted dataset:\n");
        for (int i = 0; i < dataset.size; i++) {
            printf("%.2f ", copy[i]);
            if ((i + 1) % 10 == 0) printf("\n");
        }
        printf("\n");
        
        // Ask if user wants to update the dataset
        printf("\nUpdate dataset with sorted values? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        clear_input_buffer();
        
        if (choice == 'y' || choice == 'Y') {
            memcpy(dataset.data, copy, dataset.size * sizeof(double));
            print_success("Dataset updated with sorted values");
        }
        
        free(copy);
    }
    // Execute search operation
    else if (op->search_func != NULL) {
        double value = get_double_input("Enter value to search: ");
        int index = op->search_func(dataset.data, dataset.size, value);
        
        if (index >= 0) {
            print_search_result(index, value);
        } else {
            printf("Value %.2f not found in dataset.\n", value);
        }
    }
}

