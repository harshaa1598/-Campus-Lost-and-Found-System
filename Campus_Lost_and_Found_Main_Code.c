/*
 * CAMPUS LOST & FOUND MANAGEMENT SYSTEM
 * C Programming Mini Project
 *
 * Features:
 * 1. Report lost items
 * 2. Report found items
 * 3. Search items
 * 4. Suggest possible lost/found matches
 * 5. Mark a found item as claimed
 * 6. Display item reports
 *
 * C concepts: arrays, strings, functions, pointers, structures,
 * union, file handling, auto, register, static and extern.
 */

#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 200
#define DATA_FILE "items.txt"

/* Union: stores either a mobile number OR an email address. */
union Contact {
    long long mobile;
    char email[50];
};

/* Structure: stores all details about one item. */
struct Item {
    int id;
    char name[50];
    char category[30];
    char location[50];
    char status[12];
    char reporter[50];
    char contactType;
    union Contact contact;
};

/* extern declaration; shared variable is defined below. */
extern int totalOperations;
int totalOperations = 0;

/* Function declarations */
int loadItems(struct Item items[]);
void saveItem(struct Item *item);
void saveAllItems(struct Item items[], int count);
void addItem(char status[]);
void reportLostItem(void);
void reportFoundItem(void);
void searchItem(void);
void matchItems(void);
void claimItem(void);
void displayReports(void);

/* Read saved records from the file into an array. */
int loadItems(struct Item items[]) {
    FILE *fp;
    int count = 0;

    fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    while (count < MAX_ITEMS) {
        struct Item *p = &items[count];

        if (fscanf(fp, "%d|%49[^|]|%29[^|]|%49[^|]|%11[^|]|%49[^|]|%c|",
                   &p->id, p->name, p->category, p->location,
                   p->status, p->reporter, &p->contactType) != 7) {
            break;
        }

        if (p->contactType == 'M') {
            if (fscanf(fp, "%lld\n", &p->contact.mobile) != 1) {
                break;
            }
        } else {
            if (fscanf(fp, "%49s\n", p->contact.email) != 1) {
                break;
            }
        }
        count++;
    }

    fclose(fp);
    return count;
}

/* Append one item record to the file. */
void saveItem(struct Item *item) {
    FILE *fp = fopen(DATA_FILE, "a");

    if (fp == NULL) {
        printf("Error: Unable to open data file.\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%s|%s|%c|",
            item->id, item->name, item->category,
            item->location, item->status, item->reporter,
            item->contactType);

    if (item->contactType == 'M') {
        fprintf(fp, "%lld\n", item->contact.mobile);
    } else {
        fprintf(fp, "%s\n", item->contact.email);
    }

    fclose(fp);
}

/* Rewrite all records after a claim status is changed. */
void saveAllItems(struct Item items[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("Error: Unable to update data file.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%s|%c|",
                items[i].id, items[i].name, items[i].category,
                items[i].location, items[i].status,
                items[i].reporter, items[i].contactType);

        if (items[i].contactType == 'M') {
            fprintf(fp, "%lld\n", items[i].contact.mobile);
        } else {
            fprintf(fp, "%s\n", items[i].contact.email);
        }
    }

    fclose(fp);
}

/* Common function to register either a lost or found item. */
void addItem(char status[]) {
    struct Item item;
    struct Item existing[MAX_ITEMS];
    struct Item *p = &item;
    int count;

    auto int nextID = 1001;
    count = loadItems(existing);

    if (count >= MAX_ITEMS) {
        printf("Item storage is full.\n");
        return;
    }

    for (register int j = 0; j < count; j++) {
        if (existing[j].id >= nextID) {
            nextID = existing[j].id + 1;
        }
    }

    p->id = nextID;
    strcpy(p->status, status);

    printf("Enter item name (use_underscores_for_spaces): ");
    scanf("%49s", p->name);

    printf("Enter category (IDcard/Book/Keys/Bag/Bottle/Other): ");
    scanf("%29s", p->category);

    printf("Enter campus location (use_underscores): ");
    scanf("%49s", p->location);

    printf("Enter your name (no spaces): ");
    scanf("%49s", p->reporter);

    printf("Contact type (M = Mobile, E = Email): ");
    scanf(" %c", &p->contactType);

    if (p->contactType == 'M' || p->contactType == 'm') {
        p->contactType = 'M';
        printf("Enter mobile number: ");
        scanf("%lld", &p->contact.mobile);
    } else {
        p->contactType = 'E';
        printf("Enter email address (no spaces): ");
        scanf("%49s", p->contact.email);
    }

    saveItem(p);
    totalOperations++;

    printf("\n%s item report saved successfully!\n", status);
    printf("Your Item ID is: %d\n", p->id);
}

void reportLostItem(void) {
    printf("\n--- REPORT A LOST ITEM ---\n");
    addItem("LOST");
}

void reportFoundItem(void) {
    printf("\n--- REPORT A FOUND ITEM ---\n");
    addItem("FOUND");
}

/* Search records using item name or category. */
void searchItem(void) {
    struct Item items[MAX_ITEMS];
    int count = loadItems(items);
    int found = 0;
    char keyword[50];

    printf("\nEnter item name or category to search: ");
    scanf("%49s", keyword);

    for (register int i = 0; i < count; i++) {
        if (strstr(items[i].name, keyword) != NULL ||
            strstr(items[i].category, keyword) != NULL) {
            printf("\nID: %d\nName: %s\nCategory: %s\nLocation: %s\nStatus: %s\n",
                   items[i].id, items[i].name, items[i].category,
                   items[i].location, items[i].status);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching item found.\n");
    }

    totalOperations++;
}

/* Unique feature: suggest matches by category and location. */
void matchItems(void) {
    struct Item items[MAX_ITEMS];
    int count = loadItems(items);
    int matches = 0;
    int i, j;

    printf("\n--- SMART MATCH SUGGESTIONS ---\n");

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].status, "LOST") == 0) {
            for (j = 0; j < count; j++) {
                if (strcmp(items[j].status, "FOUND") == 0 &&
                    strcmp(items[i].category, items[j].category) == 0 &&
                    strcmp(items[i].location, items[j].location) == 0) {
                    printf("Possible match: Lost Item ID %d (%s) "
                           "and Found Item ID %d (%s)\n",
                           items[i].id, items[i].name,
                           items[j].id, items[j].name);
                    matches++;
                }
            }
        }
    }

    if (matches == 0) {
        printf("No possible matches found yet.\n");
    }

    totalOperations++;
}

/* Mark a found item as claimed. */
void claimItem(void) {
    struct Item items[MAX_ITEMS];
    int count = loadItems(items);
    int id, found = 0;
    int i;

    printf("\nEnter the Item ID to claim: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (items[i].id == id &&
            strcmp(items[i].status, "FOUND") == 0) {
            strcpy(items[i].status, "CLAIMED");
            found = 1;
            break;
        }
    }

    if (found) {
        saveAllItems(items, count);
        printf("Item status updated to CLAIMED.\n");
        printf("Please verify ownership before handing over the item.\n");
        totalOperations++;
    } else {
        printf("Found item ID not available.\n");
    }
}

/* Display all records and a summary. */
void displayReports(void) {
    struct Item items[MAX_ITEMS];
    int count = loadItems(items);
    int lost = 0, found = 0, claimed = 0;
    int i;

    /* static variable retains its value between function calls. */
    static int reportViews = 0;
    reportViews++;

    printf("\n========== CAMPUS ITEM REPORT ==========\n");

    for (i = 0; i < count; i++) {
        printf("\nID: %d | Name: %s | Category: %s | Location: %s | Status: %s\n",
               items[i].id, items[i].name, items[i].category,
               items[i].location, items[i].status);

        if (strcmp(items[i].status, "LOST") == 0) {
            lost++;
        } else if (strcmp(items[i].status, "FOUND") == 0) {
            found++;
        } else if (strcmp(items[i].status, "CLAIMED") == 0) {
            claimed++;
        }
    }

    printf("\nTotal records: %d\n", count);
    printf("Lost items: %d\n", lost);
    printf("Found items: %d\n", found);
    printf("Claimed items: %d\n", claimed);
    printf("Report views in this run: %d\n", reportViews);
    printf("Operations performed: %d\n", totalOperations);
}

/* Main function: controls the complete application. */
int main(void) {
    int choice;

    do {
        printf("\n============================================\n");
        printf("     CAMPUS LOST & FOUND MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf("1. Report a Lost Item\n");
        printf("2. Report a Found Item\n");
        printf("3. Search Items\n");
        printf("4. Smart Match Suggestions\n");
        printf("5. Claim a Found Item\n");
        printf("6. Display Item Reports\n");
        printf("0. Exit\n");
        printf("--------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please restart the program.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                reportLostItem();
                break;
            case 2:
                reportFoundItem();
                break;
            case 3:
                searchItem();
                break;
            case 4:
                matchItems();
                break;
            case 5:
                claimItem();
                break;
            case 6:
                displayReports();
                break;
            case 0:
                printf("Thank you for using Campus Lost & Found System!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
