#!/bin/bash
# file_io.sh
# File I/O and logging functions

# Note: This file should be sourced from the main script
# Config variables should be set before sourcing this file

# Function to log messages with timestamps
log_message() {
    local message="$1"
    local timestamp=$(date '+%Y-%m-%d %H:%M:%S')
    echo "[$timestamp] $message" >> "$LOG_FILE"
}

# Function to load thresholds from config file
load_thresholds() {
    if [ -f "$CONFIG_FILE" ]; then
        while IFS='=' read -r key value; do
            case "$key" in
                CPU_THRESHOLD)
                    CPU_THRESHOLD="$value"
                    ;;
                MEMORY_THRESHOLD)
                    MEMORY_THRESHOLD="$value"
                    ;;
                DISK_THRESHOLD)
                    DISK_THRESHOLD="$value"
                    ;;
            esac
        done < "$CONFIG_FILE"
    else
        # Create default config file
        save_thresholds
    fi
    
    # Validate thresholds
    if ! [[ "$CPU_THRESHOLD" =~ ^[0-9]+$ ]] || [ "$CPU_THRESHOLD" -lt 0 ] || [ "$CPU_THRESHOLD" -gt 100 ]; then
        CPU_THRESHOLD=80
    fi
    if ! [[ "$MEMORY_THRESHOLD" =~ ^[0-9]+$ ]] || [ "$MEMORY_THRESHOLD" -lt 0 ] || [ "$MEMORY_THRESHOLD" -gt 100 ]; then
        MEMORY_THRESHOLD=80
    fi
    if ! [[ "$DISK_THRESHOLD" =~ ^[0-9]+$ ]] || [ "$DISK_THRESHOLD" -lt 0 ] || [ "$DISK_THRESHOLD" -gt 100 ]; then
        DISK_THRESHOLD=80
    fi
}

# Function to save thresholds to config file
save_thresholds() {
    {
        echo "CPU_THRESHOLD=$CPU_THRESHOLD"
        echo "MEMORY_THRESHOLD=$MEMORY_THRESHOLD"
        echo "DISK_THRESHOLD=$DISK_THRESHOLD"
    } > "$CONFIG_FILE"
}

# Function to view logs
view_logs() {
    clear
    echo "=========================================="
    echo "     SYSTEM MONITOR LOGS"
    echo "=========================================="
    echo ""
    
    if [ ! -f "$LOG_FILE" ]; then
        echo "Log file does not exist yet."
        echo ""
        read -p "Press Enter to continue..."
        return
    fi
    
    # Display last 50 lines of log file
    tail -n 50 "$LOG_FILE"
    
    echo ""
    read -p "Press Enter to continue..."
}

# Function to clear log file
clear_logs() {
    if [ -f "$LOG_FILE" ]; then
        > "$LOG_FILE"  # Clear the file
        log_message "Log file cleared by user"
        echo "Log file cleared successfully!"
    else
        echo "Log file does not exist."
    fi
    sleep 2
}

