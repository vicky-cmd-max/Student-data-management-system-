#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

/* Swap the record contents of two nodes (links stay in place). */
static void swap_data(Node *a, Node *b)
{
    char tmp_name[NAME_LEN];
    int tmp_roll;
    float tmp_pct;

    tmp_roll = a->roll;        a->roll = b->roll;               b->roll = tmp_roll;
    tmp_pct  = a->percentage;  a->percentage = b->percentage;   b->percentage = tmp_pct;
    strcpy(tmp_name, a->name); strcpy(a->name, b->name);        strcpy(b->name, tmp_name);
}

void stud_sort(void)
{
    char buf[16];
    int by_name, swapped;
    Node *p;

    if (head == NULL) {
        printf("No records to sort.\n");
        return;
    }

    printf("\n N/n : Sort by Name\n P/p : Sort by Percentage\n");
    printf("Enter Your Choice: ");
    read_line(buf, sizeof buf);

    switch (tolower((unsigned char)buf[0])) {
    case 'n': by_name = 1; break;
    case 'p': by_name = 0; break;
    default:
        printf("Invalid choice.\n");
        return;
    }

    /* Bubble sort on the linked list. */
    do {
        swapped = 0;
        for (p = head; p->next; p = p->next) {
            int out_of_order = by_name
                ? name_cmp(p->name, p->next->name) > 0
                : p->percentage < p->next->percentage;  /* highest first */
            if (out_of_order) {
                swap_data(p, p->next);
                swapped = 1;
            }
        }
    } while (swapped);

    printf("List sorted by %s.\n",
           by_name ? "name (A-Z)" : "percentage (highest first)");
}
