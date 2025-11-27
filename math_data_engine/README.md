# Dynamic Math and Data Processing Engine

A comprehensive C program that demonstrates function pointers, dynamic memory allocation, and runtime operation selection. The engine allows users to dynamically select and execute mathematical and data processing operations on datasets of variable size.

## Features

### Dynamic Function Dispatch
- **Function Pointers**: Uses function pointers to dynamically select and execute operations at runtime
- **Runtime Selection**: Operations are chosen based on user input, demonstrating polymorphism in C
- **Multiple Operation Types**: Supports math operations, data operations, and search operations

### Dynamic Memory Management
- **Malloc/Realloc/Free**: Uses dynamic memory allocation to handle datasets of unknown size
- **Automatic Expansion**: Dataset capacity automatically expands as needed
- **Memory Safety**: All allocated memory is properly freed before program exit

### Available Operations

#### Math Operations (Function Pointers)
1. **Sum** - Compute sum of all elements
2. **Average** - Compute average of all elements
3. **Maximum** - Find maximum value in dataset
4. **Minimum** - Find minimum value in dataset

#### Data Operations (Function Pointers)
5. **Sort Ascending** - Sort dataset in ascending order
6. **Sort Descending** - Sort dataset in descending order

#### Search Operations (Function Pointers)
7. **Linear Search** - Search for value using linear search algorithm
8. **Binary Search** - Search for value using binary search (requires sorted data)

### Dataset Management
- **Add Element** - Add new value to end of dataset
- **Insert Element** - Insert value at specific index
- **Modify Element** - Change value at specific index
- **Remove Element** - Delete value at specific index
- **Clear Dataset** - Remove all elements
- **View Dataset** - Display all elements with indices

### File I/O Integration
- **Load from File** - Import data from text file (one value per line)
- **Save to File** - Export dataset to text file with metadata
- **File Format**: Supports comments (lines starting with #)

### Error Handling
- **Input Validation**: Validates all user inputs (indices, values, menu choices)
- **Memory Error Handling**: Checks for allocation failures
- **File Error Handling**: Graceful handling of file I/O errors
- **Empty Dataset Checks**: Prevents operations on empty datasets

### Code Modularity
- **Separate Modules**: Code organized into logical modules
- **Clear Documentation**: Detailed comments explaining function pointer usage
- **Header File**: Centralized declarations and function pointer types

## Project Structure

```
math_data_engine/
├── math_engine.h          # Header file with function pointers and structures
├── main.c                 # Main program entry point
├── data_management.c      # Dynamic memory management functions
├── operations.c           # Mathematical operations using function pointers
├── file_io.c              # File input/output operations
├── menu.c                 # User interface and menu functions
├── Makefile               # Build automation
└── README.md              # This file
```

## Compilation

### Using Makefile (Recommended)

```bash
make
```

Or to clean and rebuild:
```bash
make clean
make
```

To run the program:
```bash
make run
```

## Compilation

```bash
gcc -Wall -Wextra -std=c99 -lm -o math_engine main.c data_management.c operations.c file_io.c menu.c
```

**Note**: The `-lm` flag links the math library (required for `fabs` function).

## Usage

### Running the Program

```bash
./math_engine
```

### Main Menu Options

1. **Manage Dataset** - Add, insert, modify, remove, or clear elements
2. **Execute Operations** - Select and run operations using function pointers
3. **File Operations** - Load data from file or save dataset to file
4. **View Dataset** - Display current dataset contents
5. **List Available Operations** - Show all registered operations
0. **Exit** - Exit program (automatically frees all memory)

### Example Workflow

1. **Add Data**:
   - Select option 1 (Manage Dataset)
   - Choose option 1 (Add element)
   - Enter values: 10.5, 20.3, 15.7, 8.2, 30.1

2. **Execute Operations**:
   - Select option 2 (Execute Operations)
   - Choose operation (e.g., 1 for Sum, 2 for Average)
   - View results

3. **Sort Data**:
   - Select option 2 (Execute Operations)
   - Choose option 5 (Sort Ascending)
   - Confirm to update dataset

4. **Search**:
   - Select option 2 (Execute Operations)
   - Choose option 8 (Binary Search)
   - Enter value to search

5. **Save Data**:
   - Select option 3 (File Operations)
   - Choose option 2 (Save data to file)
   - Enter filename

## Function Pointer Implementation

### Function Pointer Types

```c
// Math operation function pointer
typedef double (*MathOperation)(double*, int);

// Data operation function pointer (for sorting)
typedef void (*DataOperation)(double*, int);

// Search operation function pointer
typedef int (*SearchOperation)(double*, int, double);
```

### Operation Structure

Each operation is registered with:
- **ID**: Unique identifier
- **Name**: Human-readable name
- **Function Pointer**: Points to the actual function
- **Description**: Operation description

### Dynamic Dispatch

Operations are executed using function pointers:

```c
// Execute math operation
if (op->math_func != NULL) {
    double result = op->math_func(dataset.data, dataset.size);
    // Display result
}

// Execute data operation
if (op->data_func != NULL) {
    op->data_func(dataset.data, dataset.size);
    // Update dataset
}

// Execute search operation
if (op->search_func != NULL) {
    int index = op->search_func(dataset.data, dataset.size, value);
    // Display result
}
```

## Memory Management

### Dynamic Allocation

- **Initial Capacity**: Dataset starts with capacity of 10
- **Automatic Expansion**: Capacity doubles when full
- **Reallocation**: Uses `realloc` to expand memory
- **Memory Safety**: All pointers checked before use

### Memory Cleanup

- **Automatic Cleanup**: All memory freed on program exit
- **Explicit Freeing**: `cleanup_dataset()` function frees all memory
- **No Memory Leaks**: Proper use of `free()` for all allocations

## File Format

### Input File Format

```
# Comments start with #
# One value per line
10.5
20.3
15.7
8.2
30.1
```

### Output File Format

```
# Dataset exported from Math and Data Processing Engine
# Size: 5
# Format: one value per line

10.500000
20.300000
15.700000
8.200000
30.100000
```

## Algorithm Details

### Sorting
- Uses `qsort()` with function pointers for comparison
- Supports both ascending and descending order
- Creates copy for sorting to preserve original data

### Searching
- **Linear Search**: O(n) time complexity, works on unsorted data
- **Binary Search**: O(log n) time complexity, requires sorted data
- Uses epsilon comparison for floating-point values

## Error Handling

The program handles various error conditions:

- **Invalid Input**: Non-numeric input, out-of-range indices
- **Empty Dataset**: Operations prevented on empty datasets
- **Memory Errors**: Allocation failures handled gracefully
- **File Errors**: Missing files, permission issues
- **Invalid Operations**: Invalid operation IDs

All errors display clear, user-friendly messages.

## Code Documentation

### Function Pointers Explained

Function pointers allow:
1. **Runtime Selection**: Choose function to call at runtime
2. **Polymorphism**: Same interface for different operations
3. **Extensibility**: Easy to add new operations
4. **Modularity**: Operations can be registered dynamically

### Memory Management Explained

1. **Malloc**: Allocates initial memory for dataset
2. **Realloc**: Expands memory when dataset grows
3. **Free**: Releases all memory before exit
4. **Null Checks**: All pointers validated before use

## Requirements

- **Compiler**: GCC or any C compiler supporting C99
- **Math Library**: Requires linking with `-lm` flag
- **Operating System**: Any system with C compiler

## Example Session

```
Welcome to Dynamic Math and Data Processing Engine!
System initialized. 8 operations registered.

=== Main Menu ===
1. Manage Dataset
2. Execute Operations
3. File Operations
4. View Dataset
5. List Available Operations
0. Exit

Choice: 1
=== Dataset Management ===
1. Add element
...
Choice: 1
Enter value to add: 10.5
SUCCESS: Element added successfully

Choice: 2
Enter operation ID: 1
=== Executing: Sum ===
Result of Sum: 10.500000
```

## Author

Denaton Agbikossi

