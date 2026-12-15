#include <stdio.h>
#include <string.h>
#include "common.h"

static int lostReports = 0; /* Retains its value between calls in this module. */

static void addItemWithStatus(const char *status) {
    Item item;
    Item *p = &item; /* Pointer used to access and modify structure members. */
    auto int localId = 1001;
    Item existing[MAX_ITEMS];
    int count = loadItems(existing);
    if (count >= MAX_ITEMS) {
        printf("Storage is full.\n");
        return;
    }
    for (register int i = 0; i < count; i++) {
        if (existing[i].id >= localId) localId = existing[i].id + 1;
    }

    p->id = localId;
    strcpy(p->status, status);
    printf("Item name (use_underscores_instead_of_spaces): ");
    scanf("%49s", p->name);
    printf("Category (IDcard/Book/Keys/Bag/Other): ");
    scanf("%29s", p->category);
    printf("Location (use_underscores): ");
    scanf("%49s", p->location);
    printf("Your name (no spaces): ");
    scanf("%49s", p->reporter);
    printf("Contact type (M=mobile, E=email): ");
    scanf(" %c", &p->contactType);
    if (p->contactType == 'M') {
        printf("Mobile number: ");
        scanf("%lld", &p->contact.mobile);
    } else {
        p->contactType = 'E';
        printf("Email (no spaces): ");
        scanf("%49s", p->contact.email);
    }
    saveItem(p);
    totalOperations++;
    if (strcmp(status, "LOST") == 0) lostReports++;
    printf("%s report saved. Item ID: %d\n", status, p->id);
}

void reportLostItem(void) {
    printf("\n--- REPORT A LOST ITEM ---\n");
    addItemWithStatus("LOST");
}
