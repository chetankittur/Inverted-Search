#include "insearch.h"

int read_and_validate(int argc, char *argv[], f_list **head) {
    // Validate each command-line argument (skip argv[0]) and add valid files to the file list
    for (int i = 1; i < argc; i++) {
        if (open_files(argv[i]) == SUCCESS) {
            f_list *temp = *head;
            int duplicate = 0;

            // Check for duplicates in the linked list of validated files
            while (temp != NULL) {
                if (strcmp(temp->f_name, argv[i]) == 0) {
                    printf("WARNING: Duplicate file skipped: %s\n", argv[i]);
                    duplicate = 1;
                    break;
                }
                temp = temp->link;
            }

            // If not a duplicate, prepend the new file to the head of the list
            if (!duplicate) {
                f_list *new = malloc(sizeof(f_list));
                strcpy(new->f_name, argv[i]);
                new->link = *head;
                *head = new;
                printf("INFO: File '%s' validated and added to list successfully.\n", argv[i]);
            }
        } else {
            // Inform user if the file failed validation (empty, wrong extension, or missing)
            printf("ERROR: File '%s' is empty, not a .txt file, or does not exist.\n", argv[i]);
        }
    }
    return SUCCESS;
}

int open_files(char *argv) {
    char *ext = strrchr(argv, '.');
    if (ext && strcmp(ext, ".txt") == 0) {
        // Only accept .txt files and ensure they are non-empty
        FILE *fptr = fopen(argv, "r");
        if (fptr) {
            fseek(fptr, 0, SEEK_END);
            if (ftell(fptr) > 0) {
                fclose(fptr);
                return SUCCESS; 
            }
            fclose(fptr);
        }
    }
    return FAILURE;
}