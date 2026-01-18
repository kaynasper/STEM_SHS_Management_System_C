#include <stdio.h>
#include <string.h>

#include "school.h"


// Function to get a student from database based on their student ID number
int get_student(FILE *students_fp, struct details_s *student)
{       
        int entered_id;
        int found = 0;

        printf("\nEnter student ID: ");
        scanf("%d" , &entered_id);

        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (student->id == entered_id) {
                        display_student_card(student);
                        found++;
                }
        }

        if (found == 0) printf("\n\033[1mNo student with that Number.\033[0m \n\n");

        return 0;
}


//Function to display an entire class or all classes
int get_class(FILE *students_fp, struct details_s *student, int spec)
{
        int entered_class = 0;
        int found = 0;
        int class_list = 0;
        
        if (spec == 1) {
                printf("\nEnter Class to display (SHS 1-3): ");
                scanf("%d" , &entered_class);
        }

        if (entered_class > 3) {
                printf("\n\033[1mClass doesn't exist.\033[0m\n\n");
                return -1;
        }

        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (student->id > 0) {
                        if (found == 0) {
                                printf("\n\n");
                                print_separator();
                                printf(" \033[2m STEM SHS SCHOOL\033[0m \n");

                                if (spec == 1) {
                                        printf("  CLASS: \033[1mSHS %d\033[0m \n", entered_class);
                                }
                                else {
                                        printf("  ALL CLASSES \n");
                                }

                                print_separator();
                        }

                        if (spec == 1) {
                                if (student->level == entered_class) {
                                        display_class_strip(student, student->level, class_list+1);
                                        class_list++;
                                }
                        }
                        else {
                                display_class_strip(student, student->level, found+1);
                        }

                        found++;
                }
        }

        print_separator();

        if (found == 0) {
                printf("\n\033[1mNo students.\033[0m \n\n");
        }
        else {
                if (spec == 1) {
                        printf("  %d total students in class.\n\n", class_list);
                }
                else {
                        printf("  %d total.\n\n", found);
                }
        }

        return 0;
}


//Function to search for students based using their surname
int search_student(FILE *students_fp, struct details_s *student)
{
        char search_temp[32];
        int found = 0;

        printf("\nEnter student lastname: ");
        scanf(" %31[^\n]%*c", search_temp);

        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (strcmp(student->lastname, search_temp) == 0) {
                        display_student_card(student);
                        
                        found++;
                }
        }

        if (found == 0) printf("\n\033[1mNo students found.\033[0m \n\n");

        return 0;
}
