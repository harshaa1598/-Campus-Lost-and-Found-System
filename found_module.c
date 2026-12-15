#include <stdio.h>
#include "common.h"

void reportFoundItem(void) {
    Item item;
    Item *p = &item;
    Item existing[MAX_ITEMS];
    int count = loadItems(existing);
    if (count >= MAX_ITEMS) {
        printf("Storage is full.\n");
        return;
    }

    p->id = 1001;
    for (int i = 0; i < count; i++)
        if (existing[i].id >= p->id) p->id = existing[i].id + 1;

    printf("\n--- REPORT A FOUND ITEM ---\n");
    printf("Item name (use_underscores): ");
    scanf("%49s", p->name);
    printf("Category: ");
    scanf("%29s", p->category);
    printf("Found location (use_underscores): ");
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
    snprintf(p->status, sizeof(p->status), "FOUND");
    saveItem(p);
    totalOperations++;
    printf("Found item saved. Item ID: %d\n", p->id);
}
