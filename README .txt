STUDENT RECORD MANAGEMENT SYSTEM
================================

Files:
  main.c       - Main menu and program control
  student.h    - Structure and function declarations
  stud_add.c   - Add student records (asks y/n to add another)
  stud_del.c   - Delete records by roll number or name
  stud_show.c  - Display all records
  stud_mod.c   - Modify a record
  stud_save.c  - Save/load records and input helper functions
  stud_sort.c  - Sort records by name or percentage
  Makefile     - Compile, run and clean the project

Compile:
  make

Run:
  ./student

Compile and run:
  make run

Remove object files and executable:
  make clean

The program saves records in student.dat when the user selects V,
or chooses S at the exit menu. Saved records are loaded automatically
when the program starts.
