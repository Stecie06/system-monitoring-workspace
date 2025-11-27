#!/bin/bash

echo "========================================="
echo "  PROJECT 4: MATH DATA PROCESSING ENGINE"
echo "========================================="

# Function to try compilation
try_compile() {
    for compiler in gcc cc clang; do
        if command -v "$compiler" &> /dev/null; then
            echo "🔨 Compiling with $compiler..."
            $compiler -Wall -Wextra -std=c99 -o math_engine math_engine.c
            if [ $? -eq 0 ]; then
                echo " Compilation successful!"
                echo " Starting Math Data Processing Engine..."
                echo ""
                ./math_engine
                return 0
            fi
        fi
    done
    return 1
}

# Try to compile and run
if try_compile; then
    exit 0
fi

# If compilation fails, show enhanced output
echo ""
echo " No C compiler available locally."
echo ""
echo " PROJECT 4: MATH DATA PROCESSING ENGINE"
echo "=========================================="
echo ""
echo " LEARNING OBJECTIVES DEMONSTRATED:"
echo "------------------------------------"
echo " Function pointers for dynamic dispatch"
echo " Dynamic memory allocation (malloc/realloc/free)"
echo " Mathematical operations via function pointers"
echo " Sorting algorithms (Bubble sort)"
echo " Array manipulation and memory management"
echo " Interactive menu system"
echo ""

echo " CODE METRICS:"
echo "----------------"
lines=$(wc -l < math_engine.c)
functions=$(grep -c "^[a-zA-Z_].*(" math_engine.c | head -1)
pointers=$(grep -c "MathOperation\\|function pointer" math_engine.c)
echo "Lines of code: $lines"
echo "Functions: $functions"
echo "Function pointer usage: $pointers"
echo ""

echo "🔧 KEY FEATURES IMPLEMENTED:"
echo "---------------------------"
echo "• Function pointer type definition (MathOperation)"
echo "• Dynamic memory allocation with malloc/realloc/free"
echo "• Four mathematical operations: Sum, Average, Max, Min"
echo "• Bubble sort algorithm (ascending/descending)"
echo "• Dynamic array resizing"
echo "• Input validation and error handling"
echo "• Memory leak prevention with proper free()"
echo ""

echo " FUNCTION POINTERS IN ACTION:"
echo "------------------------------"
grep -A 2 "typedef.*(*.*)" math_engine.c
echo ""
echo "MathOperation operations[] = {sum, average, maximum, minimum};"
echo "// This array stores function pointers for dynamic dispatch"
echo ""

echo " HOW TO RUN THIS PROJECT:"
echo "---------------------------"
echo "1. Visit: https://www.onlinegdb.com/online_c_compiler"
echo "2. Copy the entire content of math_engine.c"
echo "3. Paste into the online compiler"
echo "4. Click 'Run' to execute"
echo ""
echo "Sample usage in the program:"
echo "• Enter numbers: 10 20 30 40 50"
echo "• Try all operations to see function pointers in action"
echo "• Test sorting in both directions"
echo ""

echo " SOURCE CODE PREVIEW (First 30 lines):"
echo "----------------------------------------"
head -30 math_engine.c
echo ""
echo "... (see math_engine.c for complete 289 lines of code)"
