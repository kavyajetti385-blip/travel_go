#include <stdio.h>
#include "booking.h"
#include "bus.h"

// Display main menu
void display_menu(void) {

    printf("\n");
    printf("====================================\n");
    printf("          TRAVELGO SYSTEM\n");
    printf("====================================\n");

    printf("1. View All Buses\n");
    printf("2. Search Bus\n");
    printf("3. View Bus Details\n");
    printf("4. Book Bus Seat\n");
    printf("5. Cancel Booking\n");
    printf("6. Check Available Seats\n");
    printf("7. Exit\n");

    printf("====================================\n");
}


// Main function
int main(void) {

    int choice;
    int bus_id;
    int seat_number;

    char source[50];
    char destination[50];

    printf("\n");
    printf("WELCOME TO TRAVELGO!\n");
    printf("Your Journey, Our Responsibility.\n");

    do {

        display_menu();

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            continue;
        }

        switch (choice) {

            case 1:

                display_all_buses();
                break;


            case 2:

                printf("Enter source city: ");
                scanf("%49s", source);

                printf("Enter destination city: ");
                scanf("%49s", destination);

                search_bus(source, destination);
                break;


            case 3:

                printf("Enter Bus ID: ");

                if (scanf("%d", &bus_id) != 1) {
                    printf("Invalid Bus ID!\n");
                    break;
                }

                display_bus_details(bus_id);
                break;


            case 4:

                printf("Enter Bus ID: ");

                if (scanf("%d", &bus_id) != 1) {
                    printf("Invalid Bus ID!\n");
                    break;
                }

                printf("Enter Seat Number: ");

                if (scanf("%d", &seat_number) != 1) {
                    printf("Invalid seat number!\n");
                    break;
                }

                if (book_seat(bus_id, seat_number)) {

                    printf("\nSeat booked successfully!\n");

                    printf("Total Amount: Rs.%d\n",
                           get_bus_price(bus_id));
                }
                else {

                    printf("\nBooking failed!\n");
                    printf("Check Bus ID or seat availability.\n");
                }

                break;


            case 5:

                printf("Enter Bus ID: ");

                if (scanf("%d", &bus_id) != 1) {
                    printf("Invalid Bus ID!\n");
                    break;
                }

                printf("Enter Seat Number: ");

                if (scanf("%d", &seat_number) != 1) {
                    printf("Invalid seat number!\n");
                    break;
                }

                if (cancel_seat(bus_id, seat_number)) {

                    printf("\nBooking cancelled successfully!\n");
                }
                else {

                    printf("\nCancellation failed!\n");
                }

                break;


            case 6:

                printf("Enter Bus ID: ");

                if (scanf("%d", &bus_id) != 1) {
                    printf("Invalid Bus ID!\n");
                    break;
                }

                {
                    int available = get_available_seats(bus_id);

                    if (available >= 0) {
                        printf("Available Seats: %d\n", available);
                    }
                    else {
                        printf("Invalid Bus ID!\n");
                    }
                }

                break;


            case 7:

                printf("\nThank you for using TravelGo!\n");
                printf("Have a safe journey!\n");
                break;


            default:

                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}