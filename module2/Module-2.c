#include <stdio.h>

struct Employee {
    int id;
    char name[50];
};

// Binary search requires employees sorted by ascending ID.
int binarySearch(const struct Employee employees[], int count, int id) {
    int low = 0, high = count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (employees[mid].id == id)
            return mid;
        if (employees[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main(void) {
    const struct Employee employees[] = {
        {101, "Asha"}, {105, "Ravi"}, {112, "Neha"},
        {120, "Arjun"}, {135, "Meera"}
    };
    int count = sizeof employees / sizeof employees[0];
    int id;
    printf("Employee IDs:");
    for (int i = 0; i < count; i++)
        printf(" %d", employees[i].id);

    printf("\nEnter employee ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID. Enter a number.\n");
        return 1;
    }

    int index = binarySearch(employees, count, id);
    if (index == -1)
        printf("Employee not found.\n");
    else
        printf("Employee found: %s (ID %d)\n", employees[index].name, id);
    return 0;
}
