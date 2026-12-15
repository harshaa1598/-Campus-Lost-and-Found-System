#ifndef COMMON_H
#define COMMON_H

#define MAX_ITEMS 200
#define DATA_FILE "items.txt"

typedef union {
    long long mobile;
    char email[50];
} Contact;

typedef struct {
    int id;
    char name[50];
    char category[30];
    char location[50];
    char status[12];       /* LOST, FOUND, CLAIMED */
    char reporter[50];
    char contactType;      /* M = mobile, E = email */
    Contact contact;
} Item;

extern int totalOperations;

void reportLostItem(void);
void reportFoundItem(void);
void searchItem(void);
void matchItems(void);
void claimItem(void);
void displayReports(void);
int loadItems(Item items[]);
void saveItem(const Item *item);
void saveAllItems(const Item items[], int count);

#endif
