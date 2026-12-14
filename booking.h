#ifndef BOOKING_H
#define BOOKING_H

// Bus information
typedef struct {
    int id;
    char name[50];
    char source[50];
    char destination[50];
    int price;
    int total_seats;
} Bus;

// Bus management functions
Bus* find_bus(int bus_id);

int get_bus_price(int bus_id);

int get_available_seats(int bus_id);

// Seat booking functions
int is_seat_available(int bus_id, int seat_number);

int book_seat(int bus_id, int seat_number);

int cancel_seat(int bus_id, int seat_number);

#endif