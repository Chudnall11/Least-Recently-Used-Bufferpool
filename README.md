# Least Recently Used Buffer Pool Project

This project was created for my data structures course to demonstrate how a Least Recently Used (LRU) buffer pool works in C++.

The program reads blocks of data from a file and manages them using an LRU replacement strategy. As different blocks are accessed, the buffer pool updates the order from most recently used to least recently used.

## Features

* LRU buffer pool implementation
* File block caching
* Least recently used replacement logic
* Dynamic memory allocation
* File input and block reading
* Buffer block ordering display

## Files Included

* `main.cpp` – Main testing program
* `LRUBufferPool.h` – LRU buffer pool implementation
* `BufferBlock.h` – Buffer block implementation
* `BufferPoolADT.h` – Buffer pool abstract data type
* `BufferBlockADT.h` – Buffer block abstract data type
* `constants.h` – Shared constants and helper functions
* `mydatafile.txt` – Data file used for block testing

## Technologies Used

* C++
* Visual Studio
* File I/O
* Lists and unordered maps
* Dynamic memory
* Object-oriented programming

## Example Output

The program demonstrates:

* loading blocks into memory
* updating LRU order
* replacing older blocks when the pool becomes full
* reading data from buffered file blocks

## What I Learned

This project helped me better understand how caching and buffer pools work. I also practiced working with file input, dynamic memory, linked data structures, and least recently used replacement logic in C++.

## Notes

Some starter/template files and testing structures were provided as part of the course assignment.

## Program Output

![Program Output](output-ss/LRU-output.png)
