#include<stdio.h>
    #include<string.h>
    #include<ctype.h>

    char username[40];
    char password[40];
    int Registered = 0;

    //===== BUS DATA =====//
    struct Bus
    {
    int BusNumber;
    char SourceCity[50];
    char DestinationCity[50];
    int TotalSeats;
    int AvailableSeats;
    float fare;
    };
    //==== FUNCTION DECLARATIONS =====//
    struct Bus buses[2]=
    {
        {101,"Bihar","Delhi",50,45,500},
        {102,"patna","kolkata",50,47,400}
    };
    int totalBuses = 2;

    void signup();
    void login();
    void menu();
    void CheckBusDetails();
    void BookTicket();
    void CancelTicket();
    int hasAlphabet(char str[]);

    int main()
    {
        int choice;
        do
        {
            printf("\n\033[1;31m***** BUS RESERVATION SYSTEM ****");
            printf("\033[1;33m\n1. Signup");
            printf("\n2. Login");
            printf("\n3. Exit");
            printf("\nEnter your choice: ");
            scanf("%d", &choice);

            switch(choice)
            {
                case 1:
                    signup();
                    break;
                case 2:
                    login();
                    break;
                case 3:
                    printf("\n\033[1;34mThank you for using the Reservation System!");
                    break;
                default:
                    printf("\nInvalid choice! Please try again.\n");
            }
        }
        while(choice != 3);

        return 0;
    }
            //====CHECK ALPHABETS ======
    int hasAlphabet(char str[])
    {
        int i;
        for(i = 0; str[i]!='\0';i++)
        {
            if(isalpha(str[i]))
            return 1;
        }
        return 0;
    }

    //======= SIGNUP =======
    void signup()
    {
        if(Registered == 1)
        {
            printf("\n\033[1;32mAccount already registered. Please login.\033[0m\n");
            return;
        }

        printf("\n\033[1;35m<====== USER REGISTRATION ======>");
        printf("\n\033[1;36mEnter Username:");
        scanf(" %[^\n]", username);

        if(strlen(username) < 6|| ! hasAlphabet(username))
        {
            printf("\n\033[1;31mUsername must be at least 6 characters required.");
            return;
        }

        printf("\n\033[1;36mEnter Password:");
        scanf("%s", password);

        if(strlen(password) < 6)
        {
            printf("\n\033[1;31mWrong Password! Minimum 6 characters required.");
            return;
        }

        Registered = 1;
        printf("\n\033[1;32mRegistered Successfully!\n");
    }

    //======= LOGIN =======
    void login()
    {
        char myusername[40];
        char mypassword[40];

        if(Registered == 0)
        {
            printf("\n\033[1;32mPlease signup first!");
            return;
        }

        printf("\n\033[1;33m<===== USER LOGIN =====>");
        printf("\nEnter a email: ");
        scanf(" %[^\n]", myusername);

        printf("Enter Password: ");
        scanf("%s", mypassword);

        if(strcmp(username, myusername) == 0 && strcmp(password, mypassword) == 0)
        {
            printf("\n\033[1;32mLogin Successful! Welcome %s\033[0m\n", myusername);
            menu();
        }
        else
        {
            printf("\n\033[1;31mLogin Failed! Invalid Username or Password.");
        }
    }

    //======= USER MENU =======
    void menu()
    {
        int choice;
        do
        {
            printf("\n\033[1;35m<======= USER MENU =======>");
            printf("\n1. Book Ticket");
            printf("\n2. Cancel Ticket");
            printf("\n3. Check Bus Details");
            printf("\n4. Logout");
            printf("\nEnter your choice: ");
            scanf("%d", &choice);

            switch(choice)
            {
                case 1:
                    BookTicket();
                    break;
                case 2:
                    CancelTicket();
                    break;
                case 3:
                    CheckBusDetails();
                    break;
                case 4:
                    printf("\nLogged out successfully.\n");
                    break;
                default:
                    printf("\nInvalid choice!\n");
            }
        }
        while(choice != 4);
    }

    //======= BOOK TICKET =======
    void BookTicket()
    {
        int busNumber,seats,i;
        char choice;
        do
        {
            int found = 0;

            printf("\n\033[1;32mEnter Bus Number:");
            scanf("%d", &busNumber);
    
            for(i = 0; i < totalBuses;i++)
            {

                if(buses[i].BusNumber == busNumber)
                {
                    found = 1;
                    printf("Enter seats to book:");
                    scanf("%d",&seats);
                    

                
                    if(seats > 0 && seats <= buses[i]. AvailableSeats)
                    {
                        buses[i].AvailableSeats -= seats;

                        printf("\n\033[1;37mTicket Booked Successfully!");
                        printf("\nBus Number: %d",buses[i].BusNumber);
                        printf("\nTotal Fare: %.2f", seats * buses[i]. fare);
                    }
                    else
                    {
                        printf("\n\033[1;31mRequested seats not available!\n");
                    }
                    break;
                }

            }
            if(!found )
            printf("\nInvalid Bus Number!\n");
            printf("\nBook another bus?(y/n):");
            scanf(" %c",&choice);
        }
        while(choice == 'y'|| choice == 'Y');
    }    
    //======= CANCEL TICKET =======
    void CancelTicket()
    {
        int busNumber,seats,i, found = 0;

        printf("\n\033[1;34mEnter Bus Number:");
        scanf("%d", &busNumber);
        
        for( i=0; i<totalBuses;i++)
        {

            if(buses[i].BusNumber == busNumber)
            {
                found = 1;
                printf("\nEnter Seats to cancel:");
                scanf("%d",&seats);

                if((buses[i].AvailableSeats + seats)<=buses[i].TotalSeats)
                {
                    buses[i].AvailableSeats += seats;
                    
                    printf("\n\033[1;32mTickets Cancelled Successfully!");
                }
                else
                {
                    printf("\n\033[1;31mInvalid cancellation!"); 
            
                }
                break;

            }      
                
        }
        if(found == 0) 
        printf("\nInvalid Bus Number!\n");    
        
    }

    //======= CHECK BUS DETAILS =======
    void CheckBusDetails()
    {
        int i;
        printf("\n\033[1;31m------------ BUS DETAILS -------------");
        for(i = 0; i < totalBuses;i++)
        {

            printf("\n\033[1;32mBus Number:       %d",buses[i]. BusNumber);
            printf("\nSource City:      %s",buses[i]. SourceCity);
            printf("\nDestination City: %s",buses[i]. DestinationCity);
            printf("\nTotal Seats:      %d",buses[i]. TotalSeats);
            printf("\nAvailable Seats:  %d",buses[i]. AvailableSeats);
            printf("\nFare per seat:    %.2f",buses[i]. fare);
        }
    }