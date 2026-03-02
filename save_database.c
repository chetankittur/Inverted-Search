#include "insearch.h"

int save_database(c_db *hash_t)
{
    char database[15];
    printf("Enter the database name (eg: backup.txt): ");
    scanf("%s", database);
    
    // Open the user-specified database file for writing (overwrite)
    FILE *fp = fopen(database, "w");
    if (fp == NULL)
    {
        printf("ERROR: Could not create/open '%s' for writing.\n", database);
        return FAILURE;
    }

    // Iterate through hash table and serialize each main node and its sub-nodes
    for (int key = 0; key < 28; key++)
    {
        if (hash_t[key].m_link != NULL)
        {
            m_node *m_temp = hash_t[key].m_link;
            while (m_temp != NULL)
            {
                // Write main node header: #index;word;file_count;
                fprintf(fp, "#%d;%s;%d;", key, m_temp->word, m_temp->file_count);
                s_node *s_temp = m_temp->sub_link;
                // Write each sub-node as file_name;word_count;
                while (s_temp != NULL)
                {
                    fprintf(fp, "%s;%d;", s_temp->file_name, s_temp->word_count);
                    s_temp = s_temp->s_sub_link;
                }
                // End of record marker
                fprintf(fp, "#\n");
                m_temp = m_temp->main_link;
            }
        }
    }

    printf("INFO: Database exported successfully to '%s'.\n", database);
    fclose(fp);
    return SUCCESS;
}