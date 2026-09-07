/*
 * chmod_example.c
 * 
 * Demonstrates changing file permissions using chmod() system call
 * Compile: gcc chmod_example.c -o chmod_example
 * Run: ./chmod_example
 */

#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

void print_permissions(mode_t mode) {
    printf("   ");
    printf((mode & S_IRUSR) ? "r" : "-");
    printf((mode & S_IWUSR) ? "w" : "-");
    printf((mode & S_IXUSR) ? "x" : "-");
    printf((mode & S_IRGRP) ? "r" : "-");
    printf((mode & S_IWGRP) ? "w" : "-");
    printf((mode & S_IXGRP) ? "x" : "-");
    printf((mode & S_IROTH) ? "r" : "-");
    printf((mode & S_IWOTH) ? "w" : "-");
    printf((mode & S_IXOTH) ? "x" : "-");
    printf(" (%03o)\n", mode & 0777);
}

void show_file_permissions(const char *filename) {
    struct stat st;
    if (stat(filename, &st) == 0) {
        printf("   Current permissions of '%s':\n", filename);
        print_permissions(st.st_mode);
    } else {
        printf("   ERROR: Cannot stat file: %s\n", strerror(errno));
    }
}

int main() {
    const char *filename = "test_file.txt";
    
    printf("=== chmod() System Call Demonstration ===\n\n");
    
    // Create a test file
    printf("1. Creating test file '%s'...\n", filename);
    int fd = creat(filename, 0644);
    if (fd < 0) {
        printf("   ERROR: Cannot create file: %s\n", strerror(errno));
        return 1;
    }
    write(fd, "This is a test file\n", 20);
    close(fd);
    printf("   SUCCESS: File created\n");
    show_file_permissions(filename);
    printf("\n");
    
    // Example 1: Change to 755
    printf("2. Changing permissions to 755 (rwxr-xr-x)...\n");
    if (chmod(filename, 0755) == 0) {
        printf("   SUCCESS\n");
        show_file_permissions(filename);
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    // Example 2: Change to 600
    printf("3. Changing permissions to 600 (rw-------)...\n");
    if (chmod(filename, 0600) == 0) {
        printf("   SUCCESS\n");
        show_file_permissions(filename);
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    // Example 3: Change to 777 (insecure)
    printf("4. Changing permissions to 777 (rwxrwxrwx)...\n");
    printf("   WARNING: 777 is insecure - for demonstration only!\n");
    if (chmod(filename, 0777) == 0) {
        printf("   SUCCESS\n");
        show_file_permissions(filename);
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    // Example 4: Using symbolic constants
    printf("5. Using symbolic constants (S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)...\n");
    mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;  // 644
    printf("   This is equivalent to 644 (rw-r--r--)\n");
    if (chmod(filename, mode) == 0) {
        printf("   SUCCESS\n");
        show_file_permissions(filename);
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    // Example 5: Restore reasonable permissions
    printf("6. Restoring reasonable permissions (644)...\n");
    if (chmod(filename, 0644) == 0) {
        printf("   SUCCESS\n");
        show_file_permissions(filename);
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    printf("=== Demonstration Complete ===\n");
    printf("\nVerification:\n");
    printf("  Run: ls -l %s\n", filename);
    printf("\nCleanup:\n");
    printf("  rm %s\n\n", filename);
    
    printf("Permission Summary:\n");
    printf("  777 (rwxrwxrwx) - Full access for everyone (INSECURE)\n");
    printf("  755 (rwxr-xr-x) - Owner full, others read/execute\n");
    printf("  644 (rw-r--r--) - Owner read/write, others read only\n");
    printf("  600 (rw-------) - Owner read/write only (private)\n");
    printf("  700 (rwx------) - Owner full access only (private)\n\n");
    
    return 0;
}
