# CIS3110 A2 Freelist and Bump Memory Management
### Full Name: Matthew Allen
### Student id: 1313528


## Description

This program implements a dynamic memory allocator using freelist and bump data structures.
A simulated memory space is managed using block headers that track allocation status, size and allow blocks to be split and merged. The allocator supports 3 allocation strategies:

+ First-Fit
+ Best-Fit
+ Worst-Fit

Memory instructions incliding allocations and deallocations are read from an input file and executed sequentially.

## Memory Map

The simulated memory is a byte array which contains headers and memory space. Each header holds the preveous block, next block, block size and if the block is used or free. 

'''
+------------------+
| prev pointer     |
| next pointer     |
| block size       |
| used             |
+------------------+
| data             |
+------------------+
'''

## Input File Commands

Within the input files, alloc, dealloc and mmap actions are called. Alloc allocates memory with the defined size through the defined strategy. Dealloc deallocates the specified block freeing the memory block and merging it with adjacent free blocks to be reused. Mmap prints the current memory map. First fit allocation allocates memory to the first available block that is large enough to store it. Best fit allocation allocates the memory to the block that will have the least unused remaining space. Worst fit allocation allocates the memory to the block that will have the most unused remaining space. 

Examples:

+ Input: alloc <100>  |  Output: alloc 100: OK id=0 data_ptr=8
+ Input: dealloc <1>  |  Output: dealloc 1: OK

## Usage

Linux SOCS server

Compilation: make all

Run Code: ./freelist <input.txt> [strategyFlag]

Optional Flags: 
+ -f flag for first fit (default)
+ -b flag for best fit
+ -w flag for worst fit
+ -h flag for help

Examples:

+ ./freelist input.txt
+ ./freelist -b input.txt
+ ./freelist input.txt -h

## Example Input/Output

input.txt

'''
alloc 100
alloc 200
dealloc 0
mmap
'''

./freelist input.txt

'''
Strategy: first-fit
alloc 100: OK id=0 data_ptr=8
alloc 200: OK id=1 data_ptr=120
dealloc 0: OK
'''