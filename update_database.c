// Project headers
#include "insearch.h"

// Update the in-memory database from a backup file
// hash_t: hash table array for main-word nodes
// head: pointer to head of file-list linked list
int update_database(c_db *hash_t, f_list **head) 
{
    // Buffers for reading tokens and file names
    char newfile[100];
    char backup_word_file[30];
    int index;
    
    // Ask user for the backup filename to load
    printf("Enter the file name to update (backup file): ");
    scanf("%s", newfile); 
    
    // Open the backup file for reading
    FILE *fptr = fopen(newfile, "r");
    if (fptr == NULL) {
        // File not found, signal failure
        printf("ERROR: File '%s' not found.\n", newfile);
        return FAILURE;
    }

    // Read each record token-by-token from the file
    // Each line is expected to start with '#' followed by index and semicolon-separated fields
    while (fscanf(fptr, "%s", newfile) != EOF) {
        // Validate record marker
        if (newfile[0] != '#') {
            // Unexpected format, abort and clean up
            printf("ERROR: Invalid file format detected.\n");
            fclose(fptr);
            return FAILURE;
        }
        
        // Parse index from token after '#'
        index = atoi(strtok(&newfile[1], ";"));    

        // Allocate a new main-node for this word
        m_node *m_new = malloc(sizeof(m_node));    
        if (m_new == NULL) return FAILURE; // allocation failure

        m_new->main_link = NULL; // initialize link

        // Parse the main word and the number of files it appears in
        strcpy(m_new->word, strtok(NULL, ";"));
        m_new->file_count = atoi(strtok(NULL, ";"));

        s_node *stemp = NULL; // tail pointer for sub-list

        // For each file containing the word, create a sub-node
        for (int i = 0; i < m_new->file_count; i++) {
            s_node *s_inner = malloc(sizeof(s_node));
            if (s_inner == NULL) return FAILURE; // allocation failure

            // Read file name and count from tokens
            strcpy(backup_word_file, strtok(NULL, ";"));
            strcpy(s_inner->file_name, backup_word_file);
            s_inner->word_count = atoi(strtok(NULL, ";"));
            s_inner->s_sub_link = NULL; // initialize sub-link

            // Remove duplicate file entries from the global f_list if present
            f_list *curr = *head, *prev = NULL;
            while (curr != NULL) {
                if (strcmp(curr->f_name, backup_word_file) == 0) {
                    // Found duplicate: unlink and free the node
                    if (prev == NULL) 
                        *head = curr->link; // duplicate was at head
                    else 
                        prev->link = curr->link; // bypass current
                    
                    f_list *to_free = curr;
                    curr = curr->link; // advance before freeing
                    free(to_free);
                } 
                else {
                    // Advance pointers when no deletion
                    prev = curr;
                    curr = curr->link;
                }
            }

            // Attach the sub-node to the main-node's sub-list
            if (m_new->sub_link == NULL) m_new->sub_link = s_inner;
            else stemp->s_sub_link = s_inner;
            stemp = s_inner; // move tail pointer
        }

        // Insert the main-node into the hash table at computed index
        if (hash_t[index].m_link == NULL) {
            // Bucket empty: directly assign
            hash_t[index].m_link = m_new;
        } 
        else {
            // Append to the end of the main-node chain
            m_node *temp = hash_t[index].m_link;
            while (temp->main_link) temp = temp->main_link;
            temp->main_link = m_new;
        }
    }

    // Close file and return success
    fclose(fptr);
    printf("SUCCESS: Database Updated\n");
    return SUCCESS;
}