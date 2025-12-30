#include <stdio.h>
#include <stdbool.h>
#include <getopt.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

#include "common.h"
#include "file.h"
#include "parse.h"

void print_usage(char *argv[]) {
    printf("Usage: %s [-n] -f <filepath>\n", argv[0]);
    printf("  -n            Create a new file\n");
    printf("  -f <filepath> Specify the file path\n");
    return;
}

int main(int argc, char *argv[]) {
    
    char *filepath = NULL;
    char *addstring = NULL;
    char *removename = NULL;   // <--- Inicializada
    char *updatestring = NULL;
    bool newfile = false;
    bool list = false;
    int c;
    int dbfd = -1;
    struct dbheader_t *dbhdr = NULL;
    struct employee_t *employees = NULL;

    while ((c = getopt(argc, argv, "nf:a:lr:u:")) != -1) {
        switch (c) {
                case 'n':
                    newfile = true;
                    break;
                case 'f':
                    filepath = optarg;
                    break;

                case 'a':
                        addstring = optarg;
                        break;

                case 'l':
                        list = true;
                        break;

                case 'r':
                        removename = optarg;
                        break;
                case 'u':
                        updatestring = optarg;
                        break;
                
                case '?':
                    printf("Unknown option: %c\n", c);

                    break;
                default:
                    return -1;
        }
    
    }

    if (filepath == NULL) {
        printf("Filepath is required. Use -f <filepath> to specify the file.\n");
        print_usage(argv);

        return 0;
    }

    if (newfile) {
            dbfd = create_db_file(filepath);
            if (dbfd == STATUS_ERROR) {
                printf("Failed to create database file\n");
                return -1;
            }

            if (create_db_header(dbfd, &dbhdr) == STATUS_ERROR) {
                printf("Failed to create database header\n");
                return -1;
            }
    } else {
            dbfd = open_db_file(filepath);
            if (dbfd == STATUS_ERROR) {
                printf("Failed to open database file\n");
                return -1;
            }

            if (validate_db_header(dbfd, &dbhdr) == STATUS_ERROR) {
                printf("Failed to validate database header\n");
                return -1;
            }
    }

    if (read_employees(dbfd, dbhdr, &employees) != STATUS_SUCCESS) {
        printf("Failed to read employees from database file\n");
        return 0;
    }

    if (addstring) {
        dbhdr->count++;
        struct employee_t *temp = realloc(employees, dbhdr->count * sizeof(struct employee_t));
        if (temp == NULL) {
            printf("Failed to reallocate memory\n");
            return -1;
        }
        employees = temp;
        add_employee(dbhdr, employees, addstring);
        
    }


    if (updatestring) {
    update_employee(dbhdr, employees, updatestring);
}


    if (removename) {
    if (remove_employee(dbhdr, employees, removename) == STATUS_SUCCESS) {
        // We need to shrink the memory after removal
        struct employee_t *temp = realloc(employees, dbhdr->count * sizeof(struct employee_t));
        if (temp != NULL || dbhdr->count == 0) {
            employees = temp;
        }
    }
}

    

    
    if (list) {
        list_employees(dbhdr, employees);
    }

    dbhdr->filesize = sizeof(struct dbheader_t) + (dbhdr->count * sizeof(struct employee_t));
    
    
    output_file(dbfd, dbhdr, employees);
    
    
    if (ftruncate(dbfd, dbhdr->filesize) == -1) {
        perror("ftruncate");
    }

    
    free(employees);
    free(dbhdr);
    close(dbfd);

    return 0;
}