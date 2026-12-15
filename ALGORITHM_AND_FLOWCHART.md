# Algorithm

1. Start the program.
2. Display the main menu.
3. Read the user's choice.
4. If choice is 1, collect lost-item details and append them to the data file.
5. If choice is 2, collect found-item details and append them to the data file.
6. If choice is 3, search stored records by item name or category.
7. If choice is 4, compare lost and found records by category and location and display possible matches.
8. If choice is 5, find the selected found-item ID and change its status to CLAIMED.
9. If choice is 6, display all records and summary counts.
10. If choice is 0, exit; otherwise return to the menu.

## Flowchart (Mermaid)
```mermaid
flowchart TD
    A([Start]) --> B[Display main menu]
    B --> C{Read choice}
    C -->|1| D[Report lost item]
    C -->|2| E[Report found item]
    C -->|3| F[Search records]
    C -->|4| G[Find possible matches]
    C -->|5| H[Update claim status]
    C -->|6| I[Display report]
    D --> J[Save or update items.txt]
    E --> J
    F --> B
    G --> B
    H --> J
    I --> B
    J --> K{Choice is 0?}
    K -->|No| B
    K -->|Yes| L([End])
```
