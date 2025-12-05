#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
    int roll;
    char name[50];
    float marks;
};

// Global login details
char currentUser[20];
char currentRole[10];

// Function declarations
int loginSystem();
void mainMenu();
void adminMenu();
void userMenu();
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
int rollExists(int);
void changePassword();

// ================================================================
//                       MAIN FUNCTION
// ================================================================
int main() {
    if (loginSystem()) {
        mainMenu();
    } else {
        printf("\nLogin failed. Exiting program...\n");
    }
    return 0;
}

// ================================================================
//                       LOGIN SYSTEM
// ================================================================
int loginSystem() {
    char username[20], password[20];
    char fileUser[20], filePass[20], fileRole[10];

    printf("============ LOGIN SCREEN ============\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: credentials.txt not found!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            strcpy(currentUser, fileUser);
            strcpy(currentRole, fileRole);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ================================================================
//                     MAIN MENU HANDLER
// ================================================================
void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else
        userMenu();
}

// ================================================================
//                        ADMIN MENU
// ================================================================
void adminMenu() {
    int choice;
    do {
        printf("\n=========== ADMIN MENU ===========\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Change Password\n");
        printf("7. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: changePassword(); break;

            case 7:
                printf("\nLogging out...\n");
                exit(0); // clean exit
                break;

            default: 
                printf("Invalid choice!\n");
        }
    } while (1);
}

// ================================================================
//                        USER MENU
// ================================================================
void userMenu() {
    int choice;
    do {
        printf("\n=========== USER MENU ===========\n");
        printf("1. Display All Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;

            case 3:
                printf("\nLogging out...\n");
                exit(0); // clean exit
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (1);
}

// ================================================================
//                    CHECK DUPLICATE ROLL
// ================================================================
int rollExists(int r) {
    struct Student st;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) return 0;

    while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == r) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// ================================================================
//                     ADD STUDENT RECORD
// ================================================================
void addStudent() {
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    struct Student st;

    printf("Enter Roll No: ");
    scanf("%d", &st.roll);

    if (rollExists(st.roll)) {
        printf("Error: Roll number already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    scanf("%s", st.name);
    printf("Enter Marks: ");
    scanf("%f", &st.marks);

    fprintf(fp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    fclose(fp);

    printf("Student added successfully!\n");
}

// ================================================================
//                     DISPLAY STUDENT RECORDS
// ================================================================
void displayStudents() {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found!\n");
        return;
    }

    struct Student st;

    printf("\nROLL\tNAME\tMARKS\n");
    printf("-----------------------------\n");

    while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
        printf("%d\t%s\t%.2f\n", st.roll, st.name, st.marks);
    }

    fclose(fp);
}

// ================================================================
//                     SEARCH FOR A STUDENT
// ================================================================
void searchStudent() {
    int r, found = 0;
    struct Student st;

    printf("Enter Roll Number: ");
    scanf("%d", &r);

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("File missing!\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == r) {
            printf("\nRecord Found:\n");
            printf("Roll: %d\nName: %s\nMarks: %.2f\n", st.roll, st.name, st.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found!\n");

    fclose(fp);
}

// ================================================================
//                     UPDATE RECORD
// ================================================================
void updateStudent() {
    int r, found = 0;
    struct Student st;

    printf("Enter Roll Number to Update: ");
    scanf("%d", &r);

    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll == r) {
            found = 1;
            printf("Enter New Name: ");
            scanf("%s", st.name);
            printf("Enter New Marks: ");
            scanf("%f", &st.marks);
        }
        fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Record updated successfully!\n");
    else
        printf("Record not found!\n");
}

// ================================================================
//                     DELETE RECORD
// ================================================================
void deleteStudent() {
    int r, found = 0;
    struct Student st;

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &r);

    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
        if (st.roll != r)
            fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Record deleted successfully!\n");
    else
        printf("Record not found!\n");
}

// ================================================================
//                     CHANGE PASSWORD
// ================================================================
void changePassword() {
    char newpass[20], user[20], pass[20], role[10];

    printf("Enter New Password: ");
    scanf("%s", newpass);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    FILE *temp = fopen("temp_cred.txt", "w");

    while (fscanf(fp, "%s %s %s", user, pass, role) == 3) {
        if (strcmp(user, currentUser) == 0)
            fprintf(temp, "%s %s %s\n", user, newpass, role);
        else
            fprintf(temp, "%s %s %s\n", user, pass, role);
    }

    fclose(fp);
    fclose(temp);

    remove(CREDENTIAL_FILE);
    rename("temp_cred.txt", CREDENTIAL_FILE);

    printf("Password changed successfully!\n");
}