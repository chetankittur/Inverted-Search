#include "insearch.h"

int search_database(c_db *hash_table, char *word)
{
    // Get hash index for the word
    int index = get_hash_index(word[0]);

    // Access the corresponding hash table index
    m_node *m_temp = hash_table[index].m_link;

    // Traverse main nodes at that index
    while (m_temp != NULL)
    {
        // Check if the word matches
        if (strcmp(m_temp->word, word) == 0)
        {
            // Print total number of files containing the word
            if(m_temp->file_count==1)
            printf("Word '%s' is present in %d file\n", word, m_temp->file_count);
            else
            printf("Word '%s' is present in %d files\n", word, m_temp->file_count);

            // Traverse sub nodes to print file-wise count
            s_node *s_temp = m_temp->sub_link;
            while (s_temp != NULL)
            {
                printf("In %s : %d time%s\n",
                       s_temp->file_name,
                       s_temp->word_count,
                       (s_temp->word_count > 1) ? "s" : "");

                s_temp = s_temp->s_sub_link;
            }
            return SUCCESS;
        }

        // Move to next main node
        m_temp = m_temp->main_link;
    }

    // Word not found case
    printf("Word '%s' is not found\n", word);
    return DATA_NOT_FOUND;
}

int get_hash_index(char ch)
{
    if (isalpha(ch))
    {
        // Map letters a-z to indices 0-25
        return tolower(ch) - 'a';
    }
    else if (isdigit(ch))
    {
        // Digit bucket
        return 26;
    }
    else
    {
        // All other characters
        return 27;
    }
}
