#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#include "common.h"
#include "parse.h"

int add_employee(struct dbheader_t *dbhdr, struct employee_t *employees, char *addstring) {
    printf("Adding employee: %s\n", addstring);

    struct employee_t *new_emp = &employees[dbhdr->count - 1];

    memset(new_emp, 0, sizeof(struct employee_t));

    char *name = strtok(addstring, ",");
    char *addr = strtok(NULL, ",");
    char *hours_str = strtok(NULL, ",");

    if (!name || !addr || !hours_str) {
        fprintf(stderr, "Invalid add format. Expected: Name,Address,Hours\n");
        return STATUS_ERROR;
    }

    strncpy(new_emp->name, name, sizeof(new_emp->name) - 1);
    strncpy(new_emp->address, addr, sizeof(new_emp->address) - 1);
    new_emp->hours = atoi(hours_str); // Convertir string a entero

    return STATUS_SUCCESS;
}

int read_employees(int fd, struct dbheader_t *dbhdr, struct employee_t **employeesOut) {
    if (fd < 0) {
        fprintf(stderr, "Got a bad file descriptor\n");
        return STATUS_ERROR;
    }

    unsigned short count = dbhdr->count; 

    lseek(fd, sizeof(struct dbheader_t), SEEK_SET);

    struct employee_t *employees = calloc(count, sizeof(struct employee_t));
    if (employees == NULL) {
        perror("calloc");
        return STATUS_ERROR;
    }

    ssize_t expected_size = count * sizeof(struct employee_t);
    if (read(fd, employees, expected_size) != expected_size) {
        perror("read");
        free(employees);
        return STATUS_ERROR;
    }

    for (int i = 0; i < count; i++) {
        employees[i].hours = ntohl(employees[i].hours);
    }

    *employeesOut = employees;
    return STATUS_SUCCESS;
}

void output_file(int fd, struct dbheader_t *dbhdr, struct employee_t *employees) {
    if (fd < 0) return;

    uint32_t real_count = dbhdr->count;
    struct dbheader_t net_header;

    
    uint32_t total_size = sizeof(struct dbheader_t) + (real_count * sizeof(struct employee_t));

    
    net_header.magic = htonl(dbhdr->magic);
    net_header.filesize = htonl(total_size);
    net_header.count = htons(dbhdr->count);
    net_header.version = htons(dbhdr->version);

    lseek(fd, 0, SEEK_SET);
    write(fd, &net_header, sizeof(struct dbheader_t));

    
    for (int i = 0; i < (int)real_count; i++) {
        uint32_t hours_net = htonl(employees[i].hours);
        write(fd, employees[i].name, sizeof(employees[i].name));
        write(fd, employees[i].address, sizeof(employees[i].address));
        write(fd, &hours_net, sizeof(uint32_t));
    }
}

int validate_db_header(int fd, struct dbheader_t **headerOut) {
    if (fd < 0) {
        printf("Got a bad file descriptor from the user\n");
        return STATUS_ERROR;
    }

    struct dbheader_t *header = calloc(1, sizeof(struct dbheader_t));
    if (header == NULL) {
        perror("Failed to allocate memory for dbheader");
        return STATUS_ERROR;
    }

    if (read(fd, header, sizeof(struct dbheader_t)) != sizeof(struct dbheader_t)) {
        perror("Failed to read dbheader from file");
        free(header);
        return STATUS_ERROR;
    }

    
    header->version = ntohs(header->version);
    header->count = ntohs(header->count);
    header->magic = ntohl(header->magic);
    header->filesize = ntohl(header->filesize);

    if (header->magic != HEADER_MAGIC) {
        printf("Invalid database file: incorrect magic number\n");
        free(header);
        return STATUS_ERROR;
    }

    if (header->version != 0x1) {
        printf("Unsupported database version: %u\n", header->version);
        free(header);
        return STATUS_ERROR;
    }

    struct stat dbstat = {0};
    fstat(fd, &dbstat);
    if (header->filesize != dbstat.st_size) {
        printf("Database file size mismatch\n");
        free(header);
        return STATUS_ERROR;
    }

    *headerOut = header;
    return STATUS_SUCCESS; 
}

int create_db_header(int fd, struct dbheader_t **headerOut) {
    struct dbheader_t *header = malloc(sizeof(struct dbheader_t));
    if (header == NULL) {
        perror("malloc");
        return STATUS_ERROR;
    }

    header->version = 0x1;  
    header->count = 0;      
    header->magic = HEADER_MAGIC;
    header->filesize = sizeof(struct dbheader_t);

    *headerOut = header;
    return STATUS_SUCCESS;
}

int remove_employee(struct dbheader_t *dbhdr, struct employee_t *employees, char *name) {
    int found = -1;
    for (int i = 0; i < dbhdr->count; i++) {
        if (strcmp(employees[i].name, name) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Employee '%s' not found.\n", name);
        return STATUS_ERROR;
    }

    // Shift employees to the left to "delete" the entry
    for (int i = found; i < dbhdr->count - 1; i++) {
        employees[i] = employees[i + 1];
    }

    dbhdr->count--;
    printf("Employee '%s' removed successfully.\n", name);
    return STATUS_SUCCESS;
}


int update_employee(struct dbheader_t *dbhdr, struct employee_t *employees, char *update_string) {
    char *name = strtok(update_string, ",");
    char *hours_str = strtok(NULL, ",");

    if (!name || !hours_str) {
        printf("Invalid update format. Use: 'Name,Hours'\n");
        return STATUS_ERROR;
    }

    int new_hours = atoi(hours_str);

    for (int i = 0; i < dbhdr->count; i++) {
        if (strcmp(employees[i].name, name) == 0) {
            employees[i].hours = new_hours;
            printf("Updated %s's hours to %d\n", name, new_hours);
            return STATUS_SUCCESS;
        }
    }

    printf("Employee '%s' not found for update.\n", name);
    return STATUS_ERROR;
}

void list_employees(struct dbheader_t *dbhdr, struct employee_t *employees) {
    int i = 0;
    unsigned short count = dbhdr->count;

    printf("Total employees: %hu\n", count);

    for (i = 0; i < count; i++) {
        printf("Employee %d:\n", i);
        printf("\tName: %s\n", employees[i].name);
        printf("\tAddress: %s\n", employees[i].address);
        printf("\tHours: %u\n", employees[i].hours);
    }
}