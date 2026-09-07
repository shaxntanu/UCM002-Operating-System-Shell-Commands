# chmod - Change File Mode/Permissions

## Aim

To understand Linux file permissions and use the `chmod` command and system call to modify file access rights.

## Command

```bash
chmod [options] mode file
```

## Description

The `chmod` command changes the access permissions of files and directories. Linux permissions control who can read, write, or execute a file.

## Permission Types

### Three permission categories:
1. **r (read)**: View file contents or list directory contents
2. **w (write)**: Modify file or add/remove files in directory
3. **x (execute)**: Run file as program or access directory

### Three user classes:
1. **Owner/User**: The user who owns the file
2. **Group**: Users in the file's group
3. **Others**: All other users

## Numeric (Octal) Permissions

Permissions are represented as a 3-digit octal number:

```
chmod ABC file

A = Owner permissions
B = Group permissions  
C = Others permissions
```

### Permission values:
- **4** = read (r)
- **2** = write (w)
- **1** = execute (x)
- **0** = no permissions (-)

Add numbers to combine permissions:
- **7** (4+2+1) = rwx (read, write, execute)
- **6** (4+2) = rw- (read, write)
- **5** (4+1) = r-x (read, execute)
- **4** = r-- (read only)
- **3** (2+1) = -wx (write, execute)
- **2** = -w- (write only)
- **1** = --x (execute only)
- **0** = --- (no permissions)

## Common Permission Patterns

### 777 (rwxrwxrwx)
```bash
chmod 777 file
```
- Owner: read, write, execute
- Group: read, write, execute
- Others: read, write, execute

**Warning:** This is INSECURE. Everyone can do everything. Only use for testing/learning purposes, never in production!

### 755 (rwxr-xr-x)
```bash
chmod 755 script.sh
```
- Owner: read, write, execute
- Group: read, execute
- Others: read, execute

**Use case:** Executable scripts, programs that others should run but not modify.

### 644 (rw-r--r--)
```bash
chmod 644 document.txt
```
- Owner: read, write
- Group: read
- Others: read

**Use case:** Regular files that others should read but not modify.

### 700 (rwx------)
```bash
chmod 700 private_script.sh
```
- Owner: read, write, execute
- Group: no permissions
- Others: no permissions

**Use case:** Private files/scripts only the owner should access.

### 600 (rw-------)
```bash
chmod 600 secrets.txt
```
- Owner: read, write
- Group: no permissions
- Others: no permissions

**Use case:** Private data files, SSH keys, configuration files with passwords.

## Examples

```bash
# Make script executable by owner
chmod 744 script.sh

# Make file readable by everyone, writable by owner
chmod 644 document.txt

# Remove all permissions for group and others
chmod 700 private_folder

# Full permissions for everyone (INSECURE - for demo only)
chmod 777 test_file

# Recursive: apply to directory and all contents
chmod -R 755 myproject/
```

## Viewing Permissions

Use `ls -l` to view file permissions:

```bash
$ ls -l myfile.txt
-rw-r--r-- 1 user group 1234 date time myfile.txt
```

Breaking down `-rw-r--r--`:
- First character: `-` (file) or `d` (directory)
- Next 3: `rw-` = owner permissions (read, write)
- Next 3: `r--` = group permissions (read)
- Last 3: `r--` = others permissions (read)

This is permission `644`.

## Symbolic Mode (Alternative)

Instead of numbers, you can use symbolic notation:

```bash
# Add execute permission for owner
chmod u+x script.sh

# Remove write permission for group
chmod g-w file.txt

# Add read permission for everyone
chmod a+r document.txt

# Set specific permissions
chmod u=rwx,g=rx,o=rx script.sh
```

Symbols:
- **u** = user/owner
- **g** = group
- **o** = others
- **a** = all (ugo)
- **+** = add permission
- **-** = remove permission
- **=** = set exact permission

## System Call: chmod()

In C programming, you can change permissions using the `chmod()` system call.

### Header:
```c
#include <sys/stat.h>
```

### Syntax:
```c
int chmod(const char *pathname, mode_t mode);
```

### Parameters:
- **pathname**: Path to the file
- **mode**: Permission bits (e.g., 0755)

### Return value:
- **0**: Success
- **-1**: Error (check errno)

### Permission constants:
```c
S_IRUSR  // Owner read
S_IWUSR  // Owner write
S_IXUSR  // Owner execute
S_IRGRP  // Group read
S_IWGRP  // Group write
S_IXGRP  // Group execute
S_IROTH  // Others read
S_IWOTH  // Others write
S_IXOTH  // Others execute
```

### Example Program:

See [programs/chmod_example.c](../programs/chmod_example.c) for a complete C program demonstrating permission changes with error handling.

## Common Errors

### Permission denied:
```bash
$ chmod 755 /etc/passwd
chmod: changing permissions of '/etc/passwd': Operation not permitted
```

**Reason:** You don't own the file and you're not root.

### File not found:
```bash
$ chmod 644 nonexistent.txt
chmod: cannot access 'nonexistent.txt': No such file or directory
```

**Solution:** Check the filename and path.

## Security Best Practices

1. **Never use 777 in production** - it's a security risk
2. **Use 700/600 for private files** - SSH keys, passwords, etc.
3. **Use 755 for scripts/programs** - allows execution without modification
4. **Use 644 for regular files** - readable by all, writable by owner
5. **Be careful with recursive chmod** - `-R` affects all files in directory

## Practical Examples

### Make script executable:
```bash
chmod +x myscript.sh
# or
chmod 755 myscript.sh
```

### Secure SSH private key:
```bash
chmod 600 ~/.ssh/id_rsa
```

### Set permissions on web directory:
```bash
chmod -R 755 /var/www/html
```

### Create private directory:
```bash
mkdir private_data
chmod 700 private_data
```

## Related Commands

- `ls -l`: View file permissions
- `chown`: Change file owner
- `chgrp`: Change file group
- `umask`: Set default permission mask

## Summary

```bash
chmod 777 file    # rwxrwxrwx (insecure - demo only)
chmod 755 file    # rwxr-xr-x (typical for scripts)
chmod 644 file    # rw-r--r-- (typical for files)
chmod 700 file    # rwx------ (private executable)
chmod 600 file    # rw------- (private file)
chmod +x file     # Add execute permission
chmod -R 755 dir  # Recursive
```

Key points:
- Controls who can read, write, and execute files
- Use octal notation (777, 755, 644) or symbolic (u+x, g-w)
- Never use 777 in production systems
- Always use 600/700 for sensitive files
