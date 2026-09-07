#!/bin/bash

################################################################################
# lab3_demo.sh
# 
# Lab 3: System Calls and Process Management Demonstration
# This script demonstrates commands and programs covered in Lab 3.
#
# Usage: bash lab3_demo.sh
################################################################################

echo "==================================================================="
echo "  Lab 3: System Calls and Process Management"
echo "==================================================================="
echo ""

# Navigate to programs directory
cd "$(dirname "$0")/../programs" 2>/dev/null || {
    echo "ERROR: Cannot find programs directory"
    exit 1
}

echo "Current directory: $(pwd)"
echo ""

# Part 1: mkdir command
echo "==================================================================="
echo "PART 1: mkdir Command"
echo "==================================================================="
echo ""

echo "1. Creating a simple directory:"
mkdir demo_dir 2>/dev/null
if [ -d "demo_dir" ]; then
    echo "   ✓ Created directory 'demo_dir'"
    ls -ld demo_dir
else
    echo "   Directory already exists or creation failed"
fi
echo ""

echo "2. Creating nested directories with -p:"
mkdir -p demo_dir/subdir1/subdir2 2>/dev/null
echo "   ✓ Created nested directories"
ls -lR demo_dir
echo ""

echo "3. Creating multiple directories:"
mkdir dir1 dir2 dir3 2>/dev/null
echo "   ✓ Created directories: dir1, dir2, dir3"
ls -ld dir* 2>/dev/null
echo ""

# Part 2: chmod command
echo "==================================================================="
echo "PART 2: chmod Command"
echo "==================================================================="
echo ""

# Create test file
echo "Test file content" > test_permissions.txt

echo "1. Original file permissions:"
ls -l test_permissions.txt
echo ""

echo "2. Changing permissions to 644 (rw-r--r--):"
chmod 644 test_permissions.txt
ls -l test_permissions.txt
echo ""

echo "3. Changing permissions to 755 (rwxr-xr-x):"
chmod 755 test_permissions.txt
ls -l test_permissions.txt
echo ""

echo "4. Changing permissions to 600 (rw-------):"
chmod 600 test_permissions.txt
ls -l test_permissions.txt
echo ""

# Part 3: Compile C programs
echo "==================================================================="
echo "PART 3: Compiling C Programs"
echo "==================================================================="
echo ""

programs=("mkdir_example" "chmod_example" "fork_example" "getpid_example" "wait_example")

for prog in "${programs[@]}"; do
    echo "Compiling ${prog}.c..."
    if gcc "${prog}.c" -o "$prog" 2>/dev/null; then
        echo "   ✓ SUCCESS: ${prog} compiled"
    else
        echo "   ✗ FAILED: ${prog} compilation failed"
    fi
done
echo ""

# Part 4: Run C programs
echo "==================================================================="
echo "PART 4: Running System Call Programs"
echo "==================================================================="
echo ""

if [ -f "mkdir_example" ]; then
    echo "Running mkdir_example:"
    echo "-------------------------------------------------------------------"
    ./mkdir_example
    echo "-------------------------------------------------------------------"
    echo ""
fi

if [ -f "chmod_example" ]; then
    echo "Running chmod_example:"
    echo "-------------------------------------------------------------------"
    ./chmod_example
    echo "-------------------------------------------------------------------"
    echo ""
fi

if [ -f "getpid_example" ]; then
    echo "Running getpid_example:"
    echo "-------------------------------------------------------------------"
    ./getpid_example
    echo "-------------------------------------------------------------------"
    echo ""
fi

if [ -f "fork_example" ]; then
    echo "Running fork_example:"
    echo "-------------------------------------------------------------------"
    ./fork_example
    echo "-------------------------------------------------------------------"
    echo ""
fi

if [ -f "wait_example" ]; then
    echo "Running wait_example:"
    echo "-------------------------------------------------------------------"
    ./wait_example
    echo "-------------------------------------------------------------------"
    echo ""
fi

# Clean up
echo "==================================================================="
echo "  Cleaning Up Demo Files"
echo "==================================================================="
echo ""

# Remove directories created by demos
rm -rf demo_dir dir1 dir2 dir3 2>/dev/null
rm -rf test_dir private_dir dir_777 dir_755 dir_644 2>/dev/null
rm -f test_permissions.txt test_file.txt 2>/dev/null

# Remove compiled programs
for prog in "${programs[@]}"; do
    rm -f "$prog" 2>/dev/null
done

echo "✓ Cleanup complete"
echo ""

echo "==================================================================="
echo "  Lab 3 Demonstration Complete!"
echo "==================================================================="
echo ""
echo "Commands and Concepts Covered:"
echo "  • mkdir              - Create directories"
echo "  • mkdir -p           - Create nested directories"
echo "  • chmod              - Change file permissions"
echo "  • chmod 777/755/644  - Different permission patterns"
echo "  • fork()             - Create child processes"
echo "  • getpid()           - Get process ID"
echo "  • getppid()          - Get parent process ID"
echo "  • wait()             - Wait for child process"
echo ""
echo "To run individual examples:"
echo "  cd lab3/programs"
echo "  gcc program_name.c -o program_name"
echo "  ./program_name"
echo ""
echo "For detailed documentation, see lab3/commands/ folder"
echo ""
