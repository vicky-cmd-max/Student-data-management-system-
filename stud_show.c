#include <stdio.h>
#include "student.h"

void print_rule(void)
{
    printf("--------------------------------------\n");
}

void print_table_header(void)
{
    print_rule();
    printf("%-11s %-15s %s\n", "Roll No", "Name", "Percentage");
    print_rule();
}

void print_record(const Node *p)
{
    printf("%-11d %-15s %.2f\n", p->roll, p->name, p->percentage);
}

void stud_show(void)
{
    const Node *p;

    if (head == NULL) {
        printf("No records to display.\n");
        return;
    }
    print_table_header();
    for (p = head; p; p = p->next)
        print_record(p);
    print_rule();
}
