#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* Writes every record to student.dat, one field per line.
   Returns 1 on success, 0 if the file could not be written. */
int stud_save(void)
{
    FILE *fp;
    Node *p;
    int ok = 1;

    fp = fopen(DATA_FILE, "w");
    if (!fp) {
        perror("Cannot open " DATA_FILE);
        return 0;
    }
    for (p = head; p; p = p->next)
        if (fprintf(fp, "%d\n%s\n%.2f\n", p->roll, p->name, p->percentage) < 0)
            ok = 0;
    if (fclose(fp) != 0)
        ok = 0;

    if (!ok) {
        printf("Error while writing %s.\n", DATA_FILE);
        return 0;
    }
    printf("Records saved to %s.\n", DATA_FILE);
    return 1;
}

/* Loads records from student.dat at startup. A missing file is not an error. */
int stud_load(void)
{
    FILE *fp;
    char l_roll[32], l_name[256], l_pct[32];
    Node **tail = &head, *n;

    fp = fopen(DATA_FILE, "r");
    if (!fp)
        return 0;

    free_list();
    while (fgets(l_roll, sizeof l_roll, fp) &&
           fgets(l_name, sizeof l_name, fp) &&
           fgets(l_pct, sizeof l_pct, fp)) {
        n = malloc(sizeof *n);
        if (!n)
            break;
        n->roll = (int)strtol(l_roll, NULL, 10);
        l_name[strcspn(l_name, "\n")] = '\0';
        strncpy(n->name, l_name, NAME_LEN - 1);
        n->name[NAME_LEN - 1] = '\0';
        n->percentage = strtof(l_pct, NULL);
        n->next = NULL;
        *tail = n;
        tail = &n->next;
    }
    fclose(fp);
    return 1;
}
