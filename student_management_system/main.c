/*
 * main.c
 * Main function and program entry point
 * Project 3: Student Management System using Structures
 */

#include "student.h"

int main(void) {
    printf("Welcome to Student Management System!\n");
    
    initialize_system();
    
    int choice;
    while (1) {
        display_menu();
        choice = get_choice();
        
        switch (choice) {
            case 1:
                add_student();
                save_to_file();
                break;
            case 2:
                display_all_students();
                break;
            case 3:
                update_student();
                save_to_file();
                break;
            case 4:
                delete_student();
                save_to_file();
                break;
            case 5:
                search_menu();
                break;
            case 6:
                sort_students();
                break;
            case 7:
                statistics_menu();
                break;
            case 8:
                reports_menu();
                break;
            case 9:
                save_to_file();
                break;
            case 10:
                load_from_file();
                printf("Data loaded from file.\n");
                break;
            case 0:
                cleanup_system();
                printf("Thank you for using Student Management System!\n");
                return 0;
            default:
                printf("ERROR: Invalid choice. Please enter a number between 0 and 10.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
    
    return 0;
}

