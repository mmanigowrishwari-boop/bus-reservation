#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUSES 5
#define MAX_SEATS 40

struct Bus {
    int id;
    char name[50];
    char from[30];
    char to[30];
    int availableSeats;
    int seats[MAX_SEATS];
};

struct Bus buses[MAX_BUSES];
int busCount = 0;

void addBus() {
    if (busCount >= MAX_BUSES) {
        printf("Cannot add more buses. The list is full.\n");
        return;
    }
    struct Bus newBus;
    printf("Enter Bus ID: ");
    scanf("%d", &newBus.id);
    printf("Enter Bus Name: ");
    scanf("%s", newBus.name);
    printf("Enter From City: ");
    scanf("%s", newBus.from);
    printf("Enter To Destination: ");
    scanf("%s", newBus.to);

    newBus.availableSeats = MAX_SEATS;
    for (int i = 0; i < MAX_SEATS; i++) {
        newBus.seats[i] = 0;
    }
    buses[busCount++] = newBus;
    printf("Bus added successfully!\n");
}

void displayBuses() {
    if (busCount == 0) {
        printf("No buses to display.\n");
        return;
    }
    printf("ID\tName\t\tFrom -> To\t\tAvailable\n");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < busCount; i++) {
        printf("%d\t%s\t%s -> %s\t%d\n",
               buses[i].id, buses[i].name,
               buses[i].from, buses[i].to,
               buses[i].availableSeats);
    }
}

void reserveSeat() {
    int busId, seatNumber, numberOfSeats;
    printf("Enter Bus ID: ");
    scanf("%d", &busId);
    struct Bus *selectedBus = NULL;
    for (int i = 0; i < busCount; i++) {
        if (buses[i].id == busId) {
            selectedBus = &buses[i];
            break;
        }
    }
    if (selectedBus == NULL) {
        printf("Bus with ID %d not found.\n", busId);
        return;
    }
    printf("How many seats do you want to reserve? ");
    scanf("%d", &numberOfSeats);
    if (numberOfSeats < 1 || numberOfSeats > selectedBus->availableSeats) {
        printf("Please enter a number from 1 to %d.\n", selectedBus->availableSeats);
        return;
    }
    for (int i = 0; i < numberOfSeats; i++) {
        printf("Enter seat number %d (1-%d): ", i + 1, MAX_SEATS);
        scanf("%d", &seatNumber);
        if (seatNumber < 1 || seatNumber > MAX_SEATS || selectedBus->seats[seatNumber - 1] == 1) {
            printf("Invalid seat number or seat already reserved. Try again.\n");
            i--;
            continue;
        }
        selectedBus->seats[seatNumber - 1] = 1;
        selectedBus->availableSeats--;
        printf("Seat %d reserved successfully.\n", seatNumber);
    }
    printf("%d seat(s) reserved on %s (%s -> %s).\n",
           numberOfSeats, selectedBus->name, selectedBus->from, selectedBus->to);
}

void cancelReservation() {
    int busId, seatNumber;
    printf("Enter Bus ID: ");
    scanf("%d", &busId);
    struct Bus *selectedBus = NULL;
    for (int i = 0; i < busCount; i++) {
        if (buses[i].id == busId) {
            selectedBus = &buses[i];
            break;
        }
    }
    if (selectedBus == NULL) {
        printf("Bus with ID %d not found.\n", busId);
        return;
    }
    printf("Enter Seat Number (1-%d): ", MAX_SEATS);
    scanf("%d", &seatNumber);
    if (seatNumber < 1 || seatNumber > MAX_SEATS || selectedBus->seats[seatNumber - 1] == 0) {
        printf("Invalid seat number or seat not reserved.\n");
        return;
    }
    selectedBus->seats[seatNumber - 1] = 0;
    selectedBus->availableSeats++;
    printf("Seat %d canceled on %s.\n", seatNumber, selectedBus->name);
}
