#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include "freelist.h"

#define MEMORY_SIZE  65535

// DO NOT REMOVE OR MODIFY THIS FUNCTION
// memory points to the beginning of the memory array
void freelist_mmap(uint8_t *memory) {
    printf("\n");
    
    
    uint16_t cur = 0;
    uint16_t block_num = 0;
    uint16_t total_used = 0;
    uint16_t total_free = 0;
    
    // header has 4 short ints
    const uint16_t header_size = 4 * sizeof(uint16_t);
    
    uint16_t MEM_MAX = UINT16_MAX;

    while (cur != MEM_MAX) {
        // header contains these values 
        // in this order
        uint16_t *header = (uint16_t *)(memory + cur);
        uint16_t prev = header[0];
        uint16_t next = header[1];
        uint16_t size = header[2];
        uint16_t used = header[3];
        
        if (used) {
            total_used += size;
        } else {
            total_free += size;
        }
        
        printf("%5u +--------------------+\n", cur);
        printf("      | Block %-3d %-8s |\n", block_num, used ? "[USED]" : "[FREE]");
        printf("      | header:  %-10u |\n", header_size);
        printf("      | data:  %-10u |\n", size - header_size);
        
        if (prev == MEM_MAX) {
            printf("      | prev:  NULL        |\n");
        } else {
            printf("      | prev:  %-10u |\n", prev);
        }
        
        if (next == MEM_MAX) {
            printf("      | next:  NULL        |\n");
        } else {
            printf("      | next:  %-10u |\n", next);
        }

        if (next == MEM_MAX) {
            break;
        }
        
        cur = next;
        block_num++;
    }
    
    printf("%5u +--------------------+\n", MEMORY_SIZE);
    printf("\n");
    printf("Summary: %d blocks, %u used, %u free\n", block_num + 1, total_used, total_free);
    printf("\n");
}


//DO NOT REMOVE OR MODIFY THIS FUNCTION
void usage() {
    printf("Usage: freelist [options] <input.txt>\n");
    printf("\n");
    printf("Options:\n");
    printf("  -f     first-fit allocation strategy (default)\n");
    printf("  -b     best-fit allocation strategy\n");
    printf("  -w     worst-fit allocation strategy\n");
    printf("  -h     Show this help\n");
    printf("\n");
    printf("Commands in input file:\n");
    printf("  alloc <size>       allocate block of given size\n");
    printf("  dealloc <id>          free block by allocation id\n");
    printf("  mmap               show memory map\n");
}

int main(int argc, char *argv[]){
    int strategy = 1;
    const char *fName = NULL;

    //Check correct command line argument for no flag
    if (argc == 2){
        if (strcmp(argv[1], "-h") == 0){
            usage();
            return 0;
        }
        //Set filename
        fName = argv[1];
    } 
    //Check with strategy flag
    else if (argc == 3){
        //Check if first argument is the flag
        if (argv[1][0] == '-'){
            //Set flag
            if (strcmp(argv[1], "-f") == 0){
                strategy = 1;
            }
            else if (strcmp(argv[1], "-b") == 0){
                strategy = 2;
            } 
            else if (strcmp(argv[1], "-w") == 0){
                strategy = 3;
            }
            else if (strcmp(argv[1], "-h") == 0){ 
                usage();
                return 0;
            }
            else{ 
                usage();
                return 1;
            }
            fName = argv[2];
        }
        //Check if flag is second arguement
        else if (argv[2][0] == '-'){
            //Set flags
            if (strcmp(argv[2], "-f") == 0){
                strategy = 1;
            }
            else if (strcmp(argv[2], "-b") == 0){
                strategy = 2;
            }
            else if (strcmp(argv[2], "-w") == 0){
                strategy = 3;
            }
            else if (strcmp(argv[2], "-h") == 0){ 
                usage();
                return 0;
            }
            else{ 
                usage();
                return 1;
            }
            fName = argv[1];
        }
        else{
            usage();
            return 1;
        }
    }
    else{
        usage();
        return 1;
    }

    //Print strategy
    if (strategy == 1){
        printf("Strategy: first-fit\n");
    }
    else if (strategy == 2){
        printf("Strategy: best-fit\n");
    }
    else{
        printf("Strategy: worst-fit\n");
    }


    //Open file
    FILE *fp = fopen(fName, "r");
    if (!fp){
        perror("fopen");
        return 1;
    }

    //Create array to hold headers
    static uint8_t memory[MEMORY_SIZE];

    //Initialize 1 block
    uint16_t *h0 = (uint16_t *)memory;
    //prev
    h0[0] = UINT16_MAX;
    //next
    h0[1] = UINT16_MAX;
    //size
    h0[2] = MEMORY_SIZE;   
    //used
    h0[3] = 0;

    //Create variables to store the allocated addresses to store ids
    size_t max = 50;
    uint16_t *alloc_addr = malloc(max * sizeof(uint16_t));

    //Return if memory fail
    if (!alloc_addr){
        fclose(fp);
        return 1;
    }

    //Create counter to count allocations made
    size_t alloc_count = 0;

    //Create variable to hold best waste remainder
    uint16_t best_waste = 0;

    //Read each line
    char line[100];
    while (fgets(line, sizeof(line), fp)){
        //Create variable to hold the action called and the number
        char action[20] = {0};
        unsigned int n = 0;

        //Store the action and number and store amount of vals stored
        int vals = sscanf(line, "%s %u", action, &n);

        //Check all lines that werent empty
        if (vals >= 1){
            //Check if alloc action
            if (strcmp(action, "alloc") == 0){
                //Align the data and store amount of space needed plus header space
                uint16_t data_aligned = n;

                //Check if not aligned
                if (data_aligned % 8 != 0){
                    //Align it
                    data_aligned += 8 - (data_aligned % 8);
                }

                //Check if 0 memory is allocated
                if (data_aligned == 0){
                    data_aligned = 8;   
                } 

                //Set the final amount of space to the aligned data plus header
                uint16_t final = data_aligned + (4 * sizeof(uint16_t));

                //Create variables to store current and chosen addresses
                uint16_t cur = 0;
                uint16_t chosen = UINT16_MAX;

                //Set found to not found
                uint16_t found = 0;

                //Check for best fit
                if (strategy == 2){
                    //Start with biggest possible waste
                    best_waste = UINT16_MAX;
                } 
                //Check for worst case
                else if (strategy == 3){
                    //Start with smallest possible waste
                    best_waste = 0;
                }

                //Loop through all blocks
                while (cur != UINT16_MAX){
                    //Store all vals from the header array
                    uint16_t *h = (uint16_t *)(memory + cur);
                    uint16_t next = h[1];
                    uint16_t size = h[2];
                    uint16_t used = h[3];

                    //Check if current block is not used and big enough
                    if (!used && size >= final){
                        //First fit algorithm
                        if (strategy == 1){
                            //Select first current and break
                            chosen = cur;
                            break;
                        }

                        //Calcuate waste remainder
                        uint16_t waste = (uint16_t)(size - final);

                        //Best fit algorithm
                        if (strategy == 2){
                            //Check if blocks remainder is less and update
                            if (!found || waste < best_waste){
                                best_waste = waste;
                                chosen = cur;
                                found = 1;
                            }
                        }
                        //Worst fit algorithm
                        else{
                            //Check if blocks remainder is greater and update
                            if (!found || waste > best_waste){
                                best_waste = waste;
                                chosen = cur;
                                found = 1;
                            }
                        }
                    }

                    //Increment to next
                    cur = next;
                }

                //Check if end reached and memory couldnt fit anywhere
                if (chosen == UINT16_MAX){
                    //Print and move to next line
                    printf("alloc %u: FAILED\n", n);
                    continue;
                }

                //Set vals to the headers where chosen
                uint16_t *h = (uint16_t *)(memory + chosen);
                uint16_t prev = h[0];
                uint16_t next = h[1];
                uint16_t size = h[2];

                //Claculate how much left is remaining in the block
                uint16_t remain = size - final;

                //Check if remainder is big enough to need to split
                if (remain >= (4 * sizeof(uint16_t)) + 8){
                    //Set new address after the final to store start of new block
                    uint16_t new_addr = chosen + final;

                    //Set size and update used
                    h[1] = new_addr;
                    h[2] = final;
                    h[3] = 1;

                    //Create header for new block
                    uint16_t *new_h = (uint16_t *)(memory + new_addr);
                    new_h[0] = chosen;
                    new_h[1] = next;
                    new_h[2] = remain;
                    new_h[3] = 0;

                    //Check if next space exists
                    if (next != UINT16_MAX){
                        //Update prev
                        uint16_t *next_h = (uint16_t *)(memory + next);
                        next_h[0] = new_addr;
                    }
                } 
                else{
                    //No split keep entire block
                    h[3] = 1;
                }

                //Check if allocations hit max
                if (alloc_count == max){
                    //Double max
                    max *= 2;

                    //Reallocate the memory
                    uint16_t *new = realloc(alloc_addr, max * sizeof(uint16_t));

                    //Return if memory allocation fail
                    if (!new){
                        free(alloc_addr);
                        fclose(fp);
                        return 1;
                    }

                    //Set array the new bigger array
                    alloc_addr = new;
                }

                //Set the current index to the chosen block address
                alloc_addr[alloc_count] = chosen;

                //Print for each allocation
                printf("alloc %u: OK id=%zu data_ptr=%u\n", n, alloc_count, (unsigned)(chosen + (4 * sizeof(uint16_t))));

                //Increment count
                alloc_count++;
            }
            //Check if dealloc is called
            else if (strcmp(action, "dealloc") == 0){
                //Store id that wil be deallocated
                size_t id = (size_t)n;

                //Check for freed or invalid id
                if (id >= alloc_count || alloc_addr[id] == UINT16_MAX){
                    //Print and skip action
                    printf("dealloc %u: FAILED\n", n);
                    continue;
                }

                //Get the header using address at id
                uint16_t addr = alloc_addr[id];
                alloc_addr[id] = UINT16_MAX;
                uint16_t *h = (uint16_t *)(memory + addr);

                //Update to be free
                h[3] = 0;

                //Store address of next block
                uint16_t next = h[1];

                //Check if next block is within bounds
                if (next != UINT16_MAX){

                    //Set new to next location
                    uint16_t *new_h = (uint16_t *)(memory + next);
                    //Check if next is free
                    if (new_h[3] == 0){
                        //Merge into bigger block by combining size and setting next
                        h[2] = (uint16_t)(h[2] + new_h[2]);
                        h[1] = new_h[1];

                        //Update prev address
                        if (new_h[1] != UINT16_MAX){
                            uint16_t *next_n = (uint16_t *)(memory + new_h[1]);
                            next_n[0] = addr;
                        }
                    }
                }

                //Merge with prev if prev was free
                uint16_t prev = h[0];

                //Check if prev is in bounds
                if (prev != UINT16_MAX){

                    //Set new to next location
                    uint16_t *prev_h = (uint16_t *)(memory + prev);

                    //Check if next is free
                    if (prev_h[3] == 0){
                        //Merge prev to make bigger block
                        prev_h[2] = (uint16_t)(prev_h[2] + h[2]);
                        prev_h[1] = h[1];

                        //Update prev address for next block
                        if (h[1] != UINT16_MAX) {
                            uint16_t *next_h = (uint16_t *)(memory + h[1]);
                            next_h[0] = prev;
                        }
                    }
                }

                printf("dealloc %u: OK\n", n);
            }
            //Check if mmap
            else if (strcmp(action, "mmap") == 0){
                freelist_mmap(memory);
            }
        }
    }

    //Close and free memory
    fclose(fp);
    free(alloc_addr);
    return 0;
}