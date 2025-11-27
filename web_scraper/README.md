# Multi-threaded Web Scraper

A C program that uses POSIX threads (pthreads) to fetch multiple web pages in parallel. Each thread downloads one URL independently and saves the content to a separate text file.

## Features

### Multi-threading
- **POSIX Threads (pthreads)**: Uses pthread library for parallel execution
- **Independent Threads**: Each thread works independently without synchronization
- **Parallel Downloads**: Multiple URLs downloaded simultaneously
- **No Thread Synchronization**: Threads don't share data, eliminating need for mutexes

### Web Scraping
- **HTTP/HTTPS Support**: Fetches web pages using socket programming
- **HTTP Request Building**: Constructs proper HTTP GET requests
- **Response Parsing**: Extracts HTML body from HTTP response
- **Error Handling**: Handles unreachable URLs and network errors gracefully

### File Management
- **Separate Files**: Each thread saves to its own file
- **Automatic Naming**: Files named as `thread_N_domain.txt`
- **Content Preservation**: Full HTML content saved to files

### Error Handling
- **URL Validation**: Validates URL format before processing
- **Network Errors**: Handles connection failures, timeouts, and unreachable hosts
- **File Errors**: Handles file write failures
- **Thread Errors**: Handles thread creation failures

## Project Structure

```
web_scraper/
├── web_scraper.h          # Header file with structures and prototypes
├── main.c                 # Main program entry point
├── scraper.c              # HTTP fetching functions (socket programming)
├── thread_manager.c       # POSIX thread management
├── file_io.c              # File save operations
├── utils.c                # Utility functions (validation, error handling)
├── Makefile               # Build automation
└── README.md              # This file
```

## Requirements

- **Compiler**: GCC or any C compiler supporting C99
- **Operating System**: Linux/Unix (POSIX-compliant system)
- **Libraries**: 
  - pthread (POSIX threads)
  - Standard network libraries (socket, netinet, arpa/inet)

## Manual Compilation

```bash
gcc -Wall -Wextra -std=c99 -pthread -o web_scraper main.c scraper.c thread_manager.c file_io.c utils.c
```

**Important**: The `-pthread` flag is required to link the pthread library.

## Usage

### Command Line Arguments

Provide URLs as command line arguments:

```bash
./web_scraper http://example.com http://httpbin.org/html http://example.org
```

### Interactive Mode

Run without arguments to enter interactive mode:

```bash
./web_scraper
```

Then enter URLs one per line:

```
URL 1: http://example.com
URL 2: http://httpbin.org/html
URL 3: http://example.org
URL 4: [press Enter to finish]
```

## How It Works

### Thread Creation

1. **Input URLs**: Program receives list of URLs
2. **Thread Creation**: Creates one pthread for each URL
3. **Parallel Execution**: All threads run simultaneously
4. **Independent Work**: Each thread downloads its assigned URL independently

### Download Process

Each thread:
1. Parses the URL (extracts hostname, path, port)
2. Creates a socket connection to the web server
3. Sends HTTP GET request
4. Receives HTTP response
5. Extracts HTML body from response
6. Saves content to file: `thread_N_domain.txt`

### File Naming

Files are named using the pattern: `thread_N_domain.txt`
- `N` is the thread ID (1, 2, 3, ...)
- `domain` is the domain name from the URL

Example:
- URL: `http://example.com/page` → File: `thread_1_example_com.txt`
- URL: `https://httpbin.org/html` → File: `thread_2_httpbin_org.txt`

## Example Output

```
========================================
  MULTI-THREADED WEB SCRAPER
========================================

Enter URLs to scrape (one per line, empty line to finish):
Example: http://example.com

URL 1: http://example.com
URL 2: http://httpbin.org/html
URL 3: 

Starting download of 2 URL(s) using 2 thread(s)...

[Thread 1] Starting download: http://example.com
[Thread 2] Starting download: http://httpbin.org/html
[Thread 1] SUCCESS: Downloaded and saved to thread_1_example_com.txt (1256 bytes)
[Thread 2] SUCCESS: Downloaded and saved to thread_2_httpbin_org.txt (3741 bytes)

Waiting for all downloads to complete...

=== Download Results ===
✓ Thread 1: SUCCESS - http://example.com -> thread_1_example_com.txt
✓ Thread 2: SUCCESS - http://httpbin.org/html -> thread_2_httpbin_org.txt

Summary: 2 successful, 0 failed out of 2 total

Scraping complete!
```

## Thread Safety

This implementation does **not require thread synchronization** because:
- Each thread operates on its own data structure (`ThreadData`)
- No shared variables are modified by multiple threads
- Each thread writes to a different file
- Threads are completely independent

## Error Handling

The program handles various error conditions:

### Network Errors
- **Unreachable Host**: Connection timeout or DNS failure
- **Invalid URL**: Malformed URL format
- **Connection Refused**: Server not accepting connections
- **Socket Errors**: Socket creation or communication failures

### File Errors
- **Permission Denied**: Cannot write to file
- **Disk Full**: Insufficient disk space
- **Invalid Filename**: Invalid characters in generated filename

### Thread Errors
- **Thread Creation Failure**: System resource limits
- **Thread Join Failure**: Thread termination issues

All errors are logged with descriptive messages.

## Limitations

1. **HTTPS Support**: Basic HTTPS support (simplified, uses HTTP)
2. **Redirects**: Does not follow HTTP redirects
3. **Large Files**: Limited buffer size (64KB) for downloaded content
4. **Timeout**: No explicit timeout handling (relies on system defaults)
5. **Authentication**: Does not support HTTP authentication

## Testing

### Test with Public URLs

```bash
./web_scraper http://example.com http://httpbin.org/html http://httpbin.org/json
```

### Test Error Handling

Try invalid URLs to test error handling:
```bash
./web_scraper http://nonexistent-domain-12345.com http://invalid-url
```

## Code Structure

### Thread Function

```c
void* thread_function(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    // Download URL
    // Save to file
    // Set success/error status
    pthread_exit(NULL);
}
```

### Thread Creation

```c
pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
```

### Thread Synchronization

```c
pthread_join(threads[i], NULL);  // Wait for thread completion
```

## Notes

- **No Mutexes Needed**: Since threads don't share writable data, no mutexes are required
- **Independent Execution**: Each thread is completely independent
- **Parallel Efficiency**: Multiple downloads happen simultaneously, reducing total time
- **Resource Management**: All allocated memory is properly freed

## Author

Denaton Agbikossi
