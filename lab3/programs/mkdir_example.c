/*
 * mkdir_example.c
 * 
 * Demonstrates creating directories using mkdir() system call
 * Compile: gcc mkdir_example.c -o mkdir_example
 * Run: ./mkdir_example
 */

#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <string.h>

int main() {
    printf("=== mkdir() System Call Demonstration ===\n\n");
    
    // Example 1: Create a simple directory
    printf("1. Creating directory 'test_dir'...\n");
    if (mkdir("test_dir", 0755) == 0) {
        printf("   SUCCESS: Directory 'test_dir' created\n");
        printf("   Permissions: rwxr-xr-x (0755)\n");
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    // Example 2: Create a private directory
    printf("2. Creating private directory 'private_dir'...\n");
    if (mkdir("private_dir", 0700) == 0) {
        printf("   SUCCESS: Directory 'private_dir' created\n");
        printf("   Permissions: rwx------ (0700)\n");
    } else {
        printf("   ERROR: %s\n", strerror(errno));
    }
    printf("\n");
    
    // Example 3: Try to create existing directory (will fail)
    printf("3. Attempting to create 'test_dir' again (should fail)...\n");
    if (mkdir("test_dir", 0755) == 0) {
        printf("   SUCCESS: Directory created\n");
    } else {
        printf("   ERROR: %s\n", strerror(errno));
        printf("   (This is expected - directory already exists)\n");
    }
    printf("\n");
    
    // Example 4: Different permission combinations
    printf("4. Creating directories with different permissions:\n");
    
    const char *dirs[] = {
        "dir_777", "dir_755", "dir_644"
    };
    mode_t perms[] = {
        0777, 0755, 0644
    };
    const char *perm_strings[] = {
        "rwxrwxrwx (777)", "rwxr-xr-x (755)", "rw-r--r-- (644)"
    };
    
    for (int i = 0; i < 3; i++) {
        printf("   Creating '%s' with %s...\n", dirs[i], perm_strings[i]);
        if (mkdir(dirs[i], perms[i]) == 0) {
            printf("   SUCCESS\n");
        } else {
            printf("   ERROR: %s\n", strerror(errno));
        }
    }
    printf("\n");
    
    // Verification
    printf("5. Verification:\n");
    printf("   Run 'ls -l' to see the created directories:\n");
    printf("   $ ls -l | grep dir\n\n");
    
    printf("=== Demonstration Complete ===\n");
    printf("\nCleanup: To remove created directories, run:\n");
    printf("  rmdir test_dir private_dir dir_777 dir_755 dir_644\n\n");
    
    return 0;
}
