#include <stdio.h>
#include <string.h>
#include "booking.h"

// Display all buses
void display_all_buses(void) {

    printf("\n");
    printf("========================================\n");
    printf("          TRAVELGO BUS DETAILS\n");
    printf("========================================\n");

    for (int id = 101; id <= 104; id++) {

        Bus* bus = find_bus(id);

        if (bus != NULL) {

            printf("\nBus ID       : %d\n", bus->id);
            printf("Bus Name     : %s\n", bus->name);
            printf("Source       : %s\n", bus->source);
            printf("Destination  : %s\n", bus->destination);
            printf("Ticket Price : Rs.%d\n", bus->price);

            printf("Available Seats: %d\n",
                   get_available_seats(bus->id));

            printf("----------------------------------------\n");
        }
    }
}


// Search buses by route
void search_bus(char source[], char destination[]) {

    int found = 0;

    printf("\n");
    printf("========================================\n");
    printf("          BUS SEARCH RESULTS\n");
    printf("========================================\n");

    for (int id = 101; id <= 104; id++) {

        Bus* bus = find_bus(id);

        if (bus != NULL) {

            if (strcmp(bus->source, source) == 0 &&
                strcmp(bus->destination, destination) == 0) {

                printf("\nBus ID       : %d\n", bus->id);
                printf("Bus Name     : %s\n", bus->name);
                printf("Route        : %s to %s\n",
                       bus->source, bus->destination);

                printf("Ticket Price : Rs.%d\n", bus->price);

                printf("Available Seats: %d\n",
                       get_available_seats(bus->id));

                found = 1;
            }
        }
    }

    if (!found) {
        printf("\nNo buses found for this route.\n");
    }

    printf("========================================\n");
}


// Display one bus by ID
void display_bus_details(int bus_id) {

    Bus* bus = find_bus(bus_id);

    if (bus == NULL) {

        printf("\nInvalid Bus ID!\n");
        return;
    }

    printf("\n");
    printf("========================================\n");
    printf("          BUS INFORMATION\n");
    printf("========================================\n");

    printf("Bus ID       : %d\n", bus->id);
    printf("Bus Name     : %s\n", bus->name);
    printf("Source       : %s\n", bus->source);
    printf("Destination  : %s\n", bus->destination);
    printf("Ticket Price : Rs.%d\n", bus->price);

    printf("Available Seats: %d\n",
           get_available_seats(bus->id));

    printf("Total Seats  : %d\n", bus->total_seats);

    printf("========================================\n");
}