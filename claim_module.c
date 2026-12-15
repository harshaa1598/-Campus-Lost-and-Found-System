#include <stdio.h>
#include <string.h>
#include "common.h"

void claimItem(void) {
    Item items[MAX_ITEMS];
    int count = loadItems(items), id, found = 0;
    printf("\nEnter the ID of the found item to claim: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (items[i].id == id && strcmp(items[i].status, "FOUND") == 0) {
            strcpy(items[i].status, "CLAIMED");
            found = 1;
            break;
        }
    }
    if (found) {
        saveAllItems(items, count);
        printf("Claim status updated. Please verify ownership with the finder.\n");
        totalOperations++;
    } else {
        printf("Found item ID not available.\n");
    }
}

void displayReports(void) {
    Item items[MAX_ITEMS];
    int count = loadItems(items);
    int lost = 0, found = 0, claimed = 0;
    printf("\n--- CAMPUS ITEM REPORT ---\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].status, "LOST") == 0) lost++;
        else if (strcmp(items[i].status, "FOUND") == 0) found++;
        else if (strcmp(items[i].status, "CLAIMED") == 0) claimed++;
        printf("%d | %-18s | %-10s | %s\n",
            items[i].id, items[i].name, items[i].status, items[i].location);
    }
    printf("\nTotal records: %d | Lost: %d | Found: %d | Claimed: %d\n",
        count, lost, found, claimed);
    printf("Operations performed this session: %d\n", totalOperations);
}
