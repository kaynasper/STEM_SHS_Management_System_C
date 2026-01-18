#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "school.h"


// Function to add new student
int add_student(FILE *students_fp, struct details_s *student)
{
        int ret = 0;
        int entered_id = 0;

        printf("\nEnter Student ID: ");
        scanf("%d", &entered_id);

        //Check if student ID already used
        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (student->id == entered_id) {
                        printf("\n\033[1mStudent ID already exists.\033[0m \n\n");
                        return -1;
                }
        }

        if (entered_id > 9999 || entered_id < 1000) {
                printf("\n\033[1mStudent ID shoud be 4 numbers.\033[0m \n\n");
                return -2;
        }

        student->id = entered_id;

        //Enter student details
        printf("Enter Student Firstnames: ");
        scanf(" %63[^\n]%*c", student->firstnames);
        
        printf("Enter Student Lastname: ");
        scanf(" %31[^\n]%*c", student->lastname);
        
        do {
                printf("Enter age: ");
                scanf("%d", &student->age);
        }
        while (student->age < 10 || student->age > 40);

        do {
                printf("Enter Student Class(SHS 1-3): ");
                scanf("%d", &student->level);
        }
        while (student->level < 1 || student->level > 3);

        do {
                printf("Enter Fees Paid (Total: %d): ", total_fees[(student->level)-1]);
                scanf("%d", &student->fees_paid);
        }
        while ((student->fees_paid) > (total_fees[(student->level)-1]));


        // Save to DATABASE
        // Move file pointer to the end of the file & write
        fseek(students_fp, 0, SEEK_END);
        ret = fwrite(student, sizeof(struct details_s), 1, students_fp);

        if (ret) {
                printf("\nStudent added successfully!\n");
        }
        else {
                printf("\nStudent addeding failed!\n");
        }

        return 0;
}



// Function to remove a student
int remove_student(FILE *students_fp, struct details_s *student)
{
        struct details_s clearing;
        char prompt[4];

        int entered_id = 0;
        int found = 0;
        int ret = 0;
        
        printf("\nEnter student ID: ");
        scanf("%d" , &entered_id);

        memset(&clearing, 1, sizeof(struct details_s));

        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (student->id == entered_id) {
                        display_student_card(student);            
                        found++;
                        break;
                }
        }

        if (found == 0) {
                printf("\n\033[1mNo student with that ID.\033[0m \n\n");
                return -1;
        }

        printf("Remove student ? (yes/no): ");
        scanf(" %3[^\n]%*c", prompt);

        ret = strcmp(prompt, "yes");
        if (ret != 0) return -1;
        
        //Contunue to remove the said student
        rewind(students_fp);
        ret = 0;

        strcpy(clearing.firstnames, "****");
        strcpy(clearing.lastname, "****");
        clearing.age = -1;
        clearing.level = -1;
        clearing.fees_paid = -1;
        clearing.id = -1;

        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (student->id == entered_id) {
                        // Move the file position back to the beginning of this particular record
                        fseek(students_fp, -(long)sizeof(struct details_s), SEEK_CUR);

                        // Write the new data in place of the old record
                        ret = fwrite(&clearing, sizeof(struct details_s), 1, students_fp);

                        if (ret > 0) printf("\n\033[1mStudent Removed!\033[0m \n\n");
                        break;
                }
        }                    

        return 0;
}
