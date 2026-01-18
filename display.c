#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "school.h"


//Display student details
void display_student_card(struct details_s *student)
{
        int fees_paid_perc = student->fees_paid * 100;
 
        //Generate Card
        printf("\n\n--------------------------------------\n");
        printf("\t      STEM SHS\n");
        printf("--------------------------------------\n");
        printf("Student-ID: \t %d \n", student->id);
        printf("Full-Name: \t %s %s \n", student->firstnames, student->lastname);
        printf("Age:    \t %d years \n", student->age);
        printf("Class:    \t SHS %d \n\n", student->level);
        printf("Total-Fees: \t %d cedis \n", total_fees[(student->level)-1]);
        printf("Paid:    \t %d cedis \n", student->fees_paid);
        printf("Percentage: \t %d %% \n", fees_paid_perc / total_fees[(student->level)-1]);
        printf("--------------------------------------\n\n");
}


//Display class members
void display_class_strip(struct details_s *student, int class, int found)
{
        int fees_paid_perc = student->fees_paid * 100;

        //display class strip
        printf(" %d. %s %s \t\t\t  Student-ID: \033[1m%d\033[0m  |  SHS \033[1m%d\033[0m  |  Fees: \033[1m%d %%\033[0m \n", found, student->firstnames,
                                 student->lastname, student->id, class, fees_paid_perc / total_fees[(student->level)-1]);
}


void print_separator()
{
        printf("------------------------------------------------------------------------------------\n");
}
