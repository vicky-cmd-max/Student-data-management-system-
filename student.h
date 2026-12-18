#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>

#define NAME_LEN  50
#define DATA_FILE "student.dat"

typedef struct node {
    int roll;
    char name[NAME_LEN];
    float percentage;
    struct node *next;
} Node;

extern Node *head;

/* main.c (utilities) */
void  read_line(char *buf, int size);
int   read_int(const char *prompt);
float read_percentage(const char *prompt);
Node *find_by_roll(int roll);
int   name_cmp(const char *a, const char *b);
void  free_list(void);

/* stud_show.c */
void print_rule(void);
void print_table_header(void);
void print_record(const Node *p);

/* operations */
void stud_add(void);     /* stud_add.c  */
void stud_del(void);     /* stud_del.c  */
void stud_show(void);    /* stud_show.c */
void stud_mod(void);     /* stud_mod.c  */
void stud_sort(void);    /* stud_sort.c */
int  stud_save(void);    /* stud_save.c */
int  stud_load(void);    /* stud_save.c */

#endif /* STUDENT_H */
