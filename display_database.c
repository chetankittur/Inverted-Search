#include "insearch.h"

int display_database(c_db *hash_t)
{
    // Print top border
    printf("\n+-------+------------------+------------+---------------+------------+\n");
    printf("| Index | Word             | File Count | File Name     | Word Count |\n");
    printf("+-------+------------------+------------+---------------+------------+\n");

    // Traverse all hash indices
    for (int key = 0; key < 28; key++)
    {
        // Process only non-empty buckets
        if (hash_t[key].m_link != NULL)
        {
            m_node *m_temp = hash_t[key].m_link;

            // Traverse main nodes
            while (m_temp != NULL)
            {
                s_node *s_temp = m_temp->sub_link;
                int first_sub_node = 1;

                // Traverse sub-nodes (file list)
                while (s_temp != NULL)
                {
                    if (first_sub_node)
                    {
                        // Print full row for first sub-node
                        printf("| %5d | %-16s | %10d | %-13s | %10d |\n",
                               key,
                               m_temp->word,
                               m_temp->file_count,
                               s_temp->file_name,
                               s_temp->word_count);
                        first_sub_node = 0;
                    }
                    else
                    {
                        // Print only file name and count for remaining sub-nodes
                        printf("|       |                  |            | %-13s | %10d |\n",
                               s_temp->file_name,
                               s_temp->word_count);
                    }

                    s_temp = s_temp->s_sub_link;
                }

                // Print separator after each word entry
                printf("+-------+------------------+------------+---------------+------------+\n");
                m_temp = m_temp->main_link;
            }
        }
    }

    return SUCCESS;
}
