/**
 * part_c.c - Part C: Manual Address Translation
 *
 * COP 5614 - Operating Systems, Spring 2026
 * Homework 4: Exploring Memory in a Real Operating System
 *
 * Author(s): [Your Name(s)]
 * Panther ID(s): [Your Panther ID(s)]
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>

/* TODO: Declare a global variable */


/**
 * translate - Perform address translation for a given virtual address.
 * @name:  Human-readable label for the variable (e.g., "global_var")
 * @vaddr: The virtual address to translate
 *
 * This function should:
 *   1. Get the page size from sysconf(_SC_PAGESIZE)
 *   2. Compute: offset_bits = log2(page_size)
 *   3. Compute: VPN = vaddr / page_size
 *   4. Compute: offset = vaddr % page_size
 *   5. Print VPN and offset in both hex and decimal
 *   6. Attempt to read /proc/self/pagemap:
 *      - Open the file with open("/proc/self/pagemap", O_RDONLY)
 *      - If open fails: print a message and return (this is OK!)
 *      - Seek to position: VPN * sizeof(uint64_t)
 *      - Read 8 bytes into a uint64_t
 *      - If bit 63 is set (page present):
 *          PFN = entry & ((1ULL << 55) - 1)
 *          PA = PFN * page_size + offset
 *          Print PFN and PA
 *      - If bit 63 is not set: print "page not present"
 *      - Close the file
 */
static void translate(const char *name, uintptr_t vaddr)
{
    printf("--- Variable: %s ---\n", name);
    printf("Virtual address:  0x%lx\n", (unsigned long)vaddr);

    /* TODO: Get page size */

    /* TODO: Compute offset_bits, VPN, offset */

    /* TODO: Print VPN and offset (hex + decimal) */

    /*
     * TODO: Attempt pagemap lookup
     *   int fd = open("/proc/self/pagemap", O_RDONLY);
     *   if (fd < 0) {
     *       printf("Pagemap: [Permission denied - requires root]\n");
     *       // This is expected! Print a note and continue.
     *   } else {
     *       // seek, read, extract PFN, compute PA
     *       // close(fd);
     *   }
     */

    printf("\n");
}

int main(void)
{
    printf("=== Part C: Manual Address Translation ===\n");

    /* TODO: Get and print the page size and offset bits */

    /* TODO: Declare a heap variable and a stack variable */

    /*
     * TODO: Call translate() for three variables:
     *   translate("global_var", (uintptr_t)&global_var);
     *   translate("heap_var",   (uintptr_t)heap_ptr);
     *   translate("stack_var",  (uintptr_t)&stack_var);
     */


    /*
     * TODO: Print a summary section:
     *   - Note that all three have different VPNs
     *   - Restate the formula: VA = VPN × page_size + offset
     *   - Explain: this is exactly what the MMU does in hardware
     */
    printf("--- Summary ---\n");


    /* TODO: Free heap memory */

    return 0;
}
