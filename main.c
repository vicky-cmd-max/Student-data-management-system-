#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

Node *head = NULL;

/* ---------- input and list utilities ---------- */

/* Reads one line into buf (newline removed). On end of input the data is
   saved automatically so nothing is lost, then the program exits. */
void read_line(char *buf, int size)
{
    char *nl;
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput closed. Saving and exiting.\n");
        stud_save();
        free_list();
        exit(0);
    }
    nl = strchr(buf, '\n');
    if (nl) {
        *nl = '\0';
    } else {
        int c, discarded = 0;
        while ((c = getchar()) != '\n' && c != EOF)
            discarded = 1;
        if (discarded)
            printf("Input too long, only the first %d characters were kept.\n",
                   size - 1);
    }
}

int read_int(const char *prompt)
{
    char buf[64], extra;
    int v;
    for (;;) {
        printf("%s", prompt);
        read_line(buf, sizeof buf);
        if (sscanf(buf, "%d %c", &v, &extra) == 1)
            return v;
        printf("Invalid number, try again.\n");
    }
}

/* Accepts 0-100 and rounds to two decimals so that the saved value
   reloads to exactly the same number. */
float read_percentage(const char *prompt)
{
    char buf[64], extra;
    float v;
    for (;;) {
        printf("%s", prompt);
        read_line(buf, sizeof buf);
        if (sscanf(buf, "%f %c", &v, &extra) == 1 && v >= 0 && v <= 100)
            return (float)((long)(v * 100.0f + 0.5f)) / 100.0f;
        printf("Enter a percentage between 0 and 100.\n");
    }
}

Node *find_by_roll(int roll)
{
    Node *p = head;
    while (p && p->roll != roll)
        p = p->next;
    return p;
}

/* Case-insensitive comparison: <0, 0, >0 like strcmp. */
int name_cmp(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb)
            return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

void free_list(void)
{
    Node *p = head;
    while (p) {
        Node *next = p->next;
        free(p);
        p = next;
    }
    head = NULL;
}

/* ---------- menu ---------- */

static void print_menu(void)
{
    printf("\n**** STUDENT RECORD MENU ****\n");
    printf("A/a : Add New Record\n");
    printf("D/d : Delete a Record\n");
    printf("S/s : Show the List\n");
    printf("M/m : Modify a Record\n");
    printf("V/v : Save\n");
    printf("T/t : Sort the List\n");
    printf("E/e : Exit\n");
    printf("Enter Your Choice: ");
}

/* Returns 1 when the program should end. */
static int exit_menu(void)
{
    char buf[16];

    printf("\n S/s : Save and Exit\n E/e : Exit Without Saving\n");
    printf("Enter Your Choice: ");
    read_line(buf, sizeof buf);

    switch (tolower((unsigned char)buf[0])) {
    case 's':
        if (stud_save())
            return 1;
        printf("Save failed, returning to the menu.\n");
        return 0;
    case 'e':
        return 1;
    default:
        printf("Invalid choice.\n");
        return 0;
    }
}

int main(void)
{
    char buf[16];

    stud_load();

    for (;;) {
        print_menu();
        read_line(buf, sizeof buf);

        switch (tolower((unsigned char)buf[0])) {
        case 'a': stud_add();  break;
        case 'd': stud_del();  break;
        case 's': stud_show(); break;
        case 'm': stud_mod();  break;
        case 'v': stud_save(); break;
        case 't': stud_sort(); break;
        case 'e':
            if (exit_menu()) {
                free_list();
                printf("Goodbye!\n");
                return 0;
            }
            break;
        default:
            printf("Invalid choice.\n");
        }
    }
}
