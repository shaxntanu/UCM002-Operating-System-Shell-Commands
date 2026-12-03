# Lab 1: Basic Shell Commands and Navigation

Basic shell commands for navigation, listing files, and handling paths with spaces.

## Commands Covered

### Navigation
- **pwd** - Print Working Directory
- **pwd -L / pwd -P** - Print logical or physical path
- **cd** - Change Directory
- **cd ..** - Move to parent directory
- **cd ~** - Move to home directory

### Listing Files
- **ls** - List Files and Directories
- **ls -l** - Long format listing
- **ls -a** - Show hidden files
- **ls -lS** - List sorted by size
- **ls -d \*/** - List only directories
- **ls -h / -R / -t / -r / -S / -i / -F / -1** - Size, recursive, sorting, inode, type-marker, and one-entry-per-line options

### Screen Management
- **clear** - Clear Terminal Screen

### Paths and Quoting
- **" "** - Double quotes for paths with spaces
- **' '** - Single quotes for paths with spaces
- **\\** - Backslash to escape spaces

### Help
- **man** - Manual Pages

## Quick Reference

| Command | Purpose | Example |
|---------|---------|---------|
| `pwd` | Show current directory | `pwd` |
| `pwd -L` | Show logical path | `pwd -L` |
| `pwd -P` | Resolve symbolic links in the path | `pwd -P` |
| `cd <dir>` | Change directory | `cd Documents` |
| `cd ..` | Go to parent directory | `cd ..` |
| `cd ~` | Go to home directory | `cd ~` |
| `ls` | List files | `ls` |
| `ls -l` | List with details | `ls -l` |
| `ls -a` | List all (including hidden) | `ls -a` |
| `ls -lS` | List sorted by size | `ls -lS` |
| `ls -d */` | List only directories | `ls -d */` |
| `ls -lh` | Show long listing with readable sizes | `ls -lh` |
| `ls -la` | Show hidden entries in long format | `ls -la` |
| `ls -R` | List contents recursively | `ls -R` |
| `ls -lt` | Sort by modification time | `ls -lt` |
| `ls -r` | Reverse the selected sort order | `ls -r` |
| `ls -S` | Sort by size | `ls -S` |
| `ls -i` | Show inode numbers | `ls -i` |
| `ls -F` | Add file-type markers | `ls -F` |
| `ls -1` | Print one entry per line | `ls -1` |
| `clear` | Clear screen | `clear` |
| `"path name"` | Quote path with spaces | `cd "my projects"` |
| `'path name'` | Quote path with spaces | `cd 'my projects'` |
| `path\ name` | Escape space in path | `cd my\ projects` |
| `man <command>` | Show manual | `man ls` |

## Running the Demo

```bash
cd lab1/scripts
bash lab1_demo.sh
```

## Documentation

Detailed documentation for each command is available in the `commands/` directory:

- [pwd.md](commands/pwd.md) - Print Working Directory
- [cd.md](commands/cd.md) - Change Directory
- [ls.md](commands/ls.md) - List Files and Directories
- [clear.md](commands/clear.md) - Clear Terminal Screen
- [paths-and-quoting.md](commands/paths-and-quoting.md) - Handling Paths with Spaces
- [man.md](commands/man.md) - Manual Pages
