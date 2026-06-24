#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUSES 10
#define MAX_SEATS 20

// User Structure
struct User {
    char username[50];
    char password[50];
};

// Bus Structure
struct Bus {
    int busID;
    char source[50];
    char destination[50];
    int totalSeats;
    int seats[MAX_SEATS];
};

// Booking Structure
struct Booking {
    char username[50];
    int busID;
    int seatNumber;
    char status[20];
    struct Booking *next;
};

struct User user;
struct Bus buses[MAX_BUSES];
int busCount = 0;

struct Booking *historyHead = NULL;

// Register
void registerUser() {
    printf("\n===== REGISTER =====\n");
    printf("Enter Username: ");
    scanf("%s", user.username);

    printf("Enter Password: ");
    scanf("%s", user.password);

    printf("Registration Successful!\n");
}

// Login
int loginUser() {
    char uname[50], pwd[50];

    printf("\n===== LOGIN =====\n");
    printf("Username: ");
    scanf("%s", uname);

    printf("Password: ");
    scanf("%s", pwd);

    if(strcmp(uname, user.username) == 0 &&
       strcmp(pwd, user.password) == 0) {
        printf("Login Successful!\n");
        return 1;
    }

    printf("Invalid Username or Password!\n");
    return 0;
}

// Add Bus
void addBus() {
    if(busCount >= MAX_BUSES) {
        printf("Bus Limit Reached!\n");
        return;
    }

    printf("\n===== ADD BUS =====\n");

    buses[busCount].busID = busCount + 1;

    printf("Enter Source: ");
    scanf("%s", buses[busCount].source);

    printf("Enter Destination: ");
    scanf("%s", buses[busCount].destination);

    printf("Enter Total Seats (Max 20): ");
    scanf("%d", &buses[busCount].totalSeats);

    for(int i = 0; i < MAX_SEATS; i++) {
        buses[busCount].seats[i] = 0;
    }

    busCount++;

    printf("Bus Added Successfully!\n");
}

// View Buses
void viewBuses() {
    if(busCount == 0) {
        printf("No Buses Available!\n");
        return;
    }

    printf("\n===== BUS LIST =====\n");

    for(int i = 0; i < busCount; i++) {
        printf("\nBus ID: %d\n", buses[i].busID);
        printf("Source: %s\n", buses[i].source);
        printf("Destination: %s\n", buses[i].destination);
        printf("Total Seats: %d\n", buses[i].totalSeats);
    }
}

// Add History
void addHistory(char username[], int busID, int seatNo, char status[]) {
    struct Booking *newNode;

    newNode = (struct Booking*)malloc(sizeof(struct Booking));

    strcpy(newNode->username, username);
    newNode->busID = busID;
    newNode->seatNumber = seatNo;
    strcpy(newNode->status, status);

    newNode->next = historyHead;
    historyHead = newNode;
}

// Book Seat
void bookSeat() {
    int busID, seatNo;
    int found = 0;

    viewBuses();

    printf("\nEnter Bus ID: ");
    scanf("%d", &busID);

    printf("Enter Seat Number: ");
    scanf("%d", &seatNo);

    for(int i = 0; i < busCount; i++) {
        if(buses[i].busID == busID) {

            found = 1;

            if(seatNo < 1 || seatNo > buses[i].totalSeats) {
                printf("Invalid Seat Number!\n");
                return;
            }

            if(buses[i].seats[seatNo - 1] == 1) {
                printf("Seat Already Booked!\n");
                return;
            }

            buses[i].seats[seatNo - 1] = 1;

            addHistory(user.username,
                       busID,
                       seatNo,
                       "Booked");

            printf("Seat Booked Successfully!\n");
            return;
        }
    }

    if(found == 0)
        printf("Bus Not Found!\n");
}

// Cancel Booking
void cancelBooking() {
    int busID, seatNo;

    printf("\n===== CANCEL BOOKING =====\n");

    printf("Enter Bus ID: ");
    scanf("%d", &busID);

    printf("Enter Seat Number: ");
    scanf("%d", &seatNo);

    for(int i = 0; i < busCount; i++) {

        if(buses[i].busID == busID) {

            if(seatNo < 1 ||
               seatNo > buses[i].totalSeats) {
                printf("Invalid Seat Number!\n");
                return;
            }

            if(buses[i].seats[seatNo - 1] == 0) {
                printf("Seat Not Booked Yet!\n");
                return;
            }

            buses[i].seats[seatNo - 1] = 0;

            addHistory(user.username,
                       busID,
                       seatNo,
                       "Cancelled");

            printf("Booking Cancelled Successfully!\n");
            return;
        }
    }

    printf("Bus Not Found!\n");
}

// View History
void viewHistory() {

    struct Booking *temp;

    temp = historyHead;

    if(temp == NULL) {
        printf("No History Available!\n");
        return;
    }

    printf("\n===== BOOKING HISTORY =====\n");

    while(temp != NULL) {

        printf("\nUser: %s\n", temp->username);
        printf("Bus ID: %d\n", temp->busID);
        printf("Seat No: %d\n", temp->seatNumber);
        printf("Status: %s\n", temp->status);

        temp = temp->next;
    }
}

// Main Function
int main() {

    int choice;

    registerUser();

    if(!loginUser()) {
        return 0;
    }

    do {

        printf("\n");
        printf("================================\n");
        printf(" BUS TICKET BOOKING SYSTEM\n");
        printf("================================\n");
        printf("1. Add Bus\n");
        printf("2. View Buses\n");
        printf("3. Book Seat\n");
        printf("4. Cancel Booking\n");
        printf("5. View History\n");
        printf("6. Exit\n");
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch(choice) {

            case 1:
                addBus();
                break;

            case 2:
                viewBuses();
                break;

            case 3:
                bookSeat();
                break;

            case 4:
                cancelBooking();
                break;

            case 5:
                viewHistory();
                break;

            case 6:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 6);

    return 0;
}