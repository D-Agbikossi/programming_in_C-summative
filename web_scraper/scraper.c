/*
 * scraper.c
 * HTTP fetching functions for web scraping
 * Uses socket programming to fetch web pages
 */

#include "web_scraper.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>

// Extract hostname and path from URL
static int parse_url(const char *url, char *hostname, char *path, int *port) {
    char url_copy[MAX_URL_LEN];
    strncpy(url_copy, url, MAX_URL_LEN - 1);
    url_copy[MAX_URL_LEN - 1] = '\0';
    
    // Default values
    *port = 80;
    strcpy(path, "/");
    
    // Check for http:// or https://
    if (strncmp(url_copy, "http://", 7) == 0) {
        url_copy += 7;
        *port = 80;
    } else if (strncmp(url_copy, "https://", 8) == 0) {
        url_copy += 8;
        *port = 443;
        // Note: HTTPS requires SSL/TLS, simplified to HTTP for this example
        print_error("HTTPS not fully supported, using HTTP instead");
        *port = 80;
    }
    
    // Find first '/' to separate hostname and path
    char *path_start = strchr(url_copy, '/');
    if (path_start != NULL) {
        *path_start = '\0';
        strncpy(path, path_start + 1, MAX_URL_LEN - 1);
        path[MAX_URL_LEN - 1] = '\0';
    }
    
    // Check for port number
    char *port_start = strchr(url_copy, ':');
    if (port_start != NULL) {
        *port_start = '\0';
        *port = atoi(port_start + 1);
    }
    
    strncpy(hostname, url_copy, MAX_URL_LEN - 1);
    hostname[MAX_URL_LEN - 1] = '\0';
    
    return 0;
}

// Fetch URL content using socket programming
int fetch_url(const char *url, char *buffer, size_t buffer_size) {
    if (url == NULL || buffer == NULL || buffer_size == 0) {
        return -1;
    }
    
    char hostname[MAX_URL_LEN];
    char path[MAX_URL_LEN];
    int port;
    
    // Parse URL
    if (parse_url(url, hostname, path, &port) != 0) {
        return -1;
    }
    
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        return -1;
    }
    
    // Get host information
    struct hostent *server = gethostbyname(hostname);
    if (server == NULL) {
        close(sockfd);
        return -1;
    }
    
    // Set up server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    memcpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);
    
    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        return -1;
    }
    
    // Build HTTP request
    char request[MAX_BUFFER_SIZE];
    snprintf(request, sizeof(request),
             "GET /%s HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n"
             "User-Agent: Multi-threaded-Web-Scraper/1.0\r\n"
             "\r\n",
             path, hostname);
    
    // Send request
    if (send(sockfd, request, strlen(request), 0) < 0) {
        close(sockfd);
        return -1;
    }
    
    // Receive response
    size_t total_received = 0;
    ssize_t bytes_received;
    
    while (total_received < buffer_size - 1) {
        bytes_received = recv(sockfd, 
                               buffer + total_received, 
                               buffer_size - total_received - 1, 
                               0);
        
        if (bytes_received <= 0) {
            break;
        }
        
        total_received += bytes_received;
    }
    
    buffer[total_received] = '\0';
    close(sockfd);
    
    // Extract body from HTTP response (skip headers)
    char *body_start = strstr(buffer, "\r\n\r\n");
    if (body_start != NULL) {
        body_start += 4; // Skip "\r\n\r\n"
        size_t body_len = strlen(body_start);
        memmove(buffer, body_start, body_len + 1);
    }
    
    return (int)total_received;
}

// Download webpage and allocate memory for content
int download_webpage(const char *url, char **content, size_t *content_size) {
    if (url == NULL || content == NULL || content_size == NULL) {
        return -1;
    }
    
    // Allocate buffer
    char *buffer = (char *)malloc(MAX_BUFFER_SIZE);
    if (buffer == NULL) {
        return -1;
    }
    
    // Fetch URL
    int result = fetch_url(url, buffer, MAX_BUFFER_SIZE);
    
    if (result > 0) {
        *content = buffer;
        *content_size = strlen(buffer);
        return 0;
    } else {
        free(buffer);
        return -1;
    }
}

