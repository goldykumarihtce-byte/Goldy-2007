#include <stdio.h>
#include <string.h>

#define RED      "\033[31m"
#define GREEN    "\033[32m"
#define YELLOW   "\033[33m"
#define PINK     "\033[35m"
#define CYAN     "\033[36m"
#define BLUE     "\033[34m"
#define MAGENTA "\033[95m"
#define RESET    "\033[0m"


char RealUsername[30] = "Goldy Kumari";
char RealPassword[20] = "Goldy1742";
int BusNo[4] = {101, 102, 103, 104};
int TotalSeats[4] ={ 50,60,45,97};
int AvailableSeats = 45;
float fare[4] ={ 500.00,700.00,400.00,600.00};
char email[50]="goldy@12gmail.com";
long long Contact;
int seats;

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
    int choice;
    printf(CYAN"\n======SIGN UP======\n"RESET);

    printf(YELLOW"Create Username:"RESET);
    scanf(" %[^\n]", RealUsername);
    

    printf(YELLOW"Create password:"RESET);
    scanf("%s",RealPassword);

    printf(YELLOW"Enter your email:"RESET);
    scanf("%s", email);
    printf(YELLOW"Enter your Contact:"RESET);
    scanf("%lld",&Contact);

    

    printf(GREEN"Signup Successfully!\n"RESET);
    printf("Now you can login.\n");



    printf(CYAN"\n********Bus Reservation System********\n"RESET);

   
    printf(GREEN"1. Login\n"RESET);
    printf(RED"2. Exit\n"RESET);
    printf(MAGENTA"Enter your choice:"RESET);
    scanf("%d",&choice);
    
    

    
     if (choice==1)
    {
        
    
        if (login())
        {

            while (1)
            {
                userMenu();
                printf(PINK"Enter your choice:"RESET);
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
                    printf(RED"logout!\n"RESET);
                    return 0;

                default:
                    printf("Invalid\n");
                }
                
            }
        }
        else
        {
            printf("Login failed\n");
        }
    }
    else if(choice == 2)
    {
        printf(" Exit ! Thank You \n");
    }
    else
    {
        printf("Invalid Option\n");
    }
    return 0;
}

int login()
{
    
    printf(YELLOW"Enter your username:"RESET);
    scanf(" %[^\n]", RealUsername);

    printf(YELLOW"Enter your password:"RESET);
    scanf("%s",RealPassword);


    if(strcmp(RealUsername,"Goldy Kumari")==0 && strcmp(RealPassword,"Goldy1742")==0)
    {
        printf(GREEN"Login Successful! Welcome %s\n"RESET,RealUsername);
        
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
    printf(BLUE"\n======User Menu======\n"RESET);
    printf(GREEN"1. Book Ticket\n"RESET);
    printf(RED"2. Cancel Ticket\n"RESET);
    printf(YELLOW"3. Check Bus Status\n"RESET);
    printf(RED"4. Logout\n"RESET);
}

void bookTicket(){
    int seats; 
    printf(MAGENTA"Enter Bus Number:"RESET);
    scanf("%d",&BusNo);

    printf(MAGENTA"Enter number of seats to book:"RESET);
    scanf("%d",&seats);


    if(seats<=AvailableSeats)
    {
        AvailableSeats=AvailableSeats-seats;
        printf(PINK"Total Payment: %.2f\n"RESET,seats*fare[0]);
        printf(GREEN"Booked Successfully %d seats \n"RESET, seats);
        printf(GREEN"----HAPPY JOURNEY-----\n"RESET);
        
    }
    else
    {
        printf("Not enough seats available!\n");
    }
}


void cancelTicket()
{
    printf(CYAN"Enter number of seats to cancel:"RESET);
    scanf("%d",&seats);
    printf(CYAN"Enter Bus Number:"RESET);
    scanf("%d",&BusNo);

    AvailableSeats=AvailableSeats+seats;
    printf(GREEN"Return Payment: %.2f\n"RESET,seats*fare[0]);
    printf("%d seats cancelled Successfully\n", seats);
}


void checkBusDetails()
{
    printf(GREEN"\n********Bus Status********\n"RESET);
    printf(BLUE"Bus Number          : %d\n"RESET, BusNo);
    printf(BLUE"Source City         : %s\n"RESET, source);
    printf(BLUE"Destination City    : %s\n"RESET, destination);
    printf(BLUE"Total Seats         : %d\n"RESET, TotalSeats);
    printf(BLUE"Available Seats     : %d\n"RESET, AvailableSeats);
    printf(BLUE"Fare                : %.2f\n"RESET, fare);
}


   


