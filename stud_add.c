#include <stdio.h>
#include <stdlib.h>
#include "student.h"

/* Smallest positive roll number not already in use. */
static int next_free_roll(void)
{
    int roll = 1;
    while (find_by_roll(roll))
        roll++;
    return roll;
}

void stud_add(void)
{
    Node *n = malloc(sizeof *n);
    Node *p;

    if (!n) {
        printf("Out of memory.\n");
        return;
    }

    n->roll = next_free_roll();

    do {
        printf("Enter Student Name: ");
        read_line(n->name, NAME_LEN);
        if (n->name[0] == '\0')
            printf("Name cannot be empty.\n");
    } while (n->name[0] == '\0');

    n->percentage = read_percentage("Enter Percentage: ");
    n->next = NULL;

    if (head == NULL) {
        head = n;
    } else {
        p = head;
        while (p->next)
            p = p->next;
        p->next = n;
    }
    printf("Record added with Roll No %d.\n", n->roll);
}
