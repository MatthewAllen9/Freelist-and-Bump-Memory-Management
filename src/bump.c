#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "bump.h"

#define MEMORY_SIZE 4096


// do not remove or modify this function
// cur - pointer to the next available free blockf
// size - size of the memory array 
void mmap(size_t cur, size_t size) {
    size_t free_space = size - cur;

    printf("\n");

    if (cur > 0) {
        printf("%5d +---------------+\n", 0);
        printf("       | USED          |\n");
        printf("       | %-10zu B |\n", cur);
    }

    if (free_space > 0) {
        printf("%5zu +---------------+ <-- cur\n", cur);
        printf("       | FREE          |\n");
        printf("       | %-10zu B |\n", free_space);
    }

    printf("%5zu +---------------+\n", size);

    printf("\n");
    printf("Summary: %zu used, %zu free\n", cur, free_space);
    printf("\n");
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input.txt>\n", argv[0]);
        return 1;
    }

    //Open file
    FILE *fp = fopen(argv[1], "r");
    if (!fp){
        perror("fopen");
        return 1;
    }

    //Create variable to hold current location and each line
    size_t cur = 0;
    char line[100];

    //Read each line from input
    while (fgets(line, sizeof(line), fp)){
        //Create variable to hold the action called and the number
        char action[20] = {0};
        unsigned int n = 0;

        //Store the action and number and store amount of vals stored
        int vals = sscanf(line, "%s %u", action, &n);
        //Check all lines that werent empty
        if (vals >= 1){
            //Check if allocate
            if (strcmp(action, "alloc") == 0){
                //Check if space for allocation
                if (cur + (size_t)n <= MEMORY_SIZE){
                    //Increment and print
                    cur += (size_t)n;
                    printf("alloc %u: OK ptr=%zu\n", n, cur);
                } 
                else{
                    //Print fail
                    printf("alloc %u: FAILED ptr=%zu\n", n, cur);
                }
            } 
            //Check for deaoolcate
            else if (strcmp(action, "dealloc") == 0){
                //Reset to 0 and print
                cur = 0;
                printf("dealloc: OK\n");
            } 
            //Check for mmap
            else if (strcmp(action, "mmap") == 0){
                //Call mmap
                mmap(cur, MEMORY_SIZE);
            }
        }
    }

    fclose(fp);

    return 0;
}