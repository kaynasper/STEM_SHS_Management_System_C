#ifndef SCHOOL_H
#define SCHOOL_H

#define STUDENTS_FILE ("database.dat")

extern int total_fees[3];


// Structure for storing student information
struct details_s{
        int id;
        char firstnames[64];
        char lastname[32];
        int age;
        int level;
        int fees_paid;
};


// Functions
int add_student(FILE *students_fp, struct details_s *student);
int get_student(FILE *students_fp, struct details_s *student);
int get_class(FILE *students_fp, struct details_s *student, int spec);

void display_student_card(struct details_s *student);
void display_class_strip(struct details_s *student, int class, int found);
void print_separator();

int search_student(FILE *students_fp, struct details_s *student);
int edit_student(FILE *students_fp, struct details_s *student);
int remove_student(FILE *students_fp, struct details_s *student);


#endif // SCHOOL_H



/*
Functions accross C files involved have to be referenced in the header file



ReadMe
*/
