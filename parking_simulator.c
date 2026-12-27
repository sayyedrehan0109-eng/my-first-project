#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_SLOTS 10

// Structure to store vehicle information
struct Vehicle
{
    char vehicleNumber[20];
    char vehicleType[10];
    char ownerName[50];
    int slotNumber;
    int entryHour;
    int entryMinute;
    int occupied;
};

// Array representing the parking slots
struct Vehicle parking[MAX_SLOTS];

// Function to initialize all parking slots
void initializeParking()
{
    int i;

    for (i = 0; i < MAX_SLOTS; i++)
    {
        parking[i].occupied = 0;
        parking[i].slotNumber = i + 1;
    }
}

// Function to park a vehicle
void parkVehicle()
{
    int i;
    int availableSlot = -1;

    // Find an available slot
    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 0)
        {
            availableSlot = i;
            break;
        }
    }

    // Check if parking is full
    if (availableSlot == -1)
    {
        printf("\nParking Lot is FULL!\n");
        return;
    }

    printf("\n----- Park Vehicle -----\n");

    printf("Enter Vehicle Number: ");
    scanf(" %19s", parking[availableSlot].vehicleNumber);

    printf("Enter Vehicle Type (Car/Bike): ");
    scanf(" %9s", parking[availableSlot].vehicleType);

    printf("Enter Owner Name: ");
    scanf(" %49[^\n]", parking[availableSlot].ownerName);

    // Get current time
    time_t currentTime;
    struct tm *localTime;

    currentTime = time(NULL);
    localTime = localtime(&currentTime);

    parking[availableSlot].entryHour = localTime->tm_hour;
    parking[availableSlot].entryMinute = localTime->tm_min;

    parking[availableSlot].occupied = 1;

    printf("\nVehicle parked successfully!\n");
    printf("Assigned Parking Slot: %d\n", parking[availableSlot].slotNumber);
    printf("Entry Time: %02d:%02d\n",
           parking[availableSlot].entryHour,
           parking[availableSlot].entryMinute);
}

// Function to remove a vehicle
void removeVehicle()
{
    char vehicleNumber[20];
    int i;
    int found = 0;

    printf("\n----- Remove Vehicle -----\n");

    printf("Enter Vehicle Number: ");
    scanf(" %19s", vehicleNumber);

    // Search for vehicle
    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 1 &&
            strcmp(parking[i].vehicleNumber, vehicleNumber) == 0)
        {
            found = 1;

            // Get current time
            time_t currentTime;
            struct tm *localTime;

            currentTime = time(NULL);
            localTime = localtime(&currentTime);

            int entryTotalMinutes;
            int exitTotalMinutes;
            int parkingMinutes;
            int parkingHours;
            int fee;

            entryTotalMinutes =
                parking[i].entryHour * 60 +
                parking[i].entryMinute;

            exitTotalMinutes =
                localTime->tm_hour * 60 +
                localTime->tm_min;

            parkingMinutes = exitTotalMinutes - entryTotalMinutes;

            // Handle parking crossing midnight
            if (parkingMinutes < 0)
            {
                parkingMinutes += 24 * 60;
            }

            // Convert minutes into hours
            parkingHours = (parkingMinutes + 59) / 60;

            // Minimum parking charge = 1 hour
            if (parkingHours == 0)
            {
                parkingHours = 1;
            }

            // Simple parking fee
            fee = parkingHours * 20;

            printf("\nVehicle Found!\n");
            printf("Vehicle Number : %s\n", parking[i].vehicleNumber);
            printf("Vehicle Type   : %s\n", parking[i].vehicleType);
            printf("Owner Name     : %s\n", parking[i].ownerName);
            printf("Parking Slot   : %d\n", parking[i].slotNumber);
            printf("Parking Hours  : %d\n", parkingHours);
            printf("Parking Fee    : Rs. %d\n", fee);

            // Mark slot as available
            parking[i].occupied = 0;

            printf("\nVehicle removed successfully.\n");
            printf("Slot %d is now AVAILABLE.\n", parking[i].slotNumber);

            return;
        }
    }

    if (found == 0)
    {
        printf("\nVehicle not found!\n");
    }
}

// Function to display all parking slots
void displayParkingSlots()
{
    int i;

    printf("\n========== PARKING SLOTS ==========\n");

    for (i = 0; i < MAX_SLOTS; i++)
    {
        printf("\nSlot %d : ", parking[i].slotNumber);

        if (parking[i].occupied == 0)
        {
            printf("AVAILABLE\n");
        }
        else
        {
            printf("OCCUPIED\n");
            printf("Vehicle Number : %s\n",
                   parking[i].vehicleNumber);
            printf("Vehicle Type   : %s\n",
                   parking[i].vehicleType);
        }
    }

    printf("\n===================================\n");
}

// Function to search for a vehicle
void searchVehicle()
{
    char vehicleNumber[20];
    int i;

    printf("\n----- Search Vehicle -----\n");

    printf("Enter Vehicle Number: ");
    scanf(" %19s", vehicleNumber);

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 1 &&
            strcmp(parking[i].vehicleNumber, vehicleNumber) == 0)
        {
            printf("\nVehicle Found!\n");
            printf("-------------------------\n");
            printf("Vehicle Number : %s\n",
                   parking[i].vehicleNumber);
            printf("Vehicle Type   : %s\n",
                   parking[i].vehicleType);
            printf("Owner Name     : %s\n",
                   parking[i].ownerName);
            printf("Parking Slot   : %d\n",
                   parking[i].slotNumber);
            printf("Entry Time     : %02d:%02d\n",
                   parking[i].entryHour,
                   parking[i].entryMinute);

            return;
        }
    }

    printf("\nVehicle not found!\n");
}

// Function to display available slots
void showAvailableSlots()
{
    int i;
    int count = 0;

    printf("\n----- Available Slots -----\n");

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].occupied == 0)
        {
            printf("Slot %d is AVAILABLE\n",
                   parking[i].slotNumber);

            count++;
        }
    }

    printf("\nTotal Available Slots: %d\n", count);
}

// Main function
int main()
{
    int choice;

    // Initialize parking lot
    initializeParking();

    do
    {
        printf("\n\n====================================\n");
        printf("       PARKING LOT SIMULATOR\n");
        printf("====================================\n");

        printf("1. Park Vehicle\n");
        printf("2. Remove Vehicle\n");
        printf("3. Display Parking Slots\n");
        printf("4. Search Vehicle\n");
        printf("5. Show Available Slots\n");
        printf("6. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                parkVehicle();
                break;

            case 2:
                removeVehicle();
                break;

            case 3:
                displayParkingSlots();
                break;

            case 4:
                searchVehicle();
                break;

            case 5:
                showAvailableSlots();
                break;

            case 6:
                printf("\nThank you for using Parking Lot Simulator!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}