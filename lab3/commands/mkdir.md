# mkdir - Make Directory

## Aim

To understand and use the `mkdir` command and system call for creating directories in Linux.

## Command

```bash
mkdir [options] directory_name
```

## Description

The `mkdir` command creates new directories (folders) in the file system. It's one of the most fundamental file system operations.

## Basic Usage

### Create a single directory:
```bash
mkdir ABCD
```

This creates a directory named `ABCD` in the current location.

### Verify creation:
```bash
ls -l
```

You should see:
```
drwxr-xr-x 2 user group 4096 date time ABCD
```

The `d` at the beginning indicates it's a directory.

## Common Options

### Create parent directories automatically (-p):
```bash
mkdir -p parent/child/grandchild
```

Without `-p`, this would fail if `parent` or `child` don't exist. With `-p`, all intermediate directories are created.
The long option `--parents` has the same effect:

```bash
mkdir --parents parent/child/grandchild
```

### Create multiple directories:
```bash
mkdir dir1 dir2 dir3
```

This creates three directories at once.

### Set permissions while creating (-m):
```bash
mkdir -m 755 mydir
```

Creates `mydir` with permissions set to 755 (rwxr-xr-x).

### Verbose output (-v):
```bash
mkdir -v ABCD
```

Prints a message for each directory created:
```
mkdir: created directory 'ABCD'
```
The long option `--verbose` is an alias for `-v`.

## Examples

```bash
# Create a simple directory
mkdir projects

# Create nested directories
mkdir -p work/code/python

# Create multiple directories
mkdir docs src tests

# Create with specific permissions
mkdir -m 700 private_folder

# Combine options
mkdir -pv parent/child/grandchild

# Long option forms
mkdir --parents --verbose parent/child/grandchild
```

## System Call: mkdir()

In C programming, you can create directories using the `mkdir()` system call.

### Header:
```c
#include <sys/stat.h>
#include <sys/types.h>
```

### Syntax:
```c
int mkdir(const char *pathname, mode_t mode);
```

### Parameters:
- **pathname**: Path of the directory to create
- **mode**: Permission bits (e.g., 0755)

### Return value:
- **0**: Success
- **-1**: Error (check errno)

### Example Program:

See [programs/mkdir_example.c](../programs/mkdir_example.c) for a complete C program demonstrating directory creation with error handling.

## Common Errors

### Directory already exists:
```bash
$ mkdir ABCD
mkdir: cannot create directory 'ABCD': File exists
```

**Solution:** Check if the directory exists first, or use a different name.

### No permission:
```bash
$ mkdir /root/test
mkdir: cannot create directory '/root/test': Permission denied
```

**Solution:** Ensure you have write permissions in the parent directory.

### Parent directory doesn't exist:
```bash
$ mkdir parent/child
mkdir: cannot create directory 'parent/child': No such file or directory
```

**Solution:** Use `mkdir -p parent/child` to create parent directories.

## Practical Use Cases

1. **Project setup:**
   ```bash
   mkdir -p myproject/{src,docs,tests,build}
   ```

2. **Backup organization:**
   ```bash
   mkdir -p backups/$(date +%Y/%m/%d)
   ```

3. **Temporary directories:**
   ```bash
   mkdir -m 700 /tmp/myapp_$$
   ```

## Related Commands

- `rmdir`: Remove empty directories
- `rm -r`: Remove directories and their contents
- `ls -l`: List directory contents and verify creation
- `chmod`: Change directory permissions after creation

## Summary

```bash
mkdir dirname              # Create directory
mkdir -p path/to/dir      # Create nested directories
mkdir --parents path/to/dir # Long form of -p
mkdir dir1 dir2           # Create multiple directories
mkdir -m 755 dirname      # Create with specific permissions
mkdir -v dirname          # Verbose output
mkdir --verbose dirname   # Long form of -v
```

Key points:
- Creates new directories
- Use `-p` for nested directories
- Default permissions depend on umask
- Returns error if directory already exists (without `-p`)
