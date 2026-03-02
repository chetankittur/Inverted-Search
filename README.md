# Inverted-Search
C-based Inverted Search Engine that indexes multiple text files using a hash table and linked lists. Maps words to files with frequency tracking for fast lookup. Supports create, search, display, save, and update operations with duplicate prevention and efficient data retrieval.
This project implements a command-line Inverted Search Engine in C that indexes multiple text files for efficient word-based searching. It builds a hash-based database where each word is mapped to the files in which it appears along with its frequency. By creating an indexed structure instead of scanning files repeatedly, the system significantly improves search efficiency and demonstrates practical use of data structures and file handling.

# Key Points
* Indexes multiple `.txt` files using command-line arguments
* Uses a hash table (28 buckets) for optimized word lookup
* Handles collisions using linked list chaining
* Stores word, file count, and frequency per file
* Supports create, search, display, update, and save operations
* Prevents duplicate file indexing during updates
* Implements dynamic memory allocation
* Demonstrates strong understanding of hashing and data structures
* Reduces search time by avoiding repeated file scanning

