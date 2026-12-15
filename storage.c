#include <stdio.h>
#include <string.h>
#include "common.h"

int loadItems(Item items[]) {
    FILE *fp = fopen(DATA_FILE, "r");
    int count = 0;
    if (fp == NULL) return 0;

    while (count < MAX_ITEMS) {
        Item *p = &items[count];
        int matched = fscanf(fp, "%d|%49[^|]|%29[^|]|%49[^|]|%11[^|]|%49[^|]|%c|",
            &p->id, p->name, p->category, p->location,
            p->status, p->reporter, &p->contactType);
        if (matched != 7) break;

        if (p->contactType == 'M') {
            if (fscanf(fp, "%lld\n", &p->contact.mobile) != 1) break;
        } else {
            if (fscanf(fp, "%49s\n", p->contact.email) != 1) break;
        }
        count++;
    }
    fclose(fp);
    return count;
}

void saveItem(const Item *item) {
    FILE *fp = fopen(DATA_FILE, "a");
    if (fp == NULL) {
        printf("Unable to open data file.\n");
        return;
    }
    fprintf(fp, "%d|%s|%s|%s|%s|%s|%c|",
        item->id, item->name, item->category, item->location,
        item->status, item->reporter, item->contactType);
    if (item->contactType == 'M')
        fprintf(fp, "%lld\n", item->contact.mobile);
    else
        fprintf(fp, "%s\n", item->contact.email);
    fclose(fp);
}

void saveAllItems(const Item items[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Unable to update data file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%s|%c|",
            items[i].id, items[i].name, items[i].category,
            items[i].location, items[i].status, items[i].reporter,
            items[i].contactType);
        if (items[i].contactType == 'M')
            fprintf(fp, "%lld\n", items[i].contact.mobile);
        else
            fprintf(fp, "%s\n", items[i].contact.email);
    }
    fclose(fp);
}
