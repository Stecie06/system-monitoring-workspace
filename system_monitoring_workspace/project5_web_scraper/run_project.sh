#!/bin/bash

echo "========================================="
echo "  PROJECT 5: MULTI-THREADED WEB SCRAPER"
echo "========================================="
echo "   C Implementation with POSIX Threads"
echo "========================================="

# Check if we're in WSL
if grep -q Microsoft /proc/version; then
    echo "🌐 Running in WSL environment"
    # Install build-essential if needed
    if ! command -v gcc &> /dev/null; then
        echo "📦 Installing build tools..."
        sudo apt update && sudo apt install -y build-essential
    fi
fi

# Compile the C program with pthreads
echo "🔨 Compiling web_scraper.c with pthreads..."
gcc -Wall -Wextra -pthread -o web_scraper web_scraper.c

if [ $? -eq 0 ]; then
    echo "✅ Compilation successful!"
    echo "🚀 Starting Multi-threaded Web Scraper..."
    echo ""
    ./web_scraper
else
    echo "❌ Compilation failed!"
    echo ""
    echo "📋 SOURCE CODE ANALYSIS:"
    echo "-----------------------"
    echo "Lines of code: $(wc -l < web_scraper.c)"
    echo "Functions: $(grep -c "^[a-zA-Z_].*(" web_scraper.c | head -1)"
    echo "Thread operations: $(grep -c "pthread_" web_scraper.c)"
    echo ""
    echo "The C code demonstrates multi-threading with pthreads."
fi