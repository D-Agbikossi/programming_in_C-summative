/*
 * main.c
 * Main program entry point
 * Project 5: Multi-threaded Web Scraper
 * 
 * Uses POSIX threads (pthreads) to fetch multiple URLs in parallel
 * Each thread downloads one URL and saves it to a separate file
 */

#include "web_scraper.h"

// Global variables
ThreadData thread_data[MAX_URLS];
int num_urls = 0;
pthread_t threads[MAX_URLS];

int main(int argc, char *argv[]) {
    printf("========================================\n");
    printf("  MULTI-THREADED WEB SCRAPER\n");
    printf("========================================\n\n");
    
    const char *urls[MAX_URLS];
    int url_count = 0;
    
    // Get URLs from command line arguments or user input
    if (argc > 1) {
        // URLs provided as command line arguments
        for (int i = 1; i < argc && url_count < MAX_URLS; i++) {
            if (validate_url(argv[i])) {
                urls[url_count++] = argv[i];
            } else {
                printf("Warning: Invalid URL skipped: %s\n", argv[i]);
            }
        }
    } else {
        // Interactive mode: get URLs from user
        printf("Enter URLs to scrape (one per line, empty line to finish):\n");
        printf("Example: http://example.com\n\n");
        
        char input[MAX_URL_LEN];
        while (url_count < MAX_URLS) {
            printf("URL %d: ", url_count + 1);
            
            if (fgets(input, MAX_URL_LEN, stdin) == NULL) {
                break;
            }
            
            // Remove newline
            input[strcspn(input, "\n")] = '\0';
            
            // Empty line means done
            if (strlen(input) == 0) {
                break;
            }
            
            // Validate URL
            if (validate_url(input)) {
                // Allocate memory for URL
                char *url_copy = (char *)malloc(strlen(input) + 1);
                if (url_copy != NULL) {
                    strcpy(url_copy, input);
                    urls[url_count++] = url_copy;
                } else {
                    print_error("Memory allocation failed");
                }
            } else {
                printf("Invalid URL format. Please use http:// or https://\n");
            }
        }
    }
    
    if (url_count == 0) {
        print_error("No valid URLs provided. Exiting.");
        return 1;
    }
    
    printf("\nStarting download of %d URL(s) using %d thread(s)...\n\n", 
           url_count, url_count);
    
    // Create threads for parallel downloading
    if (create_threads(urls, url_count) != 0) {
        print_error("Failed to create threads");
        return 1;
    }
    
    // Wait for all threads to complete
    printf("\nWaiting for all downloads to complete...\n");
    wait_for_threads(url_count);
    
    // Print results
    print_thread_results(url_count);
    
    // Cleanup: free allocated URL strings (if from interactive mode)
    if (argc == 1) {
        for (int i = 0; i < url_count; i++) {
            free((void *)urls[i]);
        }
    }
    
    printf("\nScraping complete!\n");
    return 0;
}

