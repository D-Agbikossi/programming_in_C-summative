# Automated System Monitoring Shell Script

A comprehensive bash shell script that automatically monitors key system resources including CPU usage, memory utilization, disk space, and running processes. The script provides an interactive command-line interface with configurable threshold alerts, automatic logging, and periodic monitoring capabilities.

## Features

### System Monitoring
- **CPU Usage**: Monitors CPU utilization using the `top` utility (with fallbacks to `/proc/stat`)
- **Memory Usage**: Tracks memory utilization using the `free` utility
- **Disk Space**: Monitors disk usage using the `df` utility
- **Running Processes**: Counts active processes using the `ps` utility

### Automation and Threshold Alerts
- User-configurable threshold limits for CPU, memory, and disk usage
- Automatic alerts when thresholds are exceeded
- Color-coded warning messages for better visibility
- All alerts are logged with timestamps

### Logging and Redirection
- All system information and alerts are logged to `system_monitor.log`
- Timestamps included with every log entry
- View recent logs (last 50 entries) through the interactive menu
- Clear log functionality available

### Scheduling / Periodic Execution
- Continuous monitoring mode with configurable intervals
- Default monitoring interval: 60 seconds
- Runs in a loop with sleep intervals
- Exit with Ctrl+C

### Interactive Menu Interface
Text-based menu with the following options:
1. **View system status** - Display current system resource usage
2. **Set alert thresholds** - Configure CPU, memory, and disk thresholds
3. **View logs** - Display recent log entries
4. **Clear logs** - Clear the log file
5. **Start Continuous Monitoring** - Run periodic monitoring
6. **Exit** - Exit the program

### Error Handling and Robustness
- Validates presence of required system utilities
- Handles invalid user inputs gracefully
- Clear and user-friendly error messages
- Fallback methods for CPU usage detection
- Works without optional dependencies (like `bc`)

## Requirements

- **Operating System**: Linux (uses Linux-specific utilities and `/proc` filesystem)
- **Shell**: Bash (bash 4.0 or higher recommended)
- **Required Utilities**:
  - `top` - for CPU usage monitoring
  - `free` - for memory usage monitoring
  - `df` - for disk space monitoring
  - `ps` - for process counting
- **Optional Dependencies**:
  - `bc` - for floating-point arithmetic (script has fallbacks if not available)

## Project Structure

The project is organized into modular shell script files:

```
automated_system_monitoring_shell_script/
├── system_monitor.sh    # Main script (entry point)
├── config.sh            # Configuration variables and constants
├── file_io.sh           # Logging and file I/O operations
├── monitoring.sh        # System resource monitoring functions
├── thresholds.sh        # Threshold management and alert functions
├── menu.sh              # Menu and user interface functions
├── README.md            # This file
├── .monitor_config      # Configuration file (created automatically)
└── system_monitor.log   # Log file (created automatically)
```

### Module Descriptions

- **system_monitor.sh**: Main entry point that sources all modules and runs the program
- **config.sh**: Contains all configuration variables (file paths, thresholds, colors, intervals)
- **file_io.sh**: Handles logging functions, config file loading/saving, and log viewing/clearing
- **monitoring.sh**: Functions for getting system metrics (CPU, memory, disk, processes) and displaying status
- **thresholds.sh**: Threshold validation, alert checking, and threshold configuration
- **menu.sh**: Menu display and continuous monitoring functions

## Installation

1. Clone or download all script files to your system
2. Make the main script executable:
   ```bash
   chmod +x system_monitor.sh
   ```
   
   Optionally, make all modules executable (not required, but recommended):
   ```bash
   chmod +x *.sh
   ```

## Usage

### Basic Usage

Run the script:
```bash
./system_monitor.sh
```

The script will display an interactive menu where you can:
- View current system status
- Configure alert thresholds
- View or clear logs
- Start continuous monitoring

### Setting Thresholds

1. Select option **2** from the main menu
2. Enter threshold values (0-100) for:
   - CPU usage threshold
   - Memory usage threshold
   - Disk usage threshold
3. Thresholds are saved to `.monitor_config` and persist between sessions

### Continuous Monitoring

1. Select option **5** from the main menu
2. Enter the monitoring interval in seconds (default: 60)
3. The script will continuously monitor system resources and display alerts
4. Press **Ctrl+C** to stop continuous monitoring

### Viewing Logs

1. Select option **3** from the main menu
2. The last 50 log entries will be displayed
3. All logs are stored in `system_monitor.log` with timestamps

## File Structure

```
automated_system_monitoring_shell_script/
├── system_monitor.sh      # Main shell script
├── system_monitor.log     # Log file (created automatically)
├── .monitor_config        # Configuration file (created automatically)
└── README.md              # This file
```

## Configuration

The script automatically creates a `.monitor_config` file in the same directory to store threshold settings. This file persists between sessions, so you don't need to reconfigure thresholds each time.

### Configuration File Format

```
CPU_THRESHOLD=80
MEMORY_THRESHOLD=80
DISK_THRESHOLD=80
```

## Log File Format

Log entries are written to `system_monitor.log` with the following format:

```
[YYYY-MM-DD HH:MM:SS] Log message here
```

Example:
```
[2024-01-15 14:30:25] System monitor script started
[2024-01-15 14:30:30] Status check - CPU: 45.2%, Memory: 62.5%, Disk: 75%, Processes: 234
[2024-01-15 14:31:00] ALERT: Disk usage is 85% (threshold: 80%)
```

## Examples

### Example 1: Quick System Status Check

```bash
./system_monitor.sh
# Select option 1
# View current system status
```

### Example 2: Set Custom Thresholds

```bash
./system_monitor.sh
# Select option 2
# Enter: CPU threshold = 70
# Enter: Memory threshold = 75
# Enter: Disk threshold = 90
```

### Example 3: Continuous Monitoring

```bash
./system_monitor.sh
# Select option 5
# Enter interval: 30 (monitor every 30 seconds)
# Press Ctrl+C to stop
```

## Troubleshooting

### Error: Missing required commands

If you see an error about missing commands, install the required utilities:

```bash
# On Debian/Ubuntu:
sudo apt-get install procps sysstat

# On Red Hat/CentOS:
sudo yum install procps-ng sysstat
```

### Error: Permission denied

Make sure the script is executable:
```bash
chmod +x system_monitor.sh
```

### Script doesn't work on Windows

This script is designed for Linux systems. To run on Windows:
- Use WSL (Windows Subsystem for Linux)
- Use a Linux virtual machine
- Use a Linux server/remote system

## Technical Details

### CPU Usage Detection

The script uses multiple methods to detect CPU usage:
1. Primary: `top` utility in batch mode
2. Fallback: `/proc/stat` parsing
3. Last resort: Load average calculation

### Memory Usage Calculation

Memory usage is calculated as:
```
Memory Usage = (Used Memory / Total Memory) × 100
```

Where "Used Memory" accounts for buffers and cache appropriately.

### Disk Usage

Disk usage is calculated for the root filesystem (`/`) using:
```
Disk Usage = (Used Space / Total Space) × 100
```

## Author

Denaton Agbikossi

