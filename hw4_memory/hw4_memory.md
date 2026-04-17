# Homework 4: Exploring Memory in a Real Operating System

**Spring 2026 | Florida International University**
**Due: April 17, 2026 (Thursday), 11:59 PM | Points: 100**

---

## 1. Overview

In this assignment, you will write C programs that explore **how a real Linux system manages memory**. Instead of simulating memory in a toy environment, you will use the Linux `/proc` filesystem to observe the concepts you learned in class — address spaces, virtual-to-physical mapping, page tables, and process isolation — running on an actual operating system.

By completing this assignment, you will:

- Observe a real process's virtual address space layout (Code, Data, Heap, Stack)
- Verify that virtual addresses are translated by the MMU using page tables
- See that `fork()` creates a separate address space with identical virtual addresses but independent data
- Perform manual address translation (VPN, offset, PFN) on a live process

---

## 2. Group Policy

- You may work **individually** or in a **group of up to 3 students**.
- If working in a group, only **one submission** is required per group.
- All group members must be listed in the README.md file.
- All group members will receive the same grade.

---

## 3. Getting Started

### 3.1 Environment

This assignment **must** be completed on a **Linux system**. You have several options:

- **FIU servers**: `onyx.cs.fiu.edu`, `quartz.cs.fiu.edu`, `diamond.cs.fiu.edu`, `ruby.cs.fiu.edu` (via SSH)
- **Your own Linux machine or VM** (Ubuntu 20.04+ recommended)
- **Docker container**: Use the course's Dev Container setup

**Note**: macOS and Windows (without WSL) do **not** have `/proc/self/maps` and will not work.

### 3.2 Starter Code

Download the starter code from Canvas. The package contains:

```
hw4_memory/
├── Makefile          # Build configuration (DO NOT MODIFY)
├── part_a.c          # Part A: your code goes here
├── part_b.c          # Part B: your code goes here
├── part_c.c          # Part C: your code goes here
├── README.md         # Template for your submission
└── sample_output/    # Reference outputs for comparison
    ├── part_a_sample.txt
    ├── part_b_sample.txt
    └── part_c_sample.txt
```

### 3.3 Compilation and Testing

```bash
# Compile all parts
make

# Run each part
./part_a
./part_b
./part_c

# Clean build files
make clean
```

---

## 4. Part A: Exploring Your Address Space (35 points)

### 4.1 Task

Write a program that **displays the virtual memory layout** of its own process by printing the addresses of variables in each region, then reading `/proc/self/maps` to show the actual memory map.

### 4.2 Requirements

Your program must:

1. **Declare variables in each memory region**:
   - A function pointer or use the address of `main` → **Code** segment
   - A global variable → **Data** segment
   - A `malloc`'d variable → **Heap** segment
   - A local variable → **Stack** segment

2. **Print the address of each variable** with a label indicating which region it belongs to.

3. **Read and parse `/proc/self/maps`** to display the memory regions of the current process. For each line in the maps file, print lines that contain: the program's own executable name, `[heap]`, `[stack]`, and `libc`.

4. **Print the page size** using `sysconf(_SC_PAGESIZE)`.

5. **Answer in a comment at the top of the file**: Does the output confirm the address space layout from class (Code at low addresses, then Data, then Heap growing up, then Stack at high addresses growing down)?

### 4.3 Expected Output Format

```
=== Part A: Address Space Layout ===

--- Variable Addresses ---
Code  (main):       0x55a3b2c01189
Data  (global_var): 0x55a3b2c04010
Heap  (heap_ptr):   0x55a3b2c052a0
Stack (local_var):  0x7ffd4a3e1f2c

Observation: Code < Data < Heap < ... < Stack ✓
Page size: 4096 bytes

--- Memory Map (from /proc/self/maps) ---
55a3b2c00000-55a3b2c01000 r--p ... /part_a
55a3b2c01000-55a3b2c02000 r-xp ... /part_a     ← Code (executable)
55a3b2c04000-55a3b2c05000 rw-p ... /part_a     ← Data (read-write)
55a3b2c05000-55a3b2c26000 rw-p ... [heap]      ← Heap
7f8a1c200000-7f8a1c228000 r--p ... libc.so.6   ← Shared library
7ffd4a3c2000-7ffd4a3e3000 rw-p ... [stack]     ← Stack
```

### 4.4 Hints

- Use `%p` to print pointers: `printf("main: %p\n", (void*)main);`
- Open `/proc/self/maps` with `fopen("/proc/self/maps", "r")` and read line by line with `fgets()`
- Use `strstr()` to filter for relevant lines (your executable name, `[heap]`, `[stack]`, `libc`)
- Use `sysconf(_SC_PAGESIZE)` to get the page size
- The exact addresses will differ every run (due to ASLR — Address Space Layout Randomization). That's expected.

---

## 5. Part B: Fork and Address Space Isolation (35 points)

### 5.1 Task

Write a program that demonstrates **process isolation through virtual memory** using `fork()`. Show that parent and child processes have the **same virtual addresses** but **independent copies** of data.

### 5.2 Requirements

Your program must:

1. **Declare a global variable and a heap variable** with initial values.

2. **Fork a child process.**

3. **In the child**: modify both variables to different values, then print:
   - PID
   - The virtual address and value of each variable
   - The relevant lines from the child's `/proc/self/maps` showing `[heap]`

4. **In the parent**: wait for the child to finish, then print the same information. The values should be **unchanged** (proving isolation).

5. **Print an analysis** (in the program output) that explicitly states:
   - Whether the virtual addresses are the same or different between parent and child
   - Whether the values are the same or different
   - What this demonstrates about virtual memory

### 5.3 Expected Output Format

```
=== Part B: Fork and Address Space Isolation ===

Before fork: global_var = 100 @ 0x55d4a1b04010
Before fork: heap_var   = 200 @ 0x55d4a1b052a0

--- Child Process (PID = 12346) ---
After modification:
  global_var = 999 @ 0x55d4a1b04010
  heap_var   = 888 @ 0x55d4a1b052a0
Child [heap]: 55d4a1b05000-55d4a1b26000 rw-p ... [heap]

--- Parent Process (PID = 12345) ---
After child exits:
  global_var = 100 @ 0x55d4a1b04010  ← UNCHANGED!
  heap_var   = 200 @ 0x55d4a1b052a0  ← UNCHANGED!
Parent [heap]: 55d4a1b05000-55d4a1b26000 rw-p ... [heap]

--- Analysis ---
Virtual addresses: SAME (both processes see 0x55d4a1b04010 for global_var)
Values: DIFFERENT (child changed to 999, parent still 100)
Conclusion: fork() creates a new address space. Same virtual addresses
map to DIFFERENT physical frames. Each process has its own private copy.
```

### 5.4 Hints

- Use `fork()`, `wait()`, `getpid()` (from `<unistd.h>` and `<sys/wait.h>`)
- The child should `exit(0)` after printing — don't let it fall through
- The parent should `wait(NULL)` before printing to ensure clean output ordering
- Read `/proc/self/maps` in both parent and child (each sees their **own** maps)

---

## 6. Part C: Manual Address Translation (30 points)

### 6.1 Task

Write a program that takes a virtual address from one of its own variables and **manually performs the address translation steps** you learned in class: split the virtual address into VPN and offset, then (if possible) look up the physical frame number.

### 6.2 Requirements

Your program must:

1. **Declare a variable** (any type) and get its virtual address.

2. **Get the page size** using `sysconf(_SC_PAGESIZE)`.

3. **Compute and print**:
   - The virtual address (in hex)
   - Page size (in bytes)
   - Number of offset bits: `log2(page_size)`
   - The VPN: `virtual_address / page_size`
   - The offset within the page: `virtual_address % page_size`

4. **Attempt to read `/proc/self/pagemap`** to find the physical frame number (PFN):
   - Open `/proc/self/pagemap` in binary mode
   - Seek to position `VPN * 8` (each pagemap entry is 8 bytes)
   - Read 8 bytes (a `uint64_t`)
   - If bit 63 is set (page present): extract PFN from bits 0–54
   - Compute physical address: `PFN * page_size + offset`
   - If pagemap is not accessible (permission denied), print a message explaining why and still show the VPN/offset calculation

5. **Repeat the above for three different variables**: one global, one on the heap, one on the stack. Print the translation for each.

### 6.3 Expected Output Format

```
=== Part C: Manual Address Translation ===
Page size: 4096 bytes (offset bits: 12)

--- Variable: global_var ---
Virtual address:  0x55a3b2c04010
VPN:              0x55a3b2c04 (decimal: 23537089540)
Offset:           0x010 (decimal: 16)
Pagemap:          [Permission denied - requires root/CAP_SYS_ADMIN]
                  On FIU servers, try: sudo ./part_c

--- Variable: heap_var ---
Virtual address:  0x55a3b2c052a0
VPN:              0x55a3b2c05 (decimal: 23537089541)
Offset:           0x2a0 (decimal: 672)
Pagemap:          [Permission denied - requires root/CAP_SYS_ADMIN]

--- Variable: stack_var ---
Virtual address:  0x7ffd4a3e1f2c
VPN:              0x7ffd4a3e1 (decimal: 549739340769)
Offset:           0xf2c (decimal: 3884)
Pagemap:          [Permission denied - requires root/CAP_SYS_ADMIN]

--- Summary ---
All three variables have different VPNs (different pages).
The offset is the position within the 4096-byte page.
VPN + offset fully specifies the location, just like in class:
  VA = VPN × page_size + offset
```

**If pagemap IS accessible** (running with sudo), the output should additionally show:

```
--- Variable: global_var ---
Virtual address:  0x55a3b2c04010
VPN:              0x55a3b2c04
Offset:           0x010
PFN:              0x1a3f7 (from pagemap)
Physical address: 0x1a3f7010
Translation:      VA 0x55a3b2c04010 → PA 0x1a3f7010 ✓
```

### 6.4 Hints

- Use `<stdint.h>` for `uint64_t` and `uintptr_t`
- To compute offset bits: you can use `__builtin_ctz(page_size)` (count trailing zeros) or a simple loop
- Open pagemap with `open("/proc/self/pagemap", O_RDONLY)` — if it fails with `EACCES`, that's expected without root
- The pagemap entry format: bit 63 = present, bits 0–54 = PFN. Extract PFN with: `entry & ((1ULL << 55) - 1)`
- `lseek(fd, vpn * sizeof(uint64_t), SEEK_SET)` to seek to the right entry

### 6.5 Grading Note for Part C

- **Full credit (30 pts)** if VPN/offset calculation is correct AND pagemap code is correctly implemented (even if pagemap returns permission denied at runtime)
- You do NOT need to run as root to get full credit — the pagemap access attempt + error handling is sufficient
- If you manage to run with sudo and show PFN/PA, that's great but not required

---

## 7. Submission Requirements

### 7.1 What to Submit

Submit a **ZIP file** to Canvas containing:

```
hw4_memory/
├── part_a.c
├── part_b.c
├── part_c.c
└── README.md
```

Do **not** include the Makefile, sample outputs, or compiled binaries.

### 7.2 Compilation Requirement

Your code must compile without errors using the provided Makefile on a Linux system. Warnings are acceptable but should be minimized.

### 7.3 README.md Requirements

Complete the provided README template with:

- Names and Panther IDs of all group members
- Which parts you implemented
- A brief description (2-3 sentences per part) of what you learned from the output
- Any known issues or limitations

---

## 8. Grading Rubric (Tentative)

| Component | Points |
|-----------|--------|
| **Part A: Address Space Exploration** | **35** |
| Correct variable declarations in all 4 regions | 5 |
| Correctly prints addresses of all variables | 10 |
| Correctly reads and filters /proc/self/maps | 10 |
| Prints page size | 5 |
| Comment answering whether layout matches class | 5 |
| **Part B: Fork and Isolation** | **35** |
| Correct fork/wait structure | 5 |
| Child modifies variables and prints addresses + values | 10 |
| Parent prints unchanged values at same addresses | 10 |
| Analysis section correctly explains isolation | 10 |
| **Part C: Manual Address Translation** | **30** |
| Correctly computes VPN and offset from virtual address | 15 |
| Attempts pagemap read with proper error handling | 10 |
| Translates for 3 different variables (global, heap, stack) | 5 |
| **Total** | **100** |

---

## 9. Tips

1. **Start with Part A** — it's the simplest and helps you understand `/proc/self/maps`.
2. **Test on Linux** — `/proc` does not exist on macOS. Use FIU servers or a Linux VM.
3. **ASLR** means your addresses will be different each run. That's normal and expected. The relative ordering (Code < Data < Heap < ... < Stack) should be consistent.
4. **For Part B**, make sure the parent calls `wait()` before printing — otherwise the outputs will interleave.
5. **For Part C**, don't worry if pagemap is inaccessible. The VPN/offset calculation is the core exercise; pagemap is a bonus experience.
6. **Read the sample outputs** in `sample_output/` to understand the expected format.

---

## 10. Connecting to Class Content

| Assignment Part | Lecture Slide Reference |
|----------------|----------------------|
| Part A: Address layout | Part 1, Slides 3, 8 (address space, Code/Data/Heap/Stack) |
| Part A: /proc/self/maps | Part 1, Slide 8 (virtual vs. physical addresses) |
| Part A: Page size | Part 2, Slides 51–55 (page size, offset bits) |
| Part B: Same VA, different values | Part 1, Slide 8 (each process starts from address 0) |
| Part B: fork isolation | Part 1, Slide 9 (protection/isolation goal) |
| Part C: VPN and offset | Part 2, Slides 49–59 (VA = VPN + offset, address translation) |
| Part C: PFN and physical address | Part 2, Slides 49–50 (PA = PFN × page_size + offset) |

---

## 11. Academic Integrity

You may discuss concepts with classmates, but the code you submit must be your own (or your group's) work. Do not copy code from other students or online sources. Submissions may be checked for similarity.
