#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

/* mode: 'n' = match by name, 'p' = match by percentage */
static int matches(const Node *p, int mode, const char *name, float pct)
{
    if (mode == 'n')
        return name_cmp(p->name, name) == 0;
    return p->percentage == pct;
}

static void modify_record(Node *t)
{
    char buf[16], name[NAME_LEN];

    printf("\n N/n : Name\n P/p : Percentage\n");
    printf("Enter Your Choice: ");
    read_line(buf, sizeof buf);

    switch (tolower((unsigned char)buf[0])) {
    case 'n':
        do {
            printf("Enter new Name: ");
            read_line(name, sizeof name);
            if (name[0] == '\0')
                printf("Name cannot be empty.\n");
        } while (name[0] == '\0');
        strcpy(t->name, name);
        break;
    case 'p':
        t->percentage = read_percentage("Enter new Percentage: ");
        break;
    default:
        printf("Invalid choice. Record not changed.\n");
        return;
    }
    printf("Record updated.\n");
}

void stud_mod(void)
{
    char buf[16], name[NAME_LEN] = "";
    int mode, roll, count = 0;
    float pct = 0;
    Node *target = NULL, *p;

    if (head == NULL) {
        printf("No records to modify.\n");
        return;
    }

    printf("\n R/r : Roll Number\n N/n : Name\n P/p : Percentage\n");
    printf("Enter Your Choice: ");
    read_line(buf, sizeof buf);
    mode = tolower((unsigned char)buf[0]);

    if (mode == 'r') {
        roll = read_int("Enter Roll Number: ");
        target = find_by_roll(roll);
        if (!target) {
            printf("No record with Roll No %d.\n", roll);
            return;
        }
    } else if (mode == 'n' || mode == 'p') {
        if (mode == 'n') {
            printf("Enter Name: ");
            read_line(name, sizeof name);
        } else {
            pct = read_percentage("Enter Percentage: ");
        }

        for (p = head; p; p = p->next) {
            if (matches(p, mode, name, pct)) {
                if (count == 0)
                    print_table_header();
                print_record(p);
                count++;
            }
        }
        if (count == 0) {
            printf("No matching records found.\n");
            return;
        }
        print_rule();

        roll = read_int("Enter Roll Number of the record to modify: ");
        target = find_by_roll(roll);
        if (!target || !matches(target, mode, name, pct)) {
            printf("That roll number is not among the matches.\n");
            return;
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    modify_record(target);
}
