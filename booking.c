#include <stdio.h>
#include <string.h>
#include "booking.h"

// Bus information
static Bus buses[] = {
    {101, "Orange Travels", "Hyderabad", "Vijayawada", 450, 30},
    {102, "GreenLine Travels", "Hyderabad", "Vijayawada", 550, 30},
    {103, "VRL Travels", "Hyderabad", "Bengaluru", 650, 30},
    {104, "Express Travels", "Hyderabad", "Chennai", 700, 30}
};

#define BUS_COUNT 4

// Seat booking records
static int booked[4][30] = {0};


// Find bus using ID
Bus* find_bus(int bus_id) {

    for (int i = 0; i < BUS_COUNT; i++) {

        if (buses[i].id == bus_id) {
            return &buses[i];
        }
    }

    return NULL;
}


// Get bus ticket price
int get_bus_price(int bus_id) {

    Bus* bus = find_bus(bus_id);

    if (bus == NULL) {
        return -1;
    }

    return bus->price;
}


// Find bus index
static int get_bus_index(int bus_id) {

    for (int i = 0; i < BUS_COUNT; i++) {

        if (buses[i].id == bus_id) {
            return i;
        }
    }

    return -1;
}


// Check whether seat is available
int is_seat_available(int bus_id, int seat_number) {

    int index = get_bus_index(bus_id);

    if (index == -1) {
        return 0;
    }

    if (seat_number < 1 || seat_number > 30) {
        return 0;
    }

    return booked[index][seat_number - 1] == 0;
}


// Count available seats
int get_available_seats(int bus_id) {

    int index = get_bus_index(bus_id);

    if (index == -1) {
        return -1;
    }

    int count = 0;

    for (int i = 0; i < 30; i++) {

        if (booked[index][i] == 0) {
            count++;
        }
    }

    return count;
}


// Book a seat
int book_seat(int bus_id, int seat_number) {

    int index = get_bus_index(bus_id);

    if (index == -1) {
        return 0;
    }

    if (seat_number < 1 || seat_number > 30) {
        return 0;
    }

    if (booked[index][seat_number - 1] == 1) {
        return 0;
    }

    booked[index][seat_number - 1] = 1;

    return 1;
}


// Cancel a seat
int cancel_seat(int bus_id, int seat_number) {

    int index = get_bus_index(bus_id);

    if (index == -1) {
        return 0;
    }

    if (seat_number < 1 || seat_number > 30) {
        return 0;
    }

    if (booked[index][seat_number - 1] == 0) {
        return 0;
    }

    booked[index][seat_number - 1] = 0;

    return 1;
}