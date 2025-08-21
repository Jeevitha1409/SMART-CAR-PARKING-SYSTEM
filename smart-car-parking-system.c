#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_SLOTS 10

// Structure to store car info
typedef struct {
    int carID;
    time_t entryTime;
    int isOccupied;
} ParkingSlot;

ParkingSlot parking[TOTAL_SLOTS];

// Function to display parking status
void displayParkingStatus() {
    printf("\n--- Parking Slot Status ---\n");
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (parking[i].isOccupied)
            printf("Slot %d: Occupied (Car ID: %d)\n", i + 1, parking[i].carID);
        else
            printf("Slot %d: Empty\n", i + 1);
    }
}

// Function to park a car
void parkCar() {
    int carID;
    printf("Enter Car ID to park: ");
    scanf("%d", &carID);

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (!parking[i].isOccupied) {
            parking[i].carID = carID;
            parking[i].entryTime = time(NULL);
            parking[i].isOccupied = 1;
            printf("✅ Car %d parked at slot %d.\n", carID, i + 1);
            return;
        }
    }
    printf("❌ Parking Full! No slots available.\n");
}

// Function to remove a car
void removeCar() {
    int carID;
    printf("Enter Car ID to remove: ");
    scanf("%d", &carID);

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (parking[i].isOccupied && parking[i].carID == carID) {
            time_t exitTime = time(NULL);
            double duration = difftime(exitTime, parking[i].entryTime) / 60; // in minutes
            printf("🚗 Car %d removed from slot %d.\n", carID, i + 1);
            printf("⏱ Parked duration: %.2f minutes\n", duration);
            parking[i].isOccupied = 0;
            return;
        }
    }
    printf("❌ Car ID not found in parking lot.\n");
}

int main() {
    int choice;

    // Initialize parking slots
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        parking[i].isOccupied = 0;
    }

    while (1) {
        printf("\n=== Smart Car Parking System ===\n");
        printf("1. Park Car\n");
        printf("2. Remove Car\n");
        printf("3. Display Parking Status\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                parkCar();
                break;
            case 2:
                removeCar();
                break;
            case 3:
                displayParkingStatus();
                break;
            case 4:
                printf("System shutting down.\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
