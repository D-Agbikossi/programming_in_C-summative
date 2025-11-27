/*
 * utils.c
 * Utility functions for URL validation and error handling
 */

#include "web_scraper.h"

// Print error message
void print_error(const char *message) {
    fprintf(stderr, "ERROR: %s\n", message);
}

// Print success message
void print_success(const char *message) {
    printf("SUCCESS: %s\n", message);
}

// Print info message
void print_info(const char *message) {
    printf("INFO: %s\n", message);
}

// Validate URL format
int validate_url(const char *url) {
    if (url == NULL || strlen(url) == 0) {
        return 0;
    }
    
    // Check minimum length
    if (strlen(url) < 7) { // Minimum: "http://"
        return 0;
    }
    
    // Check for http:// or https://
    if (strncmp(url, "http://", 7) != 0 && 
        strncmp(url, "https://", 8) != 0) {
        return 0;
    }
    
    return 1;
}

// Check if URL is a valid HTTP/HTTPS URL
int is_valid_http_url(const char *url) {
    return validate_url(url);
}

