#include <stdio.h>
#include "common.h"

int main(void) {
    int choice;
    do {
        printf("\n========== CAMPUS LOST & FOUND SYSTEM ==========\n");
        printf("1. Report a lost item\n");
        printf("2. Report a found item\n");
        printf("3. Search items\n");
        printf("4. Smart match suggestions\n");
        printf("5. Claim a found item\n");
        printf("6. Display report\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Restart the program.\n");
            return 1;
        }
        switch (choice) {
            case 1: reportLostItem(); break;
            case 2: reportFoundItem(); break;
            case 3: searchItem(); break;
            case 4: matchItems(); break;
            case 5: claimItem(); break;
            case 6: displayReports(); break;
            case 0: printf("Thank you for using the system.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    return 0;
}
