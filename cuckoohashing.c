#include <stdio.h>
#include <stdlib.h>

#define SIZE 11
#define MAX_LOOP 20

int table1[SIZE];
int table2[SIZE];

int hash1(int key)
{
    return key % SIZE;
}

int hash2(int key)
{
    return (key / SIZE) % SIZE;
}

void initialize()
{
    for (int i = 0; i < SIZE; i++)
    {
        table1[i] = -1;
        table2[i] = -1;
    }
}

void insert(int key)
{
    int pos, temp;

    for (int i = 0; i < MAX_LOOP; i++)
    {
        pos = hash1(key);

        if (table1[pos] == -1)
        {
            table1[pos] = key;
            printf("%d inserted successfully.\n", key);
            return;
        }

        temp = table1[pos];
        table1[pos] = key;
        key = temp;

        pos = hash2(key);

        if (table2[pos] == -1)
        {
            table2[pos] = key;
            printf("Key inserted successfully.\n");
            return;
        }

        temp = table2[pos];
        table2[pos] = key;
        key = temp;
    }

    printf("Insertion failed! Rehashing required.\n");
}

void search(int key)
{
    if (table1[hash1(key)] == key ||
        table2[hash2(key)] == key)
    {
        printf("%d found in hash table.\n", key);
    }
    else
    {
        printf("%d not found.\n", key);
    }
}

void display()
{
    printf("\nHash Table 1:\n");
    for (int i = 0; i < SIZE; i++)
    {
        printf("%d : %d\n", i, table1[i]);
    }

    printf("\nHash Table 2:\n");
    for (int i = 0; i < SIZE; i++)
    {
        printf("%d : %d\n", i, table2[i]);
    }
}

int main()
{
    int choice, key;

    initialize();

    while (1)
    {
        printf("\n--- CUCKOO HASHING ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                insert(key);
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
