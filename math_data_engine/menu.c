/*
 * menu.c
 * Menu and user interface functions
 */

#include "math_engine.h"

// Display main menu
void display_main_menu(void) {
    printf("\n");
    printf("========================================\n");
    printf("  DYNAMIC MATH & DATA PROCESSING ENGINE\n");
    printf("========================================\n");
    printf("1. Manage Dataset\n");
    printf("2. Execute Operations\n");
    printf("3. File Operations\n");
    printf("4. View Dataset\n");
    printf("5. List Available Operations\n");
    printf("0. Exit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

// Display data management menu
void display_data_menu(void) {
    printf("\n=== Dataset Management ===\n");
    printf("1. Add element\n");
    printf("2. Insert element at index\n");
    printf("3. Modify element at index\n");
    printf("4. Remove element at index\n");
    printf("5. Clear dataset\n");
    printf("6. Back to main menu\n");
    printf("Enter choice: ");
}

// Display operation selection menu
void display_operation_menu(void) {
    list_available_operations();
    printf("Enter operation ID (or 0 to go back): ");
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

// Clear input buffer
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Print operation result
void print_result(const char *operation, double result) {
    printf("\nResult of %s: %.6f\n", operation, result);
}

// Print search result
void print_search_result(int index, double value) {
    printf("\nValue %.2f found at index %d\n", value, index);
}

// Validate index
int validate_index(int index, int size) {
    return (index >= 0 && index < size);
}

// Get double input from user
double get_double_input(const char *prompt) {
    double value;
    printf("%s", prompt);
    
    while (scanf("%lf", &value) != 1) {
        print_error("Invalid input. Please enter a number.");
        clear_input_buffer();
        printf("%s", prompt);
    }
    clear_input_buffer();
    
    return value;
}

// Get integer input from user
int get_int_input(const char *prompt) {
    int value;
    printf("%s", prompt);
    
    while (scanf("%d", &value) != 1) {
        print_error("Invalid input. Please enter an integer.");
        clear_input_buffer();
        printf("%s", prompt);
    }
    clear_input_buffer();
    
    return value;
}

// Print error message
void print_error(const char *message) {
    printf("ERROR: %s\n", message);
}

// Print success message
void print_success(const char *message) {
    printf("SUCCESS: %s\n", message);
}

// Handle data management menu
void handle_data_menu(void) {
    int choice;
    
    while (1) {
        display_data_menu();
        choice = get_choice();
        
        switch (choice) {
            case 1: {
                double value = get_double_input("Enter value to add: ");
                if (add_element(&dataset, value)) {
                    print_success("Element added successfully");
                }
                break;
            }
            case 2: {
                if (is_empty(&dataset)) {
                    print_error("Dataset is empty");
                    break;
                }
                int index = get_int_input("Enter index to insert at: ");
                double value = get_double_input("Enter value to insert: ");
                if (insert_element(&dataset, index, value)) {
                    print_success("Element inserted successfully");
                }
                break;
            }
            case 3: {
                if (is_empty(&dataset)) {
                    print_error("Dataset is empty");
                    break;
                }
                display_dataset(&dataset);
                int index = get_int_input("Enter index to modify: ");
                double new_value = get_double_input("Enter new value: ");
                if (modify_element(&dataset, index, new_value)) {
                    print_success("Element modified successfully");
                }
                break;
            }
            case 4: {
                if (is_empty(&dataset)) {
                    print_error("Dataset is empty");
                    break;
                }
                display_dataset(&dataset);
                int index = get_int_input("Enter index to remove: ");
                if (remove_element(&dataset, index)) {
                    print_success("Element removed successfully");
                }
                break;
            }
            case 5: {
                clear_dataset(&dataset);
                print_success("Dataset cleared");
                break;
            }
            case 6:
                return;
            default:
                print_error("Invalid choice");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
}

// Handle file operations menu
void handle_file_menu(void) {
    int choice;
    char filename[MAX_PATH_LEN];
    
    while (1) {
        display_file_menu();
        choice = get_choice();
        
        switch (choice) {
            case 1: {
                printf("Enter filename to load: ");
                if (fgets(filename, MAX_PATH_LEN, stdin) != NULL) {
                    filename[strcspn(filename, "\n")] = 0;
                    load_from_file(filename);
                }
                break;
            }
            case 2: {
                printf("Enter filename to save: ");
                if (fgets(filename, MAX_PATH_LEN, stdin) != NULL) {
                    filename[strcspn(filename, "\n")] = 0;
                    save_to_file(filename);
                }
                break;
            }
            case 3:
                return;
            default:
                print_error("Invalid choice");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
}

