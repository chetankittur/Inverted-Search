#include "insearch.h"

int create_database(f_list *head, c_db *arr)
{
    f_list *temp = head;
    char word[30];

    while (temp != NULL)
    {
        FILE *fptr = fopen(temp->f_name, "r");
        if (fptr == NULL)
        {
            printf("ERROR: Could not open %s for database creation.\n", temp->f_name);
            return FAILURE;
        }

        printf("INFO: Processing file: %s...\n", temp->f_name);

        // Read each word from the current file and insert/update the hash table
        while (fscanf(fptr, "%s", word) != EOF)
        {
            int key = get_hash_index(word[0]);

            // If no main node exists at this index, create the first main node and its sub-node
            if (arr[key].m_link == NULL)
            {
                m_node *m_new = malloc(sizeof(m_node));
                s_node *s_new = malloc(sizeof(s_node));

                if (!m_new || !s_new) return FAILURE;

                m_new->file_count = 1;
                strcpy(m_new->word, word);
                m_new->main_link = NULL;
                m_new->sub_link = s_new;

                s_new->word_count = 1;
                strcpy(s_new->file_name, temp->f_name);
                s_new->s_sub_link = NULL;

                arr[key].m_link = m_new;
            }
            else
            {
                // Search for the word in the existing main nodes
                m_node *mtemp = arr[key].m_link;
                m_node *mprev = NULL;
                int word_found = 0;

                while (mtemp != NULL)
                {
                    if (strcmp(mtemp->word, word) == 0)
                    {
                        // Word exists: search sub-nodes for current file
                        word_found = 1;
                        s_node *stemp = mtemp->sub_link;
                        s_node *sprev = NULL;
                        int file_found = 0;

                        while (stemp != NULL)
                        {
                            if (strcmp(stemp->file_name, temp->f_name) == 0)
                            {
                                // File already listed for this word: increment count
                                stemp->word_count++;
                                file_found = 1;
                                break;
                            }
                            sprev = stemp;
                            stemp = stemp->s_sub_link;
                        }

                        // If file not found for this word, append a new sub-node
                        if (!file_found)
                        {
                            s_node *s_new = malloc(sizeof(s_node));
                            if (!s_new) return FAILURE;

                            s_new->word_count = 1;
                            strcpy(s_new->file_name, temp->f_name);
                            s_new->s_sub_link = NULL;
                            sprev->s_sub_link = s_new;
                            mtemp->file_count++;
                        }
                        break;
                    }
                    mprev = mtemp;
                    mtemp = mtemp->main_link;
                }

                // If the word was not found in any main node, create a new main node and attach it
                if (!word_found)
                {
                    m_node *m_new = malloc(sizeof(m_node));
                    s_node *s_new = malloc(sizeof(s_node));
                    if (!m_new || !s_new) return FAILURE;

                    m_new->file_count = 1;
                    strcpy(m_new->word, word);
                    m_new->main_link = NULL;
                    m_new->sub_link = s_new;

                    s_new->word_count = 1;
                    strcpy(s_new->file_name, temp->f_name);
                    s_new->s_sub_link = NULL;
                    mprev->main_link = m_new;
                }
            }
        }
        printf("SUCCESS: Indexing complete for %s\n", temp->f_name);
        fclose(fptr);
        temp = temp->link;
    }

    return SUCCESS;
}