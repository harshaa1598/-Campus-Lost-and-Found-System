#include <stdio.h>
#include <string.h>
#include "common.h"

void searchItem(void) {
    Item items[MAX_ITEMS];
    int count = loadItems(items), found = 0;
    char key[50];
    printf("\nSearch by item name or category: ");
    scanf("%49s", key);
    for (register int i = 0; i < count; i++) {
        if (strstr(items[i].name, key) || strstr(items[i].category, key)) {
            printf("ID:%d | %s | %s | %s | %s\n",
                items[i].id, items[i].name, items[i].category,
                items[i].location, items[i].status);
            found = 1;
        }
    }
    if (!found) printf("No matching item found.\n");
    totalOperations++;
}

void matchItems(void) {
    Item items[MAX_ITEMS];
    int count = loadItems(items), matches = 0;
    printf("\n--- SMART MATCH SUGGESTIONS ---\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].status, "LOST") == 0) {
            for (int j = 0; j < count; j++) {
                if (strcmp(items[j].status, "FOUND") == 0 &&
                    strcmp(items[i].category, items[j].category) == 0 &&
                    strcmp(items[i].location, items[j].location) == 0) {
                    printf("Possible match: Lost ID %d (%s) <-> Found ID %d (%s)\n",
                        items[i].id, items[i].name, items[j].id, items[j].name);
                    matches++;
                }
            }
        }
    }
    if (!matches) printf("No possible matches yet.\n");
    totalOperations++;
}
