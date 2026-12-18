#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "student.h"

/* Removes the node with this roll. If name is non-NULL it must match too. */
static int remove_node(int roll, const char *name)
{
    Node **pp = &head;
    while (*pp) {
        Node *p = *pp;
        if (p->roll == roll && (name == NULL || name_cmp(p->name, name) == 0)) {
            *pp = p->next;
            free(p);
            return 1;
        }
        pp = &p->next;
    }
    return 0;
}

static void delete_by_roll(void)
{
    int roll = read_int("Enter Roll Number to delete: ");
    if (remove_node(roll, NULL))
        printf("Record with Roll No %d deleted.\n", roll);
    else
        printf("No record with Roll No %d.\n", roll);
}

static void delete_by_name(void)
{
    char name[NAME_LEN];
    Node *p;
    int count = 0, roll;

    printf("Enter Name to delete: ");
    read_line(name, sizeof name);

    for (p = head; p; p = p->next) {
        if (name_cmp(p->name, name) == 0) {
            if (count == 0)
                print_table_header();
            print_record(p);
            count++;
        }
    }
    if (count == 0) {
        printf("No record found with name \"%s\".\n", name);
        return;
    }
    print_rule();

    roll = read_int("Enter Roll Number of the record to delete: ");
    if (remove_node(roll, name))
        printf("Record with Roll No %d deleted.\n", roll);
    else
        printf("That roll number is not among the matches.\n");
}

void stud_del(void)
{
    char choice[16];

    if (head == NULL) {
        printf("No records to delete.\n");
        return;
    }
    printf("\n R/r : Delete using Roll Number\n N/n : Delete using Name\n");
    printf("Enter Your Choice: ");
    read_line(choice, sizeof choice);

    switch (tolower((unsigned char)choice[0])) {
    case 'r': delete_by_roll(); break;
    case 'n': delete_by_name(); break;
    default:  printf("Invalid choice.\n");
    }
}
