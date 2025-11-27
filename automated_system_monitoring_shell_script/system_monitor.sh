#!/bin/bash

# Project 2: Automated System Monitoring Shell Script (Modular Version)
#
# Usage:
#   1. Make the script executable: chmod +x system_monitor.sh
#   2. Run the script: ./system_monitor.sh
#
# Requirements:
#   - Linux system with standard utilities: top, free, df, ps
#   - bash shell
#   - Optional: bc (for floating point math, has fallbacks if not available)
# 
# This script monitors key system resources including:
# - CPU usage (using 'top' utility)
# - Memory utilization (using 'free' utility)
# - Disk space (using 'df' utility)
# - Running processes (using 'ps' utility)
# 
# Features:
# - System monitoring with formatted output
# - User-configurable threshold alerts
# - Automatic logging with timestamps
# - Periodic execution with configurable intervals
# - Interactive menu interface
# - Comprehensive error handling
#
# Modular Structure:
# - config.sh: Configuration variables
# - file_io.sh: Logging and file operations
# - monitoring.sh: System resource monitoring functions
# - thresholds.sh: Threshold management and alerts
# - menu.sh: Menu and UI functions

# Get the directory where this script is located
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Source all modules
source "$SCRIPT_DIR/config.sh"
source "$SCRIPT_DIR/file_io.sh"
source "$SCRIPT_DIR/monitoring.sh"
source "$SCRIPT_DIR/thresholds.sh"
source "$SCRIPT_DIR/menu.sh"

# Function to check if required commands exist
check_commands() {
    local missing_commands=()
    
    for cmd in top free df ps; do
        if ! command -v "$cmd" &> /dev/null; then
            missing_commands+=("$cmd")
        fi
    done
    
    if [ ${#missing_commands[@]} -gt 0 ]; then
        echo "ERROR: Missing required commands: ${missing_commands[*]}" >&2
        echo "Please install the missing utilities and try again." >&2
        log_message "ERROR: Missing commands: ${missing_commands[*]}"
        exit 1
    fi
}

# Main function
main() {
    # Check if required commands exist
    check_commands
    
    # Load thresholds
    load_thresholds
    
    # Log program start
    log_message "System monitor script started"
    
    # Main menu loop
    while true; do
        display_menu
        read -r choice
        
        case "$choice" in
            1)
                display_system_status
                echo ""
                read -p "Press Enter to continue..."
                ;;
            2)
                set_thresholds
                ;;
            3)
                view_logs
                ;;
            4)
                clear_logs
                ;;
            5)
                continuous_monitoring
                ;;
            6)
                log_message "System monitor script exited"
                echo "Goodbye!"
                exit 0
                ;;
            *)
                echo "ERROR: Invalid option. Please select a number between 1 and 6."
                sleep 2
                ;;
        esac
    done
}

# Run main function
main
