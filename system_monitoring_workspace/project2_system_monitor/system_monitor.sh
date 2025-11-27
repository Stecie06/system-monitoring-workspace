
#!/bin/bash

# Simple System Monitor for Beginners
LOG_FILE="system.log"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

# Function to get system info
get_cpu_usage() {
    echo "25"  # Simulated for Windows
}

get_memory_usage() {
    echo "60"  # Simulated for Windows
}

get_disk_usage() {
    echo "45"  # Simulated for Windows
}

show_menu() {
    clear
    echo -e "${BLUE}"
    echo "╔══════════════════════════════╗"
    echo "║    SYSTEM MONITOR MENU       ║"
    echo "╠══════════════════════════════╣"
    echo "║ 1.  View System Status     ║"
    echo "║ 2.  Real-time Monitoring   ║"
    echo "║ 3.  View Logs              ║"
    echo "║ 4.  Exit                   ║"
    echo "╚══════════════════════════════╝"
    echo -e "${NC}"
}

view_status() {
    local cpu=$(get_cpu_usage)
    local memory=$(get_memory_usage)
    local disk=$(get_disk_usage)
    
    echo ""
    echo -e "${BLUE}=== SYSTEM STATUS ===${NC}"
    echo -e "  CPU Usage:    ${cpu}%"
    echo -e " Memory Usage: ${memory}%"
    echo -e " Disk Usage:   ${disk}%"
    echo -e "=========================${NC}"
    
    # Log the status
    echo "$(date): CPU=$cpu% Memory=$memory% Disk=$disk%" >> "$LOG_FILE"
    echo " Status logged to system.log"
}

real_time_monitor() {
    echo ""
    echo -e "${GREEN}Starting real-time monitoring...${NC}"
    echo "Press Ctrl+C to stop"
    echo ""
    
    for i in {1..5}; do
        local cpu=$(get_cpu_usage)
        local memory=$(get_memory_usage)
        local disk=$(get_disk_usage)
        
        echo -e "Cycle $i:  ${cpu}%  ${memory}%  ${disk}%"
        sleep 2
    done
}

main() {
    echo "========================================="
    echo "  SYSTEM MONITOR - WINDOWS/GIT BASH VERSION"
    echo "========================================="
    
    while true; do
        show_menu
        read -p "Select option [1-4]: " choice
        
        case $choice in
            1) 
                view_status
                read -p "Press Enter to continue..."
                ;;
            2)
                real_time_monitor
                read -p "Press Enter to continue..."
                ;;
            3)
                echo ""
                echo "=== SYSTEM LOGS ==="
                if [[ -f "$LOG_FILE" ]]; then
                    cat "$LOG_FILE"
                else
                    echo "No logs yet."
                fi
                read -p "Press Enter to continue..."
                ;;
            4)
                echo "Goodbye!"
                exit 0
                ;;
            *)
                echo "Invalid option!"
                sleep 1
                ;;
        esac
    done
}

main
