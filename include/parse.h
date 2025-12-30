#ifndef PARSE_H
#define PARSE_H

#include "common.h"

struct dbheader_t {
    unsigned int magic;
    unsigned short version;
    unsigned short count;
    unsigned int filesize;
};

struct employee_t {
    char name[256];
    char address[256];
    unsigned int hours;
};

int create_db_header(int fd, struct dbheader_t **headerOut);
int validate_db_header(int fd, struct dbheader_t **headerOut);
int read_employees(int fd, struct dbheader_t *dbhdr, struct employee_t **employeesOut);
int add_employee(struct dbheader_t *dbhdr, struct employee_t *employees, char *addstring);
int remove_employee(struct dbheader_t *dbhdr, struct employee_t *employees, char *name);
int update_employee(struct dbheader_t *dbhdr, struct employee_t *employees, char *update_string);
void list_employees(struct dbheader_t *dbhdr, struct employee_t *employees);
void output_file(int fd, struct dbheader_t *dbhdr, struct employee_t *employees);

#endif