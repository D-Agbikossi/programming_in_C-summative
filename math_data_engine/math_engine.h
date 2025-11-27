/*
 * math_engine.h
 * Header file for Dynamic Math and Data Processing Engine
 * Contains function pointer definitions, data structures, and prototypes
 */

#ifndef MATH_ENGINE_H
#define MATH_ENGINE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Maximum length for operation names and file paths
#define MAX_NAME_LEN 100
#define MAX_PATH_LEN 256

// Function pointer types for operations
typedef double (*MathOperation)(double*, int);
typedef void (*DataOperation)(double*, int);
typedef int (*SearchOperation)(double*, int, double);
typedef int (*CompareOperation)(const void*, const void*);

// Operation structure for dynamic dispatch
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    MathOperation math_func;
    DataOperation data_func;
    SearchOperation search_func;
    char description[256];
} Operation;

// Dataset structure
typedef struct {
    double *data;
    int size;
    int capacity;
} Dataset;

// Global variables
extern Dataset dataset;
extern Operation operations[];
extern int num_operations;

// Function prototypes for data management
Dataset* create_dataset(int initial_capacity);
void destroy_dataset(Dataset *ds);
int add_element(Dataset *ds, double value);
int insert_element(Dataset *ds, int index, double value);
int remove_element(Dataset *ds, int index);
int modify_element(Dataset *ds, int index, double new_value);
void display_dataset(const Dataset *ds);
void clear_dataset(Dataset *ds);
bool is_empty(const Dataset *ds);

// Function prototypes for math operations (function pointers)
double compute_sum(double *data, int size);
double compute_average(double *data, int size);
double find_maximum(double *data, int size);
double find_minimum(double *data, int size);
void sort_ascending(double *data, int size);
void sort_descending(double *data, int size);
int search_linear(double *data, int size, double value);
int search_binary(double *data, int size, double value);

// Function prototypes for operation dispatch
void execute_operation(int op_id);
void register_operations(void);
Operation* find_operation_by_id(int id);
void list_available_operations(void);

// Function prototypes for file I/O
int load_from_file(const char *filename);
int save_to_file(const char *filename);
void display_file_menu(void);

// Function prototypes for menu and UI
void display_main_menu(void);
void display_data_menu(void);
void display_operation_menu(void);
int get_choice(void);
void clear_input_buffer(void);
void print_result(const char *operation, double result);
void print_search_result(int index, double value);

// Utility functions
int validate_index(int index, int size);
double get_double_input(const char *prompt);
int get_int_input(const char *prompt);
void print_error(const char *message);
void print_success(const char *message);

// Initialization and cleanup
void initialize_dataset(void);
void cleanup_dataset(void);

// Menu handlers
void handle_data_menu(void);
void handle_file_menu(void);

#endif // MATH_ENGINE_H

