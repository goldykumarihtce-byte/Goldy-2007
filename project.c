#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* ---------- COLORS ---------- */
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define PINK "\033[35m"
#define CYAN "\033[36m"
#define BLUE "\033[34m"
#define MAGENTA "\033[95m"
#define RESET "\033[0m"

/* ---------- GLOBAL DATA ---------- */
char RealUsername[30] = "Goldy Kumari";
char RealPassword[20] = "1742";
char RealEmail[50] = "goldy@gamil.com";
long long RealContact;

int BusNo[4] = {101, 102, 103, 104};
int TotalSeats[4] = {50, 60, 45, 97};
int AvailableSeats[4] = {45, 50, 40, 90};
float fare[4] = {500, 700, 400, 600};

char source[4][30] = {"Delhi", "Mumbai", "Kolkata", "Chandigarh"};
char destination[4][30] = {"Bihar", "Jaipur", "Gorakhpur", "Assam"};

int choice;

/* ---------- FUNCTIONS ---------- */
void signup();
int login();
void userMenu();
void bookTicket();
void cancelTicket();
void checkBusDetails();

/* ---------- MAIN ---------- */
int main()

{
    while (1)
    {
        printf(BLUE "\n******** BUS RESERVATION SYSTEM ********\n" RESET);
        printf(YELLOW"1. SignUp\n"RESET);
        printf(YELLOW"2. Login\n"RESET);
        printf(YELLOW"3. Exit\n"RESET);
        printf(GREEN"Enter your choice: "RESET);
        scanf("%d", &choice);

        if (choice == 1)
        {
            signup();
        }
        else if (choice == 2)
        {
            if (login())
            {
                while (1)
                {
                    userMenu();
                    printf(YELLOW"Enter your choice: "RESET);
                    scanf("%d", &choice);

                    switch (choice)
                    {
                    case 1:
                        bookTicket();
                        break;
                    case 2:
                        cancelTicket();
                        break;
                    case 3:
                        checkBusDetails();
                        break;
                    case 4:
                        printf(RED "Logged out successfully!\n" RESET);
                        break;
                    default:
                        printf("Invalid Choice\n");
                    }

                    
                }
            }
        }
        else if (choice == 3)
        {
            printf(GREEN "Thank You! Visit Again\n" RESET);
            break;
        }
        else
        {
            printf("Invalid Option\n");
        }
    }
    return 0;
}

   

/* ---------- SIGNUP ---------- */
void signup()
{
    char username[30], password[20], email[50];
    long long contact;

    printf(MAGENTA"Create Username: "RESET);
    scanf(" %[^\n]", username);

    for (int i = 0; username[i] != '\0'; i++)
    {
        if (!isalpha(username[i]) && username[i] != ' ')
        {
            printf(RED "Invalid username format\n" RESET);
            return;
        }
    }

    printf(MAGENTA"Create Password (digits only): "RESET);
    scanf("%s", password);

    for (int i = 0; password[i] != '\0'; i++)
    {
        if (!isdigit(password[i]))
        {
            printf(RED "Password must contain only digits\n" RESET);
            return;
        }
    }

    printf(MAGENTA"Enter Email: "RESET);
    scanf("%s", email);
    

    printf(MAGENTA"Enter Contact Number: "RESET);
    scanf("%lld", &contact);
    
    
    strcpy(RealUsername, username);
    strcpy(RealPassword, password);
    {
    printf(GREEN "Signup Successful! Please Login.\n" RESET);
    }
}

/* ---------- LOGIN ---------- */
int login()
{
    char user[30], pass[20];

    printf(YELLOW "Enter Username: " RESET);
    scanf(" %[^\n]", user);

    printf(YELLOW "Enter Password: " RESET);
    scanf("%s", pass);

    if (strcmp(user, RealUsername) == 0 && strcmp(pass, RealPassword) == 0)
    {
        printf(GREEN "Login Successful! Welcome %s\n" RESET, RealUsername);
        return 1;
    }
    else
    {
        printf(RED "Invalid Username or Password\n" RESET);
        return 0;
    }
}

/* ---------- USER MENU ---------- */
void userMenu()
{
    printf(BLUE "\n====== USER MENU ======\n" RESET);
    printf(PINK"1. Book Ticket\n"RESET);
    printf(PINK"2. Cancel Ticket\n"RESET);
    printf(PINK"3. Check Bus Details\n"RESET);
    printf(PINK"4. Logout\n"RESET);
}

/* ---------- BOOK TICKET ---------- */
void bookTicket()
{
    int busNo, seats, i;

    printf(MAGENTA "Enter Bus Number: " RESET);
    scanf("%d", &busNo);

    i = busNo - 101;
    if (i < 0 || i > 3)
    {
        printf("Invalid Bus Number\n");
        return;
    }

    printf(MAGENTA "Enter Seats to Book: " RESET);
    scanf("%d", &seats);

    if (seats <= 0 || seats > AvailableSeats[i])
    {
        printf(RED "Not enough seats available\n" RESET);
        return;
    }

    AvailableSeats[i] = AvailableSeats[i] - seats;
    printf(GREEN "Booking Successful!\n" RESET);
    printf(RED"Total Amount: %.2f\n"RESET, seats * fare[i]);
}

/* ---------- CANCEL TICKET ---------- */
void cancelTicket()
{
    int busNo, seats, i;

    printf(BLUE"Enter Bus Number: " RESET);
    scanf("%d", &busNo);

    i = busNo - 101;
    if (i < 0 || i > 3)
    {
        printf("Invalid Bus Number\n");
        return;
    }

    printf(BLUE "Enter Seats to Cancel: " RESET);
    scanf("%d", &seats);

    if (AvailableSeats[i] + seats > TotalSeats[i])
    {
        printf(RED "Invalid Cancel Request\n" RESET);
        return;
    }

   AvailableSeats[i] = AvailableSeats[i] + seats;
    printf(RED "Ticket Cancelled Successfully\n" RESET);
    printf(GREEN"Refund Amount: %.2f\n", seats * fare[i]);
}

/* ---------- BUS DETAILS ---------- */
void checkBusDetails()
{
    for (int i = 0; i < 4; i++)
    {
        printf(YELLOW "\n----- BUS %d DETAILS -----\n" RESET, BusNo[i]);
        printf(CYAN"Source       : %s\n"RESET, source[i]);
        printf(CYAN"Destination  : %s\n"RESET, destination[i]);
        printf(CYAN"Total Seats  : %d\n"RESET, TotalSeats[i]);
        printf(CYAN"Available    : %d\n"RESET, AvailableSeats[i]);
        printf(CYAN"Fare         : %.2f\n"RESET, fare[i]);
    }
}