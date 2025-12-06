#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {

    char names[100][50];
    int phones[100];         
    char purposes[100][50];
    char dates[100][20];
    char times[100][20];
    int checkout[100];

    int count = 0;
    int choice;
    int i;

    while (1) {
        printf("\n\n======================================\n\n");
        printf("===== USTP VISITOR RECORD SYSTEM =====");
        printf("\n\n======================================\n\n");
        printf("1. Check-in a visitor\n");
        printf("2. Check-out a visitor\n");
        printf("3. View all visitor records\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");

        // ===== FIXED MENU INPUT =====
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter numbers only.\n");
            while (getchar() != '\n'); // Clear invalid characters
            continue;
        }

        if (choice < 1 || choice > 4) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        
        if (choice == 1) {

            printf("\n----- CHECK-IN VISITOR -----\n");
           
            // enter full name
            printf("Enter Full Name: ");
            scanf(" %[^\n]", names[count]);

            // enter phone number
            while (1) {
                printf("Enter Phone Number (digits only): ");
                
                if (scanf("%d", &phones[count]) != 1) {
                    printf("Invalid phone number! Numbers only.\n");
                    while (getchar() != '\n'); 
                    continue;
                }

                if (phones[count] > 9999999) { // at least 8 digits
                    break;
                } else {
                    printf("Invalid phone number! Try again.\n");
                }
            }
            // enter purpose
            printf("Enter Purpose: ");
            scanf(" %[^\n]", purposes[count]);

            // Date input check
            while (1) {
                int ok = 1;
                printf("Enter Date (ex: 12/05/2025): ");
                scanf(" %[^\n]", dates[count]);

                for (i = 0; dates[count][i] != '\0'; i++) {
                    if (!isdigit(dates[count][i]) && dates[count][i] != '/') {
                        ok = 0;
                        printf("Use numbers and '/' only. Try again.\n");
                        break;
                    }
                }
                if (ok) break;
            }

            // Time input check
            while (1) {
                int ok = 1;
                printf("Enter Time (ex: 7:00 AM): ");
                scanf(" %[^\n]", times[count]);

                for (i = 0; times[count][i] != '\0'; i++) {
                    if (!isdigit(times[count][i]) &&
                        times[count][i] != ':' &&
                        times[count][i] != ' ' &&
                        !isalpha(times[count][i])) {

                        ok = 0;
                        printf("Use format like 7:00 AM only. Try again.\n");
                        break;
                    }
                }
                if (ok) break;
            }

            checkout[count] = 0;
            printf("Visitor Checked-in Successfully!\n");

            count++;
        }

        else if (choice == 2) {

            char searchName[50];
            int found = 0;

            printf("\n---- CHECK-OUT VISITOR ----\n");

            printf("Enter visitor full name: ");
            scanf(" %[^\n]", searchName);

            for (i = 0; i < count; i++) {
                if (strcmp(searchName, names[i]) == 0 && checkout[i] == 0) {
                    checkout[i] = 1;
                    printf("Visitor checked out successfully!\n");
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Visitor not found or already checked out.\n");
            }
        }

        else if (choice == 3) {

            printf("\n---- ALL VISITOR RECORDS ----\n");

            if (count == 0) {
                printf("No visitor records!\n");
            } else {
                for (i = 0; i < count; i++) {
                    printf("\nVisitor #%d\n", i + 1);
                    printf("Name: %s\n", names[i]);
                    printf("Phone: %d\n", phones[i]);
                    printf("Purpose: %s\n", purposes[i]);
                    printf("Date: %s\n", dates[i]);
                    printf("Time: %s\n", times[i]);

                    if (checkout[i] == 0)
                        printf("Status: Not Checked Out\n");
                    else
                        printf("Status: Checked Out\n");
                }
            }
        }

        else if (choice == 4) {
            printf("Thank you for using USTP Visitor System!\n");
            break;
        }
    }

    return 0;
}