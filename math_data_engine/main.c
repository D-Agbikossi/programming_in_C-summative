/*
 * main.c
 * Main program entry point
 * Project 4: Dynamic Math and Data Processing Engine
 * 
 * Demonstrates:
 * - Function pointers for dynamic operation dispatch
 * - Dynamic memory allocation (malloc, realloc, free)
 * - Modular code design
 * - File I/O integration
 * - Error handling
 */

#include "math_engine.h"

// Forward declaration
void handle_data_menu(void);
void handle_file_menu(void);

int main(void) {
    printf("Welcome to Dynamic Math and Data Processing Engine!\n");
    printf("This program demonstrates function pointers and dynamic memory management.\n\n");
    
    // Initialize dataset
    initialize_dataset();
    
    // Register all available operations
    register_operations();
    
    printf("System initialized. %d operations registered.\n", num_operations);
    
    int choice;
    
    // Main program loop
    while (1) {
        display_main_menu();
        choice = get_choice();
        
        switch (choice) {
            case 1:
                handle_data_menu();
                break;
                
            case 2: {
                if (is_empty(&dataset)) {
                    print_error("Dataset is empty. Please add data first.");
                    printf("\nPress Enter to continue...");
                    getchar();
                    break;
                }
                
                display_operation_menu();
                int op_id = get_choice();
                
                if (op_id == 0) {
                    break;
                }
                
                execute_operation(op_id);
                printf("\nPress Enter to continue...");
                getchar();
                break;
            }
            
            case 3:
                handle_file_menu();
                break;
                
            case 4:
                display_dataset(&dataset);
                printf("Press Enter to continue...");
                getchar();
                break;
                
            case 5:
                list_available_operations();
                printf("Press Enter to continue...");
                getchar();
                break;
                
            case 0:
                cleanup_dataset();
                printf("\nThank you for using Dynamic Math and Data Processing Engine!\n");
                printf("All memory has been freed.\n");
                return 0;
                
            default:
                print_error("Invalid choice. Please enter a number between 0 and 5.");
                printf("\nPress Enter to continue...");
                getchar();
        }
    }
    
    return 0;
}

