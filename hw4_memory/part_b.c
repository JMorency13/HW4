/**
 * part_b.c - Part B: Fork and Address Space Isolation
 *
 * COP 5614 - Operating Systems, Spring 2026
 * Homework 4: Exploring Memory in a Real Operating System
 *
 * Author(s): [Your Name(s)]
 * Panther ID(s): [Your Panther ID(s)]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

/* TODO: Declare a global variable with an initial value (e.g., 100) */


/**
 * print_heap_line - Read /proc/self/maps and print the [heap] line.
 * @label: A string label to prefix the output (e.g., "Parent" or "Child")
 *
 * This helper is provided for you. Use it in both parent and child.
 */
static void print_heap_line(const char *label)
{
    FILE *f = fopen("/proc/self/maps", "r");
    if (!f) {
        perror("fopen /proc/self/maps");
        return;
    }
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "[heap]")) {
            printf("%s [heap]: %s", label, line);
            break;
        }
    }
    fclose(f);
}

int main(void)
{
    printf("=== Part B: Fork and Address Space Isolation ===\n\n");

    /* TODO: Allocate a heap variable with malloc, set an initial value */


    /* TODO: Print the initial values and addresses of both variables */
    printf("Before fork:\n");


    /*
     * TODO: Call fork()
     *
     * In the CHILD process:
     *   1. Modify both variables to new values (e.g., 999 and 888)
     *   2. Print PID, addresses, and new values
     *   3. Call print_heap_line("Child")
     *   4. Free heap memory
     *   5. Call exit(0)
     *
     * In the PARENT process:
     *   1. Call wait(NULL) to wait for child to finish
     *   2. Print PID, addresses, and values (should be UNCHANGED)
     *   3. Call print_heap_line("Parent")
     */


    /*
     * TODO: Print the analysis section:
     *   - Are the virtual addresses the same between parent and child?
     *   - Are the values the same or different?
     *   - What does this demonstrate about virtual memory?
     *
     * Example:
     * printf("\n--- Analysis ---\n");
     * printf("Virtual addresses: SAME (...)\n");
     * printf("Values: DIFFERENT (...)\n");
     * printf("Conclusion: fork() creates a new address space. ...\n");
     */


    /* TODO: Free heap memory in the parent */

    return 0;
}
