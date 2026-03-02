/*
Name: Chetan Kittur
Student ID: 25021_081
Project Title: Inverted Search - File Indexing & Search Tool
Description:
            This project implements an Inverted Search Engine that indexes multiple text files to enable fast and efficient
             word-based searching. The program scans a set of input .txt files, extracts words, and stores them in a hash-based
              database where each word is linked to the files in which it appears along with its frequency. The database is 
              organized using a hash table with linked lists to handle collisions, ensuring optimized lookup time. Users can
               create the database, search for words to identify their occurrence across files, and display the indexed data 
               in a structured box format for better readability. The project also supports saving the database into a single 
               backup file and reloading it later to avoid reprocessing files. During updates, the program intelligently merges 
               new files while preventing duplicate indexing of previously processed files. This design improves performance, 
               reduces redundancy, and maintains data consistency. The project demonstrates efficient use of data structures 
               such as hash tables, linked lists, and file handling techniques. Overall, the inverted search system provides 
               a scalable and reliable solution for text file indexing and retrieval.
*/
#include "insearch.h"

int main(int argc, char *argv[]) {
     
    int option; // menu option
    
    f_list *head = NULL; // Head of the input file list
    
    db_state state = DB_EMPTY; // Current database state
    
    c_db hash_table[28]; // Hash table used for the database

    // Initialize hash table entries
    for (int i = 0; i < 28; i++) {
        hash_table[i].key = i;    // store bucket key/index
        hash_table[i].m_link = NULL; // no entries yet
    }

    // Require at least one input file argument
    if (argc < 2) {
        printf("Usage: ./invsearch <file1.txt> <file2.txt> <...>\n");
        return FAILURE;
    }

    // Read and validate input files into `head`
    if (read_and_validate(argc, argv, &head) != SUCCESS) {
        return FAILURE;
    }

    // Main interactive loop
    while(1) {
        // Display menu options
        printf("\n1. Create Database\n"
                 "2. Display Database\n"
                 "3. Search Database\n"
                 "4. Update Database\n"
                 "5. Save Database\n"
                 "6. Exit\n"
                 "Enter your Choice: ");

        // Read the user's menu choice (default to 0 on failure)
        if (scanf("%d", &option) != 1) option = 0;

        switch (option) {

            case 1:
                // Create the database from the input list if not already created
                if (state == DB_EMPTY) {
                    if (create_database(head, hash_table) == SUCCESS) {
                        state = DB_CREATED;
                        printf("SUCCESS: Full database creation from file list complete.\n");
                    }
                }
                else if (state == DB_UPDATED) {
                    if (create_database(head, hash_table) == SUCCESS) {
                        state = DB_CREATED;
                        printf("SUCCESS: Full database creation from file list complete.\n");
                    }
                }
                else {
                    printf("WARNING: Database already exists. Operation cancelled.\n");
                }
                break;
            case 2:
                // Display current database contents
                display_database(hash_table);
                break;
            case 3:
                // Search the database for a given word
                if (state != DB_EMPTY) {
                    char word[30];
                    printf("Enter the word to search: ");
                    scanf("%s", word);
                    search_database(hash_table, word);
                } else {
                    // Prompt to create DB first
                    printf("Error: Database is empty. Create it first.\n");
                }
                break;
            case 4:
                if (state == DB_EMPTY) {
                    // 1. Load backup and 2. Remove duplicates from 'head'
                    if (update_database(hash_table, &head) == SUCCESS) {
                        state = DB_UPDATED;
                    }
                }
                else {
                    printf("ERROR: Update is only allowed on an empty database (before creation).\n");
                }
                break;
            case 5:
                // Save database functionality placeholder
                if(save_database(hash_table) == FAILURE){
                    printf("Error: Database not saved.\n");
                } else {
                    printf("Database Saved\n");
                }
                break;
            case 6:
                // Exit the program successfully
                printf("Exiting program!\n");
                return SUCCESS;
            default:
            printf("Please select valid choice!\n");
        }
        // Consume leftover newline or input characters
        getchar(); // clear buffer
    }

    return SUCCESS;
}