# sort-of

A C++ sorting library. Sort of.

## Sorting algorithms

| Function | Description | Cursedness |
|:---|:---|:---:|
| `miracle_sort` | Waits indefinitely for the array to magically become sorted. | 95% |
| `bogo_sort` | Randomly shuffles the array until it happens to be sorted. | 90% |
| `simple_sort` | Replaces the array with `1, 2, 3, ..., n`. | 75% |
| `overflow_sort` | Attempts to write to the maximum possible integer index. | 100% |
| `unsort` | Shuffles the array until it is no longer sorted. | 85% |
| `maybe_sort` | Flips a coin to decide whether to sort the array. | 70% |
| `average_sort` | Calculates the average and replaces every element with it. | 90% |
| `stalin_sort` | Removes elements that don't follow ascending order by replacing them with zero. | 95% |
| `ai_sort` | Sends the array to an AI and asks it to sort it. | 85% |
| `ls_sort` | Creates files named after the array elements and lets Linux `ls` sort them. | 100% |
| `quantum_sort` | Sorts the array, protects its memory, and waits for a segmentation fault to collapse its quantum state. | 100% |
| `half_sort` | Sorts only the first half of the array. The rest is someone else's problem. | 80% |
| `bitmap_sort` | Uses a bitmap-like counting approach to reconstruct the sorted array. | 45% |
| `panic_sort` | Checks whether the array is sorted. If not, throws a runtime error and panics. | 95% |
| `sudo_sort` | Refuses to sort unless the program is running with root privileges. | 100% |
| `manual_sort` | Asks the user to manually enter the sorted array. | 85% |
| `recursive_sort` | Shuffles the array and recursively calls itself until it becomes sorted. Recursive bogo sort. | 100% |
| `capitalism_sort` | Assigns every element a random amount of wealth and sorts them according to their economic status. | 100% |
| `kernel_sort` | Behavior not tested for now, might give you a kernel panic. An array cannot be unsorted if it doesn't exist. | 110% |
| `windows_sort` | Sorts the array using bubble sort, then has a 20% chance of shutting down your computer. | 100% |
| `python_sort` | Outsources the sorting to Python's built-in `sorted()` function by launching a separate Python process. C++ can't be bothered. | 85% |
| `compiler_sort` | Generates a C++ program, compiles it with g++, executes it, and copies the sorted result back. | 110% |
| `vm_sort` | Boots an entire Linux virtual machine using QEMU, sends the array over a serial connection, sorts it inside the VM using BusyBox, and retrieves the result. | 120% |
| `sql_sort` | Creates a temporary PostgreSQL server, creates a database, inserts the array, executes `ORDER BY`, retrieves the sorted values, and destroys the entire database cluster. | 150% |

## Dependencies

- C++17 or newer
- Linux / POSIX environment (some algorithms use system-specific functionality)
- [libcurl](https://curl.se/libcurl/)
- [nlohmann/json](https://github.com/nlohmann/json)
- Python 3 (required by `python_sort`)
- g++ (required by `compiler_sort`)
- QEMU (`qemu-system-x86_64`, required by `vm_sort`)
- A custom-built Linux kernel and initramfs containing BusyBox (required by `vm_sort`)
- PostgreSQL (`initdb`, `pg_ctl`, `createdb`, and `psql`, required by `sql_sort`)

## AI sorting

`ai_sort` requires a Groq API key.

Create a `.env` file in your working directory:

```env
GROQ_API_KEY=your_api_key_here
```

Get an API key from [Groq](https://console.groq.com/).

## Virtual machine sorting

`vm_sort` takes sorting to an entirely unnecessary level by booting a complete Linux virtual machine just to sort an array of integers.

How it works:

1. Starts a QEMU virtual machine.
2. Boots a custom-compiled Linux kernel.
3. Loads a custom initramfs containing BusyBox.
4. Sends the array to the VM through a serial connection.
5. The guest Linux system sorts the numbers using `busybox sort -n`.
6. The sorted numbers are sent back to the host.
7. QEMU shuts down, leaving the host with a sorted array.

### Configuration

By default, `vm_sort` expects these files in the current working directory:

| Environment variable | Default |
|:---|:---|
| `QEMU_SYSTEM_X86_64` | `qemu-system-x86_64` |
| `QEMU_SORT_KERNEL` | `bzImage` |
| `QEMU_SORT_INITRAMFS` | `initramfs.cpio.gz` |

You need to build a Linux kernel with serial console support and prepare an initramfs containing BusyBox and the sorting script.

**Why?**

Because apparently calling `std::sort()` was too easy.

It literally boots another operating system to sort an array that already exists in memory.

## SQL sorting

`sql_sort` takes sorting to an entirely unnecessary level by launching a complete PostgreSQL server just to sort an array.

How it works:

1. Creates a temporary directory for the database cluster.
2. Initializes a fresh PostgreSQL cluster using `initdb`.
3. Starts PostgreSQL on a randomly selected localhost TCP port.
4. Creates a database named `sortdb`.
5. Creates a table containing the array values.
6. Inserts the values using PostgreSQL's `COPY` command.
7. Executes `SELECT value FROM numbers ORDER BY value ASC`.
8. Retrieves the sorted values using `psql`.
9. Copies the result back into the original array.
10. Stops PostgreSQL and deletes the temporary database cluster.

### Dependencies and configuration

Install PostgreSQL on Arch Linux:

```bash
sudo pacman -S postgresql
```

The following executables must be available in `PATH`:

- `initdb`
- `pg_ctl`
- `createdb`
- `psql`

No environment variables or existing PostgreSQL server configuration are required.

`sql_sort` creates its own temporary database cluster and uses trust authentication for its local temporary connection. It does not use or modify your existing PostgreSQL databases.

**Why?**

Because apparently using `std::sort()` was too easy.

It starts an entire database server, creates a database, and executes an SQL query just to sort five integers.

## Usage

Include the header in your C++ project:

```cpp
#include "sort-of.hpp"
```

All sorting functions operate directly on an integer array and take two arguments:

```cpp
int arr[] = {5, 2, 8, 1, 3};
int n = sizeof(arr) / sizeof(arr[0]);

bitmap_sort(arr, n);
```

## Warnings

Some algorithms are intentionally dangerous or impractical:

- `overflow_sort` invokes undefined behavior and can crash your program.
- `quantum_sort` manipulates memory protection and signal handlers.
- `recursive_sort` can cause a stack overflow.
- `miracle_sort` can run forever.
- `bogo_sort` has no guaranteed practical completion time.
- `ai_sort` requires an internet connection and a valid API key.
- `python_sort` requires Python 3 to be installed and accessible through `python3`.
- `python_sort` creates temporary `input.txt` and `output.txt` files in the working directory.
- `windows_sort` has a 20% chance of attempting to shut down your computer.
- `kernel_sort` may crash your entire operating system.
- `compiler_sort` requires g++ and creates, compiles, and executes temporary source code.
- `vm_sort` requires QEMU, a working Linux kernel, and a valid initramfs. It starts a virtual machine and may consume significant system resources.
- `sql_sort` requires PostgreSQL utilities, starts a temporary database server, and consumes additional system resources. It must not be run as root.

Use at your own risk.

## Disclaimer

This library is not responsible for lost data, corrupted memory, existential crises, stack overflows, unexpected API bills, or questioning why you chose to sort an array this way.

**sort-of:** Because sometimes `std::sort` is just too easy.
