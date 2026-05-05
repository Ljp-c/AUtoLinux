# File Information Utility

This C program provides information about a file specified as a command-line argument.

## Functionality

The program takes a file path as input and displays the following information:
- User ID of the file's owner
- Inode number
- Number of hard links
- File mode (permissions) in a human-readable format (e.g., `-rwxr-xr--`)

## How to Compile and Run

1.  **Compile the code:**
    ```bash
    gcc fileexecute2.c -o fileinfo
    ```

2.  **Run the program:**
    ```bash
    ./fileinfo <file_path>
    ```
    Replace `<file_path>` with the path to the file you want to inspect.

## Code Description

- `main`: The entry point of the program. It retrieves the file path from the command-line arguments and uses the `stat` system call to get file information.
- `mode_to_string`: A helper function that converts the `st_mode` field from the `stat` structure into a 10-character string representing the file type and permissions.

## Directory Listing Utility

This C program lists the files in a directory specified as a command-line argument.

### Functionality

The program takes a directory path as input and displays the names of the files inside it.

### How to Compile and Run

1.  **Compile the code:**
    ```bash
    gcc fileexecute3_dir.c -o listdir
    ```

2.  **Run the program:**
    ```bash
    ./listdir <directory_path>
    ```
    Replace `<directory_path>` with the path to the directory you want to inspect.
