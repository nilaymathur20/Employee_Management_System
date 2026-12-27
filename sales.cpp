/* Canteen Management System - Module 4: Daily Sales Report */
#include <stdio.h>
#include <string.h>
#include <time.h>

#define FILE_NAME "sales.txt"
#define MAX_ITEMS 100
#define MAX_BILL_ITEMS 20

struct Item {
    char name[50];
    int qty;
    float price;    /* ek item ka price */
};

struct Total {
    char name[50];
    int qty;
    float amount;
};

void todayDate(char date[11]) {
    time_t now = time(NULL);
    strftime(date, 11, "%d-%m-%Y", localtime(&now));
}

int nextBillNo(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    char date[11], name[50];
    int bill, qty, last = 0;
    float amount, disc;
    if (fp == NULL)
        return 1;
    while (fscanf(fp, " %10[^|]|%d|%49[^|]|%d|%f|%f",
                  date, &bill, name, &qty, &amount, &disc) == 6)
        if (bill > last)
            last = bill;
    fclose(fp);
    return last + 1;
}

/* Module 3 me bill banne ke baad ise ek baar call karein.
   discount = poore bill ka discount, rupees me */
int saveBill(const struct Item items[], int count, float discount) {
    char date[11];
    float gross = 0, amount;
    int i, bill = nextBillNo();
    FILE *fp;

    for (i = 0; i < count; i++)
        gross += items[i].qty * items[i].price;
    if (gross <= 0 || discount < 0 || discount > gross)
        return 0;

    fp = fopen(FILE_NAME, "a");
    if (fp == NULL)
        return 0;
    todayDate(date);
    for (i = 0; i < count; i++) {
        amount = items[i].qty * items[i].price;
        fprintf(fp, "%s|%d|%s|%d|%.4f|%.4f\n", date, bill, items[i].name,
                items[i].qty, amount, discount * amount / gross);
    }
    fclose(fp);
    return bill;
}

void printReport(FILE *out, const char *date, const struct Total t[], int count,
                 int bills, int totalQty, float gross, float discount, int best) {
    int i;
    fprintf(out, "\n========= DAILY SALES REPORT =========\n");
    fprintf(out, "Date: %s\n", date);
    fprintf(out, "--------------------------------------\n");
    fprintf(out, "%-20s %6s %10s\n", "Item", "Qty", "Amount");
    fprintf(out, "--------------------------------------\n");
    for (i = 0; i < count; i++)
        fprintf(out, "%-20s %6d %10.2f\n", t[i].name, t[i].qty, t[i].amount);
    fprintf(out, "--------------------------------------\n");
    fprintf(out, "Total Bills    : %d\n", bills);
    fprintf(out, "Items Sold     : %d\n", totalQty);
    fprintf(out, "Gross Sale     : Rs. %.2f\n", gross);
    fprintf(out, "Total Discount : Rs. %.2f\n", discount);
    fprintf(out, "Net Sale       : Rs. %.2f\n", gross - discount);
    fprintf(out, "Average Bill   : Rs. %.2f\n", (gross - discount) / bills);
    fprintf(out, "Best Seller    : %s\n", t[best].name);
    fprintf(out, "======================================\n");
}

void salesReport(const char *wanted) {
    struct Total t[MAX_ITEMS];
    char date[11], name[50], fileName[32];
    int bill, qty, i, count = 0, bills = 0, lastBill = 0, totalQty = 0, best = 0;
    float amount, disc, gross = 0, discount = 0;
    FILE *fp = fopen(FILE_NAME, "r"), *out;

    if (fp == NULL) {
        printf("\nAbhi tak koi sale save nahi hui.\n");
        return;
    }
    while (fscanf(fp, " %10[^|]|%d|%49[^|]|%d|%f|%f",
                  date, &bill, name, &qty, &amount, &disc) == 6) {
        if (strcmp(date, wanted) != 0)
            continue;
        for (i = 0; i < count; i++)
            if (strcmp(t[i].name, name) == 0)
                break;
        if (i == count) {
            if (count == MAX_ITEMS)
                continue;
            strcpy(t[count].name, name);
            t[count].qty = 0;
            t[count].amount = 0;
            count++;
        }
        t[i].qty += qty;
        t[i].amount += amount;
        totalQty += qty;
        gross += amount;
        discount += disc;
        if (bill != lastBill) {     /* ek bill ki lines saath me hoti hain */
            bills++;
            lastBill = bill;
        }
    }
    fclose(fp);

    if (count == 0) {
        printf("\n%s ki koi sale nahi mili.\n", wanted);
        return;
    }
    for (i = 1; i < count; i++)
        if (t[i].qty > t[best].qty)
            best = i;

    printReport(stdout, wanted, t, count, bills, totalQty, gross, discount, best);

    snprintf(fileName, sizeof fileName, "report_%s.txt", wanted);
    out = fopen(fileName, "w");
    if (out != NULL) {
        printReport(out, wanted, t, count, bills, totalQty, gross, discount, best);
        fclose(out);
        printf("Report save ho gayi: %s\n", fileName);
    }
}

/* Test ke liye: naya bill haath se daalein */
void addBill(void) {
    struct Item items[MAX_BILL_ITEMS];
    int count = 0, bill;
    float discount;

    while (count < MAX_BILL_ITEMS) {
        printf("Item name (khatam karne ke liye 0): ");
        if (scanf(" %49[^\n]", items[count].name) != 1 ||
            strcmp(items[count].name, "0") == 0)
            break;
        printf("Quantity: ");
        if (scanf("%d", &items[count].qty) != 1 || items[count].qty <= 0)
            break;
        printf("Price (ek item): ");
        if (scanf("%f", &items[count].price) != 1 || items[count].price <= 0)
            break;
        count++;
    }
    if (count == 0)
        return;
    printf("Discount (Rs): ");
    if (scanf("%f", &discount) != 1)
        return;
    bill = saveBill(items, count, discount);
    if (bill)
        printf("Bill no. %d save ho gaya.\n", bill);
    else
        printf("Bill save nahi hua, discount check karein.\n");
}

int main(void) {
    int choice;
    char date[11];

    do {
        printf("\n1. Bill add karein\n2. Aaj ki report\n"
               "3. Kisi date ki report\n4. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        if (choice == 1) {
            addBill();
        } else if (choice == 2) {
            todayDate(date);
            salesReport(date);
        } else if (choice == 3) {
            printf("Date (DD-MM-YYYY): ");
            if (scanf("%10s", date) == 1)
                salesReport(date);
        }
    } while (choice != 4);
    return 0;
}