#!/bin/bash
# config.sh
# Configuration variables and constants for System Monitor

# File paths
CONFIG_FILE=".monitor_config"
LOG_FILE="system_monitor.log"

# Default monitoring interval (seconds)
MONITORING_INTERVAL=60

# Default thresholds (percentage)
CPU_THRESHOLD=80
MEMORY_THRESHOLD=80
DISK_THRESHOLD=80

# Color codes for output
RED='\033[0;31m'
YELLOW='\033[1;33m'
GREEN='\033[0;32m'
NC='\033[0m' # No Color

