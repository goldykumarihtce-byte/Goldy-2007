
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define PINK "\033[35m"
#define CYAN "\033[36m"
#define BLUE "\033[34m"
#define MAGENTA "\033[95m"
#define RESET "\033[0m"

char RealUsername[30] = "Goldy Kumari";
char RealPassword[20] = "1742";
int BusNo[4] = {101, 102, 103, 104};
int TotalSeats[4] = {50, 60, 45, 97};
int AvailableSeats[4] = {45, 50, 60, 45};
float fare[4] = {500.00, 700.00, 400.00, 600.00};
char email[50] = "goldy@12gmail.com";
long long Contact;
int seats;
char username[30];
char password[20];
int choice;
char Email[50];

char source[4][30] = {"Delhi", "Mumbai", "Kolkata", "Chandigarh"};
char destination[4][30] = {"Bihar", "Jaipur", "Gorakhpur", "Assam"};

void signup();
int login();
void userMenu();
void bookTicket();
void cancelTicket();
void checkBusDetails();


int main()
{
    
    
    printf("********Bus Reservation System*********");
    printf("\n1. SignUp");
    printf("\n2. Login");
    printf("\n3. Exit");
    printf("\nPlease enter your choice:");
    scanf("%d", &choice);
        
    

    if (choice == 1)

        signup();

    else if (choice == 2)
    {
        if (login())
        {

            while (1)
            {
                userMenu();
                printf(PINK "Enter your choice:" RESET);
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
                    printf(RED "logout!\n" RESET);
                    return 0;

                default:
                    printf("Invalid\n");
                }
            }
        }
    }
    else if (choice == 3)
    {
        printf("Exit! Thank You!\n");
        
    }
    else

    {
    printf("Invalid option\n");
    }
    return 0;
}
void signup()
{
    
    printf("Create Username:");
    scanf(" %[^\n]", username);
    for(int i=0; username[i] !='\0'; i++)
    {
        if (!isalpha(username[i] && username[i] !=' '))
        {
            printf("Invalid username format\n");
            return ;
        }
    }

    
        printf("Create Password:");
        scanf("%s", &password);
        for (int i=0; password[i] !='\0'; i++)
    {
        if(!isdigit(password[i]))
        {
            printf("Invalid password format\n");
            return ;
        }
    }

    
    

    printf("Email Id:");
    scanf("%s", &Email);
    printf("Contact Number:");
    scanf("%lld", &Contact);
    if (strcmp(username, RealUsername) == 0 && strcmp(password, RealPassword) == 0)

    
    printf("Signup Successful!\n");
    
}

int login()
{
    char User[30];
    char Pass[20];
    printf(YELLOW "Enter your username:" RESET);
    scanf(" %[^\n]", User);
    for(int i=0; User[i] !='\0'; i++)
    {
        if(!isalpha(User[i] && User[i] !=' '))
        {
            printf("Invalid username format\n");
            return 0;
        }
    }

    printf(YELLOW "Enter your password:" RESET);
    scanf("%s", Pass);
    for(int i=0; Pass[i] !='\0'; i++)
    {
        if(!isdigit(Pass[i]))
        {
            printf("Invalid password format\n");
            return 0;
        }
    }


    if (strcmp(User, RealUsername) == 0 && strcmp(Pass, RealPassword) == 0)
    {
        printf(GREEN "Login Successful! Welcome %s\n" RESET, RealUsername);

        return 1;
    }
    else
    {
        printf("invalid");
        return 0;
    }
}

void userMenu()
{
    printf(BLUE "\n======User Menu======\n" RESET);
    printf(GREEN "1. Book Ticket\n" RESET);
    printf(RED "2. Cancel Ticket\n" RESET);
    printf(YELLOW "3. Check Bus Status\n" RESET);
    printf(RED "4. Logout\n" RESET);
}

void bookTicket()
{
    int i, seats, busNo;
    printf(MAGENTA "Enter Bus Number:" RESET);
    scanf("%d", &busNo);
    i=busNo-101;

    if (i < 0 || i > 3)
    {
        printf("Invalid Bus Number\n");
        return;
    }
    printf(MAGENTA "Enter number of seats to book:" RESET);
    scanf("%d", &seats);

    if (seats <= AvailableSeats[i])
    {
        AvailableSeats[i] = AvailableSeats[i] - seats;
        printf(PINK "Total Payment: %.2f\n" RESET, seats * fare[i]);
        printf(GREEN "Booked Successfully %d seats \n" RESET, seats);
        printf(GREEN "----HAPPY JOURNEY-----\n" RESET);
    }
    else
    {
        printf("Not enough seats available!\n");
    }
}

void cancelTicket()
{
    int i,busNo;
    printf(CYAN "Enter Bus Number:" RESET);
    scanf("%d", &busNo);
    i = busNo - 101;
    if (i<0 || i>3)
    {
        printf("Invalid Bus Number\n");
        return;
    }
    printf(CYAN "Enter number of seats to cancel:" RESET);
    scanf("%d", &seats);

    AvailableSeats[i] = AvailableSeats[i] + seats;
    printf(GREEN "Return Payment: %.2f\n" RESET, seats * fare[i]);
    printf("%d seats cancelled Successfully\n", seats);
}

void checkBusDetails()
{
    int i;
    for (i = 0; i < 4; i++)
    {
        printf(GREEN "\n********Bus Status********\n" RESET);
        printf(BLUE "Bus Number          : %d\n" RESET, BusNo[i]);
        printf(BLUE "Source City         : %s\n" RESET, source[i]);
        printf(BLUE "Destination City    : %s\n" RESET, destination[i]);
        printf(BLUE "Total Seats         : %d\n" RESET, TotalSeats[i]);
        printf(BLUE "Available Seats     : %d\n" RESET, AvailableSeats[i]);
        printf(BLUE "Fare                : %.2f\n" RESET, fare[i]);
    }
}
