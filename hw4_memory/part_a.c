/**
 * part_a.c - Part A: Exploring Your Address Space
 *
 * COP 5614 - Operating Systems, Spring 2026
 * Homework 4: Exploring Memory in a Real Operating System
 *
 * Author(s): [Your Name(s)]
 * Panther ID(s): [Your Panther ID(s)]
 *
 * TODO (Answer in this comment):
 * Does your output confirm the address space layout from class?
 * (Code at low addresses, Data above Code, Heap growing up,
 *  Stack at high addresses growing down?)
 *
 * Your answer: [WRITE YOUR ANSWER HERE]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* TODO: Declare a global variable (this will be in the Data segment) */


int main(void)
{
    printf("=== Part A: Address Space Layout ===\n\n");

    /* TODO: Declare a local variable (this will be on the Stack) */

    /* TODO: Allocate memory with malloc (this will be on the Heap) */

    /*
     * TODO: Print the addresses of:
     *   1. main        (Code segment)  — use (void*)main
     *   2. global_var  (Data segment)  — use (void*)&global_var
     *   3. heap_ptr    (Heap)          — use (void*)heap_ptr
     *   4. local_var   (Stack)         — use (void*)&local_var
     *
     * Format: printf("Code  (main):       %p\n", (void*)main);
     */
    printf("--- Variable Addresses ---\n");


    /* TODO: Print which address is smallest and which is largest.
     *       Does Code < Data < Heap < ... < Stack hold? */


    /* TODO: Print the page size using sysconf(_SC_PAGESIZE) */


    /*
     * TODO: Open and read /proc/self/maps
     *   - Use fopen("/proc/self/maps", "r")
     *   - Read each line with fgets()
     *   - Print only lines that contain:
     *       your program name ("part_a"), "[heap]", "[stack]", or "libc"
     *   - Use strstr() to check if a line contains a keyword
     *   - Close the file when done
     */
    printf("\n--- Memory Map (from /proc/self/maps) ---\n");


    /* TODO: Free any malloc'd memory */

    return 0;
}
