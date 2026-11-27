#include <stdio.h>
#include <string.h>

struct Item
{
    int id;
    char name[50];
    float price;
    float discount;
    char aisle[30];
    char rack[30];
};

void addItem();
void viewItems();
void searchItem();
void findLocation();
void generateBill();
void viewHistory();
void grandTotal();

int main()
{
    int choice;

    do
    {
        printf("\n===== SUPERMARKET BILLING SYSTEM =====\n");
        printf("1. Add New Item\n");
        printf("2. View Items\n");
        printf("3. Search Item\n");
        printf("4. Find Item Location\n");
        printf("5. Generate Bill\n");
        printf("6. View Bill History\n");
        printf("7. View Grand Total Sales\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addItem(); break;
            case 2: viewItems(); break;
            case 3: searchItem(); break;
            case 4: findLocation(); break;
            case 5: generateBill(); break;
            case 6: viewHistory(); break;
            case 7: grandTotal(); break;
            case 8: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while(choice != 8);

    return 0;
}

// ADD NEW ITEM
void addItem()
{
    struct Item a;
    FILE *fp, *lp;

    fp = fopen("items.txt", "a");
    lp = fopen("item_locations.txt", "a");

    if(fp == NULL || lp == NULL)
    {
        printf("File opening error!\n");

        if(fp != NULL)
            fclose(fp);

        if(lp != NULL)
            fclose(lp);

        return;
    }

    printf("Enter Item ID: ");
    scanf("%d", &a.id);

    printf("Enter Item Name: ");
    scanf(" %49[^\n]", a.name);

    printf("Enter Price: ");
    scanf("%f", &a.price);

    printf("Enter Discount Percentage: ");
    scanf("%f", &a.discount);

    printf("Enter Aisle Number: ");
    scanf("%29s", a.aisle);

    printf("Enter Rack Number: ");
    scanf("%29s", a.rack);

    fprintf(fp, "%d|%s|%.2f|%.2f|%s|%s\n",
            a.id, a.name, a.price,
            a.discount, a.aisle, a.rack);

    fprintf(lp, "%d|%s|%s|%s\n",
            a.id, a.name, a.aisle, a.rack);

    fclose(fp);
    fclose(lp);

    printf("Item added successfully!\n");
}

// VIEW ALL ITEMS
void viewItems()
{
    struct Item a;
    FILE *fp;

    fp = fopen("items.txt", "r");

    if(fp == NULL)
    {
        printf("No items available!\n");
        return;
    }

    printf("\nID\tName\t\tPrice\tDiscount\n");

    while(fscanf(fp, "%d|%49[^|]|%f|%f|%29[^|]|%29[^\n]\n",
          &a.id, a.name, &a.price, &a.discount,
          a.aisle, a.rack) == 6)
    {
        printf("%d\t%-15s %.2f\t%.2f%%\n",
               a.id, a.name, a.price, a.discount);
    }

    fclose(fp);
}

// SEARCH ITEM
void searchItem()
{
    struct Item a;
    FILE *fp;
    int id, found = 0;

    fp = fopen("items.txt", "r");

    if(fp == NULL)
    {
        printf("No items available!\n");
        return;
    }

    printf("Enter Item ID to search: ");
    scanf("%d", &id);

    while(fscanf(fp, "%d|%49[^|]|%f|%f|%29[^|]|%29[^\n]\n",
          &a.id, a.name, &a.price, &a.discount,
          a.aisle, a.rack) == 6)
    {
        if(a.id == id)
        {
            printf("\nItem Found!\n");
            printf("Name: %s\n", a.name);
            printf("Price: %.2f\n", a.price);
            printf("Discount: %.2f%%\n", a.discount);

            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("Item not found!\n");

    fclose(fp);
}

// FIND ITEM LOCATION
void findLocation()
{
    int id, itemID, found = 0;
    char name[50], aisle[30], rack[30];

    FILE *fp = fopen("item_locations.txt", "r");

    if(fp == NULL)
    {
        printf("Location file not found!\n");
        return;
    }

    printf("Enter Item ID: ");
    scanf("%d", &id);

    while(fscanf(fp, "%d|%49[^|]|%29[^|]|%29[^\n]\n",
          &itemID, name, aisle, rack) == 4)
    {
        if(itemID == id)
        {
            printf("\nItem: %s\n", name);
            printf("Aisle: %s\n", aisle);
            printf("Rack: %s\n", rack);

            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("Location not found!\n");

    fclose(fp);
}

// GENERATE BILL
void generateBill()
{
    struct Item a;

    FILE *fp, *history, *sales;

    int id, quantity, found;
    float total = 0, discount, finalAmount;
    char more;

    fp = fopen("items.txt", "r");
    history = fopen("bill_history.txt", "a");

    if(fp == NULL || history == NULL)
    {
        printf("File opening error!\n");

        if(fp != NULL)
            fclose(fp);

        if(history != NULL)
            fclose(history);

        return;
    }

    sales = fopen("total_sales.txt", "a");

    if(sales == NULL)
    {
        printf("File opening error!\n");
        fclose(fp);
        fclose(history);
        return;
    }

    fprintf(history, "\n----- NEW BILL -----\n");

    printf("\n===== CUSTOMER BILL =====\n");

    do
    {
        printf("\nEnter Item ID: ");
        scanf("%d", &id);

        rewind(fp);
        found = 0;

        while(fscanf(fp, "%d|%49[^|]|%f|%f|%29[^|]|%29[^\n]\n",
              &a.id, a.name, &a.price, &a.discount,
              a.aisle, a.rack) == 6)
        {
            if(a.id == id)
            {
                found = 1;
                break;
            }
        }

        if(found)
        {
            printf("Item: %s\n", a.name);

            printf("Enter Quantity: ");
            scanf("%d", &quantity);

            if(quantity <= 0)
            {
                printf("Invalid quantity!\n");
                continue;
            }

            discount = (a.price * quantity * a.discount) / 100;

            finalAmount = (a.price * quantity) - discount;

            printf("Original Price: %.2f\n", a.price * quantity);
            printf("Discount: %.2f\n", discount);
            printf("Final Price: %.2f\n", finalAmount);

            total += finalAmount;

            fprintf(history, "%s x %d = %.2f\n",
                    a.name, quantity, finalAmount);
        }
        else
        {
            printf("Item not found!\n");
        }

        printf("\nAdd another item? (y/n): ");
        scanf(" %c", &more);

    } while(more == 'y' || more == 'Y');

    printf("\nTotal Bill Amount: %.2f\n", total);

    fprintf(history, "Total Bill: %.2f\n", total);

    // SAVE BILL TOTAL
    fprintf(sales, "%.2f\n", total);

    fclose(fp);
    fclose(history);
    fclose(sales);

    printf("Bill saved successfully!\n");
}

// VIEW BILL HISTORY
void viewHistory()
{
    FILE *fp;
    char ch;

    fp = fopen("bill_history.txt", "r");

    if(fp == NULL)
    {
        printf("No bill history available!\n");
        return;
    }

    printf("\n===== BILL HISTORY =====\n");

    while((ch = fgetc(fp)) != EOF)
        putchar(ch);

    fclose(fp);
}

// VIEW GRAND TOTAL SALES
void grandTotal()
{
    FILE *fp;
    float amount, sum = 0;
    int count = 0;

    fp = fopen("total_sales.txt", "r");

    if(fp == NULL)
    {
        printf("No sales available!\n");
        return;
    }

    printf("\n===== TOTAL SALES =====\n");

    while(fscanf(fp, "%f", &amount) == 1)
    {
        sum = sum + amount;
        count++;

        printf("Bill %d: %.2f\n", count, amount);
    }

    if(count == 0)
        printf("No bills generated yet!\n");
    else
        printf("\nGrand Total: Rs. %.2f\n", sum);

    fclose(fp);
}
