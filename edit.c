#include <stdio.h>
#include <string.h>

#include "school.h"


// The Edit student function
int edit_student(FILE *students_fp, struct details_s *student)
{
        int entered_id;
        int found = 0;

        char temp_firstnames[64];
        char temp_lastname[32];

        struct details_s editing;
        memset(&editing, 1, sizeof(struct details_s));

        printf("\nEnter student ID: ");
        scanf("%d" , &entered_id);
        
        while(fread(student, sizeof(struct details_s), 1, students_fp))
        {
                if (student->id == entered_id) {
                        display_student_card(student);

                        strcpy(editing.firstnames, student->firstnames);
                        strcpy(editing.lastname, student->lastname);
                        editing.age = student->age;
                        editing.level = student->level;
                        editing.fees_paid = student->fees_paid;
                        editing.id = student->id;
                
                        found++;
                }
        }
        
        if (found == 0) {
                printf("\n\033[1mNo student with that ID number.\033[0m \n\n");
                return 0;
        }

        int edit_run = 1;
        int edit_choice;

        while (edit_run > 0) {
                if (edit_run > 1) {
                        printf("\nAnything else you want to edit ?:\n");
                }
                else {
                        printf("\nWhat do you want to edit ?:\n");
                }

                printf("1. Firstnames\n2. Lastname\n3. Age\n4. Class\n5. Fees paid\n");
                printf("6. Done Editing\n");

                printf("\nEnter your choice: ");
                scanf("%d", &edit_choice);
                

                switch (edit_choice)
                {
                        case(1):
                                printf("Enter new firstname(s): ");
                                scanf(" %63[^\n]%*c", temp_firstnames);

                                strcpy(editing.firstnames, temp_firstnames);
                                break;

                        case(2):
                                printf("Enter new lastname: ");
                                scanf(" %31[^\n]%*c", temp_lastname);

                                strcpy(editing.lastname, temp_lastname);
                                break;

                        case(3):
                                printf("Enter new age: ");
                                scanf("%d", &editing.age);

                                break;

                        case(4):
                                printf("Enter new class (SHS 1-3): ");
                                scanf("%d", &editing.level);

                                if (editing.level > 3) {
                                        printf("\n\033[1mStudents classes are from SHS 1 to 3.\033[0m \n\n");
                                        return -2;
                                }
                                
                                break;
                                
                        case(5):
                                printf("Enter new fees paid (Total: %d): ", total_fees[editing.level-1]);
                                scanf("%d", &editing.fees_paid);
                                
                                break;

                        case(6):
                                rewind(students_fp);
                                int ret = 0;

                                while(fread(student, sizeof(struct details_s), 1, students_fp))
                                {
                                        if (student->id == entered_id) {
                                                // Move the file position back to the beginning of this particular record
                                                fseek(students_fp, -(long)sizeof(struct details_s), SEEK_CUR);

                                                // Write the new data in place of the old record
                                                ret = fwrite(&editing, sizeof(struct details_s), 1, students_fp);
                                        
                                                if (ret == 0) {
                                                        printf("\nRecord updating Failed!\n");
                                                        return -1;
                                                }
                                                else {
                                                        printf("\nRecord updated successfully.\n");
                                                        display_student_card(&editing);
                                                        break;
                                                }
                                        }
                                }

                                
                                edit_run = -1;
                                break;

                        default:
                                printf("Wrong Entry.. try again\n");
                                break;
                }
                edit_run++;
        }

        return 0;
}
