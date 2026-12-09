# C Mini Grep Utility

A command-line utility written in C that replicates core functionality of Unix `grep`. It searches files for lines matching a specified regular expression and displays matching lines with their corresponding filenames and line numbers.

## Features

- **Regular Expression Matching:** Uses POSIX regular expressions to search for patterns within text files.
- **Case-Insensitive Search (`-i`):** Performs case-insensitive matching.
- **Recursive Directory Search (`-r`):** Searches files within a directory and its subdirectories.
- **Match Count (`-c`):** Displays the number of matching lines in each file instead of printing the matching lines.
- **Multiple File Support:** Accepts multiple file and directory paths as input.
- **Line Number Reporting:** Displays the line number associated with each matching line.
- **Match Highlighting:** Highlights matching portions of text using ANSI escape sequences.
- **Error Handling:** Handles invalid paths, unsupported file types, and filesystem errors.

## Requirements

- GCC or another compatible C compiler
- GNU Make
- Unix-like environment (Linux, macOS, or WSL)

## Building

Clone the repository:

```bash
git clone https://github.com/WhoThisPerson/minigrep.git
cd minigrep
```

Compile the program using Make:

```bash
make
```

This generates the `minigrep` executable (or `minigrep.exe` on Windows).

### Debug Build

To compile with debugging information and enabled debug logging:

```bash
make debug
```

### Clean Build Files

Remove the generated executable:

```bash
make clean
```

## Usage

```bash
./minigrep [options] pattern [file/directory...]
```

### Available Options

| Option | Description |
|:---:|---|
| `-i` | Perform case-insensitive matching |
| `-c` | Display the number of matching lines instead of matching lines |
| `-r` | Recursively search directories |

### Examples

Search for lines containing `hello`:

```bash
./minigrep hello sample.txt
```

Perform a case-insensitive search:

```bash
./minigrep -i hello sample.txt
```

Search for a regular expression:

```bash
./minigrep "[0-9]+" sample.txt
```

Display the number of matching lines:

```bash
./minigrep -c hello sample.txt
```

Search recursively through a directory:

```bash
./minigrep -r hello ./src
```

Search multiple files:

```bash
./minigrep hello file1.txt file2.txt
```

## Exit Status

- **0:** At least one matching line was found.
- **1:** No matching lines were found.

## Implementation Details

- Uses `getopt_long()` to parse command-line options.
- Uses POSIX regular expressions (`regex.h`) for pattern compilation and line matching.
- Uses `getline()` to read files one line at a time.
- Uses `opendir()` and `readdir()` for directory traversal.
- Uses recursive path processing to handle nested directories.
- Tracks line counts, match counts, and file-level results using a `RESULTS` structure.
- Uses ANSI escape sequences to highlight matching text.
- Uses a Makefile to simplify compilation and provide separate debug and clean targets.