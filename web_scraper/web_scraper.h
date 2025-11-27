/*
 * web_scraper.h
 * Header file for Multi-threaded Web Scraper
 * Uses POSIX threads (pthreads) to fetch multiple URLs in parallel
 */

#ifndef WEB_SCRAPER_H
#define WEB_SCRAPER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

// Maximum lengths
#define MAX_URL_LEN 512
#define MAX_FILENAME_LEN 256
#define MAX_BUFFER_SIZE 65536
#define MAX_URLS 100

// Thread data structure
typedef struct {
    int thread_id;
    char url[MAX_URL_LEN];
    char filename[MAX_FILENAME_LEN];
    int success;
    char error_message[256];
} ThreadData;

// Global variables
extern ThreadData thread_data[MAX_URLS];
extern int num_urls;
extern pthread_t threads[MAX_URLS];

// Function prototypes for HTTP fetching
int fetch_url(const char *url, char *buffer, size_t buffer_size);
int download_webpage(const char *url, char **content, size_t *content_size);

// Function prototypes for file operations
int save_to_file(const char *filename, const char *content, size_t content_size);
char* generate_filename(int thread_id, const char *url);

// Function prototypes for thread management
void* thread_function(void *arg);
int create_threads(const char *urls[], int count);
void wait_for_threads(int count);
void print_thread_results(int count);

// Function prototypes for URL validation
int validate_url(const char *url);
int is_valid_http_url(const char *url);

// Utility functions
void print_error(const char *message);
void print_success(const char *message);
void print_info(const char *message);

#endif // WEB_SCRAPER_H

