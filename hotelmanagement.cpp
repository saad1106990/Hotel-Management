#include <stdio.h>
#include <string.h>
#define ROOMS 20

#define MAX_CUSTOMERS 100

typedef struct {
    int id;
    char name[80];
    char phone[25];
} Customer;

static Customer customers[MAX_CUSTOMERS];
static int customerCount = 0;
static int nextId = 1001;

static void readText(char *text, int size) {
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }
    text[strcspn(text, "\n")] = '\0';
}

static int readInt(void) {
    int num;
    if (scanf("%d", &num) != 1) {
        num = -1;
    }
    while (getchar() != '\n'); 
    return num;
}

static void addCustomer(void) {
    Customer c;

    if (customerCount >= MAX_CUSTOMERS) {
        printf("Storage is full.\n");
        return;
    }

    printf("\nEnter name: ");
    readText(c.name, sizeof(c.name));
    if (c.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter phone: ");
    readText(c.phone, sizeof(c.phone));
    if (c.phone[0] == '\0') {
        printf("Phone cannot be empty.\n");
        return;
    }

    c.id = nextId++;
    customers[customerCount++] = c;
    printf("Customer added! ID: %d\n", c.id);
}

static void displayCustomers(void) {
    printf("\n--- All Customers ---\n");
    if (customerCount == 0) {
        printf("No customers found.\n");
        return;
    }

    for (int i = 0; i < customerCount; i++) {
        printf("ID: %d | Name: %s | Phone: %s\n",
               customers[i].id, customers[i].name, customers[i].phone);
    }
}

static void searchCustomer(void) {
    printf("\nEnter customer ID: ");
    int id = readInt();

    for (int i = 0; i < customerCount; i++) {
        if (customers[i].id == id) {
            printf("Found -> ID: %d | Name: %s | Phone: %s\n",
                   customers[i].id, customers[i].name, customers[i].phone);
            return;
        }
    }
    printf("Customer not found.\n");
}



char customerName[ROOMS][50];
int booked[ROOMS] = {0};
int checkedIn[ROOMS] = {0};

void bookRoom() {
    int room;

    printf("\nEnter Room Number (1-20): ");
    scanf("%d", &room);

    if (room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
    }
    else if (booked[room - 1] == 1) {
        printf("Room is already booked!\n");
    }
    else {
        printf("Enter Customer Name: ");
        scanf(" %49[^\n]", customerName[room - 1]);

        booked[room - 1] = 1;

        printf("\nBooking Successful!\n");
    }
}

void checkIn() {
    int room;

    printf("\nEnter Room Number (1-20): ");
    scanf("%d", &room);

    if (room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
    }
    else if (booked[room - 1] == 0) {
        printf("Room has not been booked!\n");
    }
    else if (checkedIn[room - 1] == 1) {
        printf("Guest is already checked in!\n");
    }
    else {
        checkedIn[room - 1] = 1;

        printf("\nCheck-In Successful!\n");
        printf("Welcome %s!\n", customerName[room - 1]);
        printf("Room Number: %d\n", room);
    }
}

void checkOut() {
    int room;

    printf("\nEnter Room Number (1-20): ");
    scanf("%d", &room);

    if (room < 1 || room > ROOMS) {
        printf("Invalid Room Number!\n");
    }
    else if (checkedIn[room - 1] == 0) {
        printf("No guest is checked in!\n");
    }
    else {
        printf("\nGuest Name: %s\n", customerName[room - 1]);
        printf("Check-Out Successful!\n");
        printf("Thank you for staying with us!\n");

        checkedIn[room - 1] = 0;
        booked[room - 1] = 0;

        printf("Room is now available again!\n");
    }
}

void roomStatus() {
    int i;

    printf("\n----- ROOM STATUS -----\n");

    for (i = 0; i < ROOMS; i++) {
        printf("Room %d: ", i + 1);

        if (booked[i] == 0) {
            printf("Available\n");
        }
        else if (checkedIn[i] == 1) {
            printf("Occupied\n");
        }
        else {
            printf("Booked\n");
        }
    }
}

	void generateBill()
{
    int customerID, roomNumber, nights;
    int choice;
    char customerName[50];
    char phone[20];
    char vip;
    char category[20];

    float price, total, discount = 0, finalAmount;

    printf("\n====================================\n");
    printf("          HOTEL BILLING SYSTEM\n");
    printf("====================================\n");

    

    printf("\nEnter Customer ID: ");
    scanf("%d", &customerID);

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", customerName);

    printf("Enter Phone Number: ");
    scanf("%19s", phone);

    

    printf("\nEnter Room Number (1-20): ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > 20)
    {
        printf("\nInvalid Room Number!\n");
        return;
    }

    printf("Enter Number of Nights: ");
    scanf("%d", &nights);

    if (nights <= 0)
    {
        printf("\nInvalid Number of Nights!\n");
        return;
    }

    

    if (roomNumber >= 1 && roomNumber <= 10)
    {
        price = 100;
        sprintf(category, "Standard");
    }
    else if (roomNumber >= 11 && roomNumber <= 15)
    {
        price = 150;
        sprintf(category, "Deluxe");
    }
    else
    {
        price = 200;
        sprintf(category, "Luxury");
    }

    

    printf("\nIs Customer VIP? (Y/N): ");
    scanf(" %c", &vip);

    if (vip == 'Y' || vip == 'y')
    {
        discount = 10;
    }
    else if (vip == 'N' || vip == 'n')
    {
        discount = 0;
    }
    else
    {
        printf("\nInvalid VIP Choice!\n");
        return;
    }


    

	

    total = price * nights;
    discount = (total * discount) / 100;
    finalAmount = total - discount;

    	
    printf("\n\n====================================\n");
    printf("          PROGRAMERZ HOTEL\n");
    printf("             HOTEL INVOICE\n");
    printf("====================================\n");
    printf("\nCustomer Details\n");
    printf("------------------------------------\n");
    printf("Customer ID   : %d\n", customerID);
    printf("Customer Name : %s\n", customerName);
    printf("Phone Number  : %s\n", phone);

    printf("\nRoom Information\n");
    printf("------------------------------------\n");
    printf("Room Number   : %d\n", roomNumber);
    printf("Room Category : %s\n", category);
    printf("Price Per Night: $%.2f\n", price);
    printf("Number of Nights: %d\n", nights);

    printf("\nBill Calculation\n");
    printf("------------------------------------\n");
    printf("Total Amount  : $%.2f\n", total);
    printf("VIP Discount  : $%.2f\n", discount);

    printf("------------------------------------\n");
    printf("FINAL AMOUNT  : $%.2f\n", finalAmount);
    printf("====================================\n");

    printf("\nThank you for choosing PROGRAMERZ HOTEL!\n");
    printf("          Visit Again!\n");
    printf("====================================\n");
}


int main()
{
    char username[20];
    char password[20];
    int attempts = 0,i, correct,choice,stnd,del,lux,choice2,choice3,choice4,room,total=20,stand=10,delux=5,luxury=5;

    

    printf("================================\n");
    printf("    PROGRAMERZ HOTEL\n");
    printf("================================\n");

    while(attempts < 3)
    {
        printf("\nEnter Admin ID: ");
        scanf("%s", username);

        printf("Enter Password: ");
        scanf("%s", password);

        correct = 1;

        if(username[0] != 'a' || username[1] != 'd' ||
           username[2] != 'm' || username[3] != 'i' ||
           username[4] != 'n' || username[5] != '\0')
        {
            correct = 0;
        }

        if(password[0] != '1' || password[1] != '2' ||
           password[2] != '3' || password[3] != '4' ||
           password[4] != '5' || password[5] != '\0')
        {
            correct = 0;
        }

        if(correct == 1)
        {
            printf("\nLogin Successful!\n");
            break;
        }
        else
        {
            attempts++;
            printf("\nWrong ID or Password!\n");
            printf("Attempts Left: %d\n", 3 - attempts);
        }
    }

    if(attempts == 3)
    {
        printf("\nAccess Denied!\n");
        return 0;
    }


    do
    {
        printf("\n================================\n");
        printf("          MAIN MENU\n");
        printf("================================\n");

        printf("1. Customer Managment\n");
        printf("2. Book Room\n");
        printf("3. Check-in Check-Out\n");
        printf("4. Generate Bill\n");
        printf("5. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
            	{
                
        printf("\n=== Customer Management ===\n");
        printf("1. Add customer\n");
        printf("2. Show all customers\n");
        printf("3. Search by ID\n");
        printf("0. Back\n");
        printf("Choice: ");

        choice2 = readInt();

        switch (choice2) {
            case 1: addCustomer(); break;
            case 2: displayCustomers(); break;
            case 3: searchCustomer(); break;
            case 0: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } 
break;


            case 2:
            	{
				
                bookRoom();
                break;
}
            case 3:
            
                {
				
        printf("\n===== HOTEL MANAGEMENT SYSTEM =====\n");
        printf("1. Guest Check-In\n");
        printf("2. Guest Check-Out\n");
        printf("3. Display Room Status\n");
        printf("4. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice4);

        switch (choice4) {

            case 1:
                checkIn();
                break;

            case 2:
                checkOut();
                break;

            case 3:
                roomStatus();
                break;

            
        }

    } 
    break;



            case 4:
                {
                	
             generateBill();
}
break;
 case 5:
 	{
 		                printf("Thank you for using our system!\n");
 		                printf("GOOD BYE!\n");
 		                break;
 		                default:
 		                	printf("\ninvalid choice! Try Again.\n");
 		                	
 		                	
 		                	
 		                	

	 }

            
        }

    } while(choice != 5);

    return 0;
}






