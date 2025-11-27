/*
 * thread_manager.c
 * POSIX thread management for parallel web scraping
 */

#include "web_scraper.h"

// Thread function - each thread downloads one URL
void* thread_function(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    
    printf("[Thread %d] Starting download: %s\n", data->thread_id, data->url);
    
    // Download webpage
    char *content = NULL;
    size_t content_size = 0;
    
    int result = download_webpage(data->url, &content, &content_size);
    
    if (result == 0 && content != NULL && content_size > 0) {
        // Save to file
        if (save_to_file(data->filename, content, content_size) == 0) {
            data->success = 1;
            printf("[Thread %d] SUCCESS: Downloaded and saved to %s (%zu bytes)\n", 
                   data->thread_id, data->filename, content_size);
        } else {
            data->success = 0;
            snprintf(data->error_message, sizeof(data->error_message), 
                    "Failed to save file: %s", data->filename);
            printf("[Thread %d] ERROR: %s\n", data->thread_id, data->error_message);
        }
        
        free(content);
    } else {
        data->success = 0;
        snprintf(data->error_message, sizeof(data->error_message), 
                "Failed to download URL: %s", data->url);
        printf("[Thread %d] ERROR: %s\n", data->thread_id, data->error_message);
    }
    
    pthread_exit(NULL);
}

// Create threads for all URLs
int create_threads(const char *urls[], int count) {
    if (urls == NULL || count <= 0 || count > MAX_URLS) {
        return -1;
    }
    
    num_urls = count;
    
    // Initialize thread data and create threads
    for (int i = 0; i < count; i++) {
        thread_data[i].thread_id = i + 1;
        strncpy(thread_data[i].url, urls[i], MAX_URL_LEN - 1);
        thread_data[i].url[MAX_URL_LEN - 1] = '\0';
        
        // Generate filename
        char *filename = generate_filename(thread_data[i].thread_id, urls[i]);
        strncpy(thread_data[i].filename, filename, MAX_FILENAME_LEN - 1);
        thread_data[i].filename[MAX_FILENAME_LEN - 1] = '\0';
        
        thread_data[i].success = 0;
        thread_data[i].error_message[0] = '\0';
        
        // Create thread
        int result = pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
        
        if (result != 0) {
            print_error("Failed to create thread");
            return -1;
        }
    }
    
    return 0;
}

// Wait for all threads to complete
void wait_for_threads(int count) {
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Print results summary
void print_thread_results(int count) {
    printf("\n=== Download Results ===\n");
    
    int success_count = 0;
    int fail_count = 0;
    
    for (int i = 0; i < count; i++) {
        if (thread_data[i].success) {
            success_count++;
            printf("✓ Thread %d: SUCCESS - %s -> %s\n", 
                   thread_data[i].thread_id,
                   thread_data[i].url,
                   thread_data[i].filename);
        } else {
            fail_count++;
            printf("✗ Thread %d: FAILED - %s\n", 
                   thread_data[i].thread_id,
                   thread_data[i].url);
            if (strlen(thread_data[i].error_message) > 0) {
                printf("  Error: %s\n", thread_data[i].error_message);
            }
        }
    }
    
    printf("\nSummary: %d successful, %d failed out of %d total\n", 
           success_count, fail_count, count);
}

