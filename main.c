#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "school.h"

#define ADD_STUDENT (1)
#define GET_STUDENT_DETAILS (2)
#define DISPLAY_ALL_STUDENTS (3)
#define DISPLAY_CLASS (4)
#define SEARCH_STUDENT (5)
#define EDIT_STUDENT_DETAILS (6)
#define REMOVE_STUDENT (7)
#define EXIT (8)

int total_fees[3] = {4200, 4500, 4800};


//STEM Senior High School SYSTEM
int main() {
        int choice;
        struct details_s student;

        // Reset student struct instance
        memset(&student, 0, sizeof(student));

        printf("\n--- STEM SHS Management System ---\n");
        printf("1. Add Student\n2. Get Student Details\n3. Display All Registered Students\n4. Display Class\n");
        printf("5. Search Student\n6. Edit Student Details\n7. Remove Student\n8. Exit\n");


        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        
        FILE *students_fp = fopen(STUDENTS_FILE, "rb+");
        if (students_fp == NULL) {
                printf("Error opening students file..\n");
                return -1;
        }

        //SWITCH
        switch (choice) {
                case ADD_STUDENT:
                        add_student(students_fp, &student);
                        break;
                case GET_STUDENT_DETAILS:
                        get_student(students_fp, &student);
                        break;
                case DISPLAY_ALL_STUDENTS:
                        get_class(students_fp, &student, 0);
                        break;
                case DISPLAY_CLASS:
                        get_class(students_fp, &student, 1);
                        break;
                case SEARCH_STUDENT:
                        search_student(students_fp, &student);
                        break;
                case EDIT_STUDENT_DETAILS:
                        edit_student(students_fp, &student);
                        break;
                case REMOVE_STUDENT:
                        remove_student(students_fp, &student);
                        break;
                case EXIT:
                        printf("\033[1mExiting system.\033[0m \n\n");
                        return 0;
                default:
                        printf("Invalid choice.\n\n");
        }

        fclose(students_fp);

        return 0;
}
