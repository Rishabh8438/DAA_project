#ifndef HOTEL_H
#define HOTEL_H

#include <stdbool.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 200
#define MAX_BOOKINGS 200
#define MAX_TASKS 200
#define MAX_ACTIVITIES 200
#define MAX_ORDERS 500

typedef enum
{
    ROOM_AVAILABLE,
    ROOM_RESERVED,
    ROOM_OCCUPIED,
    ROOM_CLEANING,
    ROOM_MAINTENANCE
} RoomStatus;

typedef enum
{
    BOOKING_RESERVED,
    BOOKING_CHECKED_IN,
    BOOKING_CHECKED_OUT,
    BOOKING_CANCELLED
} BookingStatus;

typedef enum
{
    PAYMENT_PENDING,
    PAYMENT_PAID
} PaymentStatus;

typedef struct
{
    int roomNumber;
    char type[20];
    int floor;
    int capacity;
    double price;

    bool ac;
    bool wifi;
    bool tv;
    bool breakfast;

    RoomStatus status;
} Room;

typedef struct
{
    int guestId;
    char name[60];
    char phone[20];

    int totalStays;
    double totalSpent;
} Guest;

typedef struct
{
    int bookingId;
    int guestId;
    int roomNumber;

    int adults;
    int children;
    int nights;

    int checkInHour;
    int expectedCheckOutHour;
    int actualCheckOutHour;

    double roomCharge;
    double foodCharge;
    double laundryCharge;
    double serviceCharge;
    double lateCheckoutFee;

    double discountPercent;
    double taxPercent;
    double finalAmount;

    BookingStatus status;
    PaymentStatus paymentStatus;

    char paymentMethod[20];
} Booking;

typedef struct
{
    int orderId;
    int bookingId;

    char itemName[50];

    int quantity;
    double unitPrice;
    double total;

    char category[20];
} ServiceOrder;

typedef struct
{
    int taskId;
    int roomNumber;

    int startTime;
    int endTime;
    int priority;

    bool completed;
} HousekeepingTask;

typedef struct
{
    int requestId;
    int roomNumber;

    char issue[100];

    int priority;
    bool resolved;
} MaintenanceRequest;

typedef struct
{
    char message[150];
} Activity;


/* Data */

extern Room rooms[MAX_ROOMS];
extern Guest guests[MAX_GUESTS];
extern Booking bookings[MAX_BOOKINGS];
extern ServiceOrder orders[MAX_ORDERS];

extern HousekeepingTask housekeepingTasks[MAX_TASKS];
extern MaintenanceRequest maintenanceRequests[MAX_TASKS];
extern Activity activities[MAX_ACTIVITIES];

extern int roomCount;
extern int guestCount;
extern int bookingCount;
extern int orderCount;
extern int housekeepingTaskCount;
extern int maintenanceCount;
extern int activityCount;


/* Startup */

void initializeHotelData(void);


/* Rooms */

int findRoomByNumber(int roomNumber);

bool addRoom(
    int roomNumber,
    const char type[],
    int floor,
    int capacity,
    double price,
    bool ac,
    bool wifi,
    bool tv,
    bool breakfast
);

bool deleteRoom(int roomNumber);

bool updateRoomStatus(
    int roomNumber,
    RoomStatus status
);

int countRoomsByStatus(RoomStatus status);

const char *getRoomStatusText(RoomStatus status);


/* Guests */

int findGuestById(int guestId);
int findGuestByPhone(const char phone[]);
int findGuestByName(const char name[]);


/* Booking */

bool createReservation(
    const char guestName[],
    const char phone[],
    int roomNumber,
    int adults,
    int children,
    int nights,
    int *newBookingId
);

int findBookingById(int bookingId);

int findActiveBookingByGuestName(
    const char guestName[]
);

bool checkInGuest(int bookingId);

bool checkOutGuest(
    int bookingId,
    int actualCheckoutHour
);

bool cancelReservation(int bookingId);

const char *getBookingStatusText(
    BookingStatus status
);


/* Room service */

bool addServiceOrder(
    int bookingId,
    const char itemName[],
    const char category[],
    double unitPrice,
    int quantity
);

double getBookingFoodTotal(int bookingId);
double getBookingLaundryTotal(int bookingId);
double getBookingServiceTotal(int bookingId);


/* Billing */

double calculateLateCheckoutFee(
    double roomRate,
    int actualCheckoutHour
);

double calculateFinalBill(int bookingIndex);

bool setDiscount(
    int bookingId,
    double discountPercent
);

bool markBookingPaid(
    int bookingId,
    const char paymentMethod[]
);

const char *getPaymentStatusText(
    PaymentStatus status
);


/* Housekeeping */

bool addHousekeepingTask(
    int roomNumber,
    int startTime,
    int endTime,
    int priority
);

bool completeHousekeepingTask(int taskId);


/* Maintenance */

bool addMaintenanceRequest(
    int roomNumber,
    const char issue[],
    int priority
);

bool resolveMaintenanceRequest(int requestId);


/* Reports */

double calculateOccupancyRate(void);
double calculateTotalRevenue(void);

int countActiveReservations(void);
int countPendingHousekeepingTasks(void);
int countOpenMaintenanceRequests(void);


/* Activity */

void addActivity(const char message[]);

#endif