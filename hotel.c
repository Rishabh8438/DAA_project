#include "hotel.h"

#include <stdio.h>
#include <string.h>


Room rooms[MAX_ROOMS];
Guest guests[MAX_GUESTS];
Booking bookings[MAX_BOOKINGS];
ServiceOrder orders[MAX_ORDERS];

HousekeepingTask housekeepingTasks[MAX_TASKS];
MaintenanceRequest maintenanceRequests[MAX_TASKS];
Activity activities[MAX_ACTIVITIES];

int roomCount = 0;
int guestCount = 0;
int bookingCount = 0;
int orderCount = 0;
int housekeepingTaskCount = 0;
int maintenanceCount = 0;
int activityCount = 0;


/* --------------------------------------------------
   Initial hotel data
   -------------------------------------------------- */

void initializeHotelData(void)
{
    roomCount = 0;
    guestCount = 0;
    bookingCount = 0;
    orderCount = 0;
    housekeepingTaskCount = 0;
    maintenanceCount = 0;
    activityCount = 0;

    addRoom(101, "Single", 1, 1, 1500, true, true, true, false);
    addRoom(102, "Single", 1, 1, 1700, true, true, true, true);
    addRoom(103, "Double", 1, 2, 2400, true, true, true, true);
    addRoom(104, "Double", 1, 2, 2600, true, true, true, true);
    addRoom(105, "Deluxe", 1, 3, 3500, true, true, true, true);

    addRoom(201, "Single", 2, 1, 1800, true, true, true, false);
    addRoom(202, "Double", 2, 2, 2800, true, true, true, true);
    addRoom(203, "Deluxe", 2, 3, 3800, true, true, true, true);
    addRoom(204, "Deluxe", 2, 3, 4000, true, true, true, true);
    addRoom(205, "Suite", 2, 4, 5200, true, true, true, true);

    addRoom(301, "Single", 3, 1, 2000, true, true, true, false);
    addRoom(302, "Double", 3, 2, 3000, true, true, true, true);
    addRoom(303, "Double", 3, 2, 3200, true, true, true, true);
    addRoom(304, "Deluxe", 3, 3, 4200, true, true, true, true);
    addRoom(305, "Suite", 3, 4, 5500, true, true, true, true);

    addRoom(401, "Double", 4, 2, 3400, true, true, true, true);
    addRoom(402, "Deluxe", 4, 3, 4500, true, true, true, true);
    addRoom(403, "Deluxe", 4, 3, 4700, true, true, true, true);
    addRoom(404, "Suite", 4, 4, 6000, true, true, true, true);
    addRoom(405, "Suite", 4, 4, 6500, true, true, true, true);

    /* Demo room states */

    rooms[2].status = ROOM_OCCUPIED;
    rooms[5].status = ROOM_OCCUPIED;
    rooms[8].status = ROOM_RESERVED;
    rooms[12].status = ROOM_OCCUPIED;
    rooms[14].status = ROOM_CLEANING;
    rooms[15].status = ROOM_MAINTENANCE;
    rooms[18].status = ROOM_OCCUPIED;

    activityCount = 0;

    addActivity("Hotel management system started");
}


/* --------------------------------------------------
   Rooms
   -------------------------------------------------- */

int findRoomByNumber(int roomNumber)
{
    int i;

    for (i = 0; i < roomCount; i++)
    {
        if (rooms[i].roomNumber == roomNumber)
            return i;
    }

    return -1;
}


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
)
{
    char message[150];

    if (roomCount >= MAX_ROOMS)
        return false;

    if (findRoomByNumber(roomNumber) != -1)
        return false;

    if (
        roomNumber <= 0 ||
        floor <= 0 ||
        capacity <= 0 ||
        price <= 0
    )
    {
        return false;
    }

    rooms[roomCount].roomNumber = roomNumber;

    strncpy(
        rooms[roomCount].type,
        type,
        sizeof(rooms[roomCount].type) - 1
    );

    rooms[roomCount]
        .type[sizeof(rooms[roomCount].type) - 1] = '\0';

    rooms[roomCount].floor = floor;
    rooms[roomCount].capacity = capacity;
    rooms[roomCount].price = price;

    rooms[roomCount].ac = ac;
    rooms[roomCount].wifi = wifi;
    rooms[roomCount].tv = tv;
    rooms[roomCount].breakfast = breakfast;

    rooms[roomCount].status = ROOM_AVAILABLE;

    roomCount++;

    sprintf(
        message,
        "Room %d added to inventory",
        roomNumber
    );

    addActivity(message);

    return true;
}


bool deleteRoom(int roomNumber)
{
    int index;
    int i;

    char message[150];

    index = findRoomByNumber(roomNumber);

    if (index == -1)
        return false;

    if (
        rooms[index].status == ROOM_RESERVED ||
        rooms[index].status == ROOM_OCCUPIED
    )
    {
        return false;
    }

    for (i = index; i < roomCount - 1; i++)
        rooms[i] = rooms[i + 1];

    roomCount--;

    sprintf(
        message,
        "Room %d removed from inventory",
        roomNumber
    );

    addActivity(message);

    return true;
}


bool updateRoomStatus(
    int roomNumber,
    RoomStatus status
)
{
    int index;

    char message[150];

    index = findRoomByNumber(roomNumber);

    if (index == -1)
        return false;

    rooms[index].status = status;

    sprintf(
        message,
        "Room %d status changed to %s",
        roomNumber,
        getRoomStatusText(status)
    );

    addActivity(message);

    return true;
}


int countRoomsByStatus(RoomStatus status)
{
    int count = 0;
    int i;

    for (i = 0; i < roomCount; i++)
    {
        if (rooms[i].status == status)
            count++;
    }

    return count;
}


const char *getRoomStatusText(RoomStatus status)
{
    switch (status)
    {
        case ROOM_AVAILABLE:
            return "Available";

        case ROOM_RESERVED:
            return "Reserved";

        case ROOM_OCCUPIED:
            return "Occupied";

        case ROOM_CLEANING:
            return "Cleaning";

        case ROOM_MAINTENANCE:
            return "Maintenance";

        default:
            return "Unknown";
    }
}


/* --------------------------------------------------
   Guests
   -------------------------------------------------- */

int findGuestById(int guestId)
{
    int i;

    for (i = 0; i < guestCount; i++)
    {
        if (guests[i].guestId == guestId)
            return i;
    }

    return -1;
}


int findGuestByPhone(const char phone[])
{
    int i;

    for (i = 0; i < guestCount; i++)
    {
        if (strcmp(guests[i].phone, phone) == 0)
            return i;
    }

    return -1;
}


int findGuestByName(const char name[])
{
    int i;

    for (i = 0; i < guestCount; i++)
    {
        if (strcmp(guests[i].name, name) == 0)
            return i;
    }

    return -1;
}


/* --------------------------------------------------
   Reservations
   -------------------------------------------------- */

bool createReservation(
    const char guestName[],
    const char phone[],
    int roomNumber,
    int adults,
    int children,
    int nights,
    int *newBookingId
)
{
    int roomIndex;
    int guestIndex;
    int guestId;
    int bookingId;

    char message[150];

    if (bookingCount >= MAX_BOOKINGS)
        return false;

    if (
        guestName == NULL ||
        phone == NULL ||
        newBookingId == NULL
    )
    {
        return false;
    }

    if (
        strlen(guestName) == 0 ||
        strlen(phone) == 0 ||
        adults <= 0 ||
        children < 0 ||
        nights <= 0
    )
    {
        return false;
    }

    roomIndex = findRoomByNumber(roomNumber);

    if (roomIndex == -1)
        return false;

    if (rooms[roomIndex].status != ROOM_AVAILABLE)
        return false;

    if (
        adults + children >
        rooms[roomIndex].capacity
    )
    {
        return false;
    }

    guestIndex = findGuestByPhone(phone);

    if (guestIndex == -1)
    {
        if (guestCount >= MAX_GUESTS)
            return false;

        guestId = 1001 + guestCount;

        guests[guestCount].guestId = guestId;

        strncpy(
            guests[guestCount].name,
            guestName,
            sizeof(guests[guestCount].name) - 1
        );

        guests[guestCount]
            .name[sizeof(guests[guestCount].name) - 1] = '\0';

        strncpy(
            guests[guestCount].phone,
            phone,
            sizeof(guests[guestCount].phone) - 1
        );

        guests[guestCount]
            .phone[sizeof(guests[guestCount].phone) - 1] = '\0';

        guests[guestCount].totalStays = 0;
        guests[guestCount].totalSpent = 0;

        guestIndex = guestCount;

        guestCount++;
    }

    guestId = guests[guestIndex].guestId;

    bookingId = 5001 + bookingCount;

    bookings[bookingCount].bookingId = bookingId;
    bookings[bookingCount].guestId = guestId;
    bookings[bookingCount].roomNumber = roomNumber;

    bookings[bookingCount].adults = adults;
    bookings[bookingCount].children = children;
    bookings[bookingCount].nights = nights;

    bookings[bookingCount].checkInHour = 14;
    bookings[bookingCount].expectedCheckOutHour = 11;
    bookings[bookingCount].actualCheckOutHour = 0;

    bookings[bookingCount].roomCharge =
        rooms[roomIndex].price * nights;

    bookings[bookingCount].foodCharge = 0;
    bookings[bookingCount].laundryCharge = 0;
    bookings[bookingCount].serviceCharge = 0;
    bookings[bookingCount].lateCheckoutFee = 0;

    bookings[bookingCount].discountPercent = 0;

    /* Project tax rate */
    bookings[bookingCount].taxPercent = 12;

    bookings[bookingCount].finalAmount = 0;

    bookings[bookingCount].status =
        BOOKING_RESERVED;

    bookings[bookingCount].paymentStatus =
        PAYMENT_PENDING;

    strcpy(
        bookings[bookingCount].paymentMethod,
        "Not Selected"
    );

    bookingCount++;

    rooms[roomIndex].status =
        ROOM_RESERVED;

    *newBookingId = bookingId;

    sprintf(
        message,
        "Reservation BK-%d created for Room %d",
        bookingId,
        roomNumber
    );

    addActivity(message);

    return true;
}


int findBookingById(int bookingId)
{
    int i;

    for (i = 0; i < bookingCount; i++)
    {
        if (bookings[i].bookingId == bookingId)
            return i;
    }

    return -1;
}


int findActiveBookingByGuestName(
    const char guestName[]
)
{
    int guestIndex;
    int i;

    guestIndex =
        findGuestByName(guestName);

    if (guestIndex == -1)
        return -1;

    for (i = bookingCount - 1; i >= 0; i--)
    {
        if (
            bookings[i].guestId ==
                guests[guestIndex].guestId &&
            bookings[i].status !=
                BOOKING_CANCELLED
        )
        {
            return i;
        }
    }

    return -1;
}


bool checkInGuest(int bookingId)
{
    int bookingIndex;
    int roomIndex;

    char message[150];

    bookingIndex =
        findBookingById(bookingId);

    if (bookingIndex == -1)
        return false;

    if (
        bookings[bookingIndex].status !=
        BOOKING_RESERVED
    )
    {
        return false;
    }

    roomIndex =
        findRoomByNumber(
            bookings[bookingIndex].roomNumber
        );

    if (roomIndex == -1)
        return false;

    bookings[bookingIndex].status =
        BOOKING_CHECKED_IN;

    rooms[roomIndex].status =
        ROOM_OCCUPIED;

    sprintf(
        message,
        "BK-%d checked in to Room %d",
        bookingId,
        rooms[roomIndex].roomNumber
    );

    addActivity(message);

    return true;
}


bool checkOutGuest(
    int bookingId,
    int actualCheckoutHour
)
{
    int bookingIndex;
    int roomIndex;
    int guestIndex;

    char message[150];

    bookingIndex =
        findBookingById(bookingId);

    if (bookingIndex == -1)
        return false;

    if (
        bookings[bookingIndex].status !=
        BOOKING_CHECKED_IN
    )
    {
        return false;
    }

    if (
        actualCheckoutHour < 0 ||
        actualCheckoutHour > 23
    )
    {
        return false;
    }

    roomIndex =
        findRoomByNumber(
            bookings[bookingIndex].roomNumber
        );

    if (roomIndex == -1)
        return false;

    bookings[bookingIndex].actualCheckOutHour =
        actualCheckoutHour;

    bookings[bookingIndex].lateCheckoutFee =
        calculateLateCheckoutFee(
            rooms[roomIndex].price,
            actualCheckoutHour
        );

    bookings[bookingIndex].finalAmount =
        calculateFinalBill(bookingIndex);

    bookings[bookingIndex].status =
        BOOKING_CHECKED_OUT;

    rooms[roomIndex].status =
        ROOM_CLEANING;

    guestIndex =
        findGuestById(
            bookings[bookingIndex].guestId
        );

    if (guestIndex != -1)
    {
        guests[guestIndex].totalStays++;

        guests[guestIndex].totalSpent +=
            bookings[bookingIndex].finalAmount;
    }

    addHousekeepingTask(
        rooms[roomIndex].roomNumber,
        12,
        13,
        3
    );

    sprintf(
        message,
        "BK-%d checked out from Room %d",
        bookingId,
        rooms[roomIndex].roomNumber
    );

    addActivity(message);

    return true;
}


bool cancelReservation(int bookingId)
{
    int index;
    int roomIndex;

    char message[150];

    index = findBookingById(bookingId);

    if (index == -1)
        return false;

    if (
        bookings[index].status !=
        BOOKING_RESERVED
    )
    {
        return false;
    }

    roomIndex =
        findRoomByNumber(
            bookings[index].roomNumber
        );

    if (roomIndex != -1)
    {
        rooms[roomIndex].status =
            ROOM_AVAILABLE;
    }

    bookings[index].status =
        BOOKING_CANCELLED;

    sprintf(
        message,
        "Reservation BK-%d cancelled",
        bookingId
    );

    addActivity(message);

    return true;
}


const char *getBookingStatusText(
    BookingStatus status
)
{
    switch (status)
    {
        case BOOKING_RESERVED:
            return "Reserved";

        case BOOKING_CHECKED_IN:
            return "Checked-In";

        case BOOKING_CHECKED_OUT:
            return "Checked-Out";

        case BOOKING_CANCELLED:
            return "Cancelled";

        default:
            return "Unknown";
    }
}


/* --------------------------------------------------
   Room service / Orders
   -------------------------------------------------- */

bool addServiceOrder(
    int bookingId,
    const char itemName[],
    const char category[],
    double unitPrice,
    int quantity
)
{
    int bookingIndex;

    char message[150];

    if (orderCount >= MAX_ORDERS)
        return false;

    if (
        itemName == NULL ||
        category == NULL ||
        unitPrice <= 0 ||
        quantity <= 0
    )
    {
        return false;
    }

    bookingIndex =
        findBookingById(bookingId);

    if (bookingIndex == -1)
        return false;

    if (
        bookings[bookingIndex].status !=
            BOOKING_RESERVED &&
        bookings[bookingIndex].status !=
            BOOKING_CHECKED_IN
    )
    {
        return false;
    }

    orders[orderCount].orderId =
        1 + orderCount;

    orders[orderCount].bookingId =
        bookingId;

    strncpy(
        orders[orderCount].itemName,
        itemName,
        sizeof(orders[orderCount].itemName) - 1
    );

    orders[orderCount]
        .itemName[sizeof(orders[orderCount].itemName) - 1] = '\0';

    strncpy(
        orders[orderCount].category,
        category,
        sizeof(orders[orderCount].category) - 1
    );

    orders[orderCount]
        .category[sizeof(orders[orderCount].category) - 1] = '\0';

    orders[orderCount].unitPrice =
        unitPrice;

    orders[orderCount].quantity =
        quantity;

    orders[orderCount].total =
        unitPrice * quantity;

    orderCount++;

    bookings[bookingIndex].foodCharge =
        getBookingFoodTotal(bookingId);

    bookings[bookingIndex].laundryCharge =
        getBookingLaundryTotal(bookingId);

    bookings[bookingIndex].serviceCharge =
        getBookingServiceTotal(bookingId);

    bookings[bookingIndex].finalAmount =
        calculateFinalBill(bookingIndex);

    sprintf(
        message,
        "%s added to BK-%d",
        itemName,
        bookingId
    );

    addActivity(message);

    return true;
}


double getBookingFoodTotal(int bookingId)
{
    double total = 0;
    int i;

    for (i = 0; i < orderCount; i++)
    {
        if (
            orders[i].bookingId == bookingId &&
            strcmp(orders[i].category, "Food") == 0
        )
        {
            total += orders[i].total;
        }
    }

    return total;
}


double getBookingLaundryTotal(int bookingId)
{
    double total = 0;
    int i;

    for (i = 0; i < orderCount; i++)
    {
        if (
            orders[i].bookingId == bookingId &&
            strcmp(orders[i].category, "Laundry") == 0
        )
        {
            total += orders[i].total;
        }
    }

    return total;
}


double getBookingServiceTotal(int bookingId)
{
    double total = 0;
    int i;

    for (i = 0; i < orderCount; i++)
    {
        if (
            orders[i].bookingId == bookingId &&
            strcmp(orders[i].category, "Service") == 0
        )
        {
            total += orders[i].total;
        }
    }

    return total;
}


/* --------------------------------------------------
   Billing
   -------------------------------------------------- */

double calculateLateCheckoutFee(
    double roomRate,
    int actualCheckoutHour
)
{
    if (actualCheckoutHour <= 11)
        return 0;

    if (actualCheckoutHour <= 13)
        return 500;

    if (actualCheckoutHour <= 16)
        return roomRate * 0.25;

    if (actualCheckoutHour <= 19)
        return roomRate * 0.50;

    return roomRate;
}


double calculateFinalBill(int bookingIndex)
{
    double subtotal;
    double discount;
    double afterDiscount;
    double tax;

    if (
        bookingIndex < 0 ||
        bookingIndex >= bookingCount
    )
    {
        return 0;
    }

    subtotal =
        bookings[bookingIndex].roomCharge +
        bookings[bookingIndex].foodCharge +
        bookings[bookingIndex].laundryCharge +
        bookings[bookingIndex].serviceCharge +
        bookings[bookingIndex].lateCheckoutFee;

    discount =
        subtotal *
        bookings[bookingIndex].discountPercent /
        100.0;

    afterDiscount =
        subtotal - discount;

    tax =
        afterDiscount *
        bookings[bookingIndex].taxPercent /
        100.0;

    return afterDiscount + tax;
}


bool setDiscount(
    int bookingId,
    double discountPercent
)
{
    int index;

    index = findBookingById(bookingId);

    if (index == -1)
        return false;

    if (
        discountPercent < 0 ||
        discountPercent > 100
    )
    {
        return false;
    }

    bookings[index].discountPercent =
        discountPercent;

    bookings[index].finalAmount =
        calculateFinalBill(index);

    return true;
}


bool markBookingPaid(
    int bookingId,
    const char paymentMethod[]
)
{
    int index;

    char message[150];

    index = findBookingById(bookingId);

    if (index == -1)
        return false;

    bookings[index].paymentStatus =
        PAYMENT_PAID;

    strncpy(
        bookings[index].paymentMethod,
        paymentMethod,
        sizeof(bookings[index].paymentMethod) - 1
    );

    bookings[index]
        .paymentMethod[
            sizeof(bookings[index].paymentMethod) - 1
        ] = '\0';

    sprintf(
        message,
        "Payment received for BK-%d",
        bookingId
    );

    addActivity(message);

    return true;
}


const char *getPaymentStatusText(
    PaymentStatus status
)
{
    if (status == PAYMENT_PAID)
        return "Paid";

    return "Pending";
}


/* --------------------------------------------------
   Housekeeping
   -------------------------------------------------- */

bool addHousekeepingTask(
    int roomNumber,
    int startTime,
    int endTime,
    int priority
)
{
    int roomIndex;
    int taskId;

    char message[150];

    if (housekeepingTaskCount >= MAX_TASKS)
        return false;

    if (
        startTime < 0 ||
        endTime > 23 ||
        startTime >= endTime
    )
    {
        return false;
    }

    if (priority < 1 || priority > 3)
        return false;

    roomIndex = findRoomByNumber(roomNumber);

    if (roomIndex == -1)
        return false;

    taskId =
        housekeepingTaskCount + 1;

    housekeepingTasks[housekeepingTaskCount].taskId =
        taskId;

    housekeepingTasks[housekeepingTaskCount].roomNumber =
        roomNumber;

    housekeepingTasks[housekeepingTaskCount].startTime =
        startTime;

    housekeepingTasks[housekeepingTaskCount].endTime =
        endTime;

    housekeepingTasks[housekeepingTaskCount].priority =
        priority;

    housekeepingTasks[housekeepingTaskCount].completed =
        false;

    housekeepingTaskCount++;

    rooms[roomIndex].status =
        ROOM_CLEANING;

    sprintf(
        message,
        "Housekeeping HK-%03d added for Room %d",
        taskId,
        roomNumber
    );

    addActivity(message);

    return true;
}


bool completeHousekeepingTask(int taskId)
{
    int i;
    int roomIndex;

    char message[150];

    for (i = 0; i < housekeepingTaskCount; i++)
    {
        if (
            housekeepingTasks[i].taskId == taskId &&
            !housekeepingTasks[i].completed
        )
        {
            housekeepingTasks[i].completed = true;

            roomIndex =
                findRoomByNumber(
                    housekeepingTasks[i].roomNumber
                );

            if (roomIndex != -1)
            {
                rooms[roomIndex].status =
                    ROOM_AVAILABLE;
            }

            sprintf(
                message,
                "Housekeeping HK-%03d completed",
                taskId
            );

            addActivity(message);

            return true;
        }
    }

    return false;
}


/* --------------------------------------------------
   Maintenance
   -------------------------------------------------- */

bool addMaintenanceRequest(
    int roomNumber,
    const char issue[],
    int priority
)
{
    int roomIndex;
    int requestId;

    char message[150];

    if (maintenanceCount >= MAX_TASKS)
        return false;

    roomIndex =
        findRoomByNumber(roomNumber);

    if (
        roomIndex == -1 ||
        issue == NULL ||
        strlen(issue) == 0
    )
    {
        return false;
    }

    if (priority < 1 || priority > 3)
        return false;

    requestId =
        maintenanceCount + 1;

    maintenanceRequests[maintenanceCount].requestId =
        requestId;

    maintenanceRequests[maintenanceCount].roomNumber =
        roomNumber;

    strncpy(
        maintenanceRequests[maintenanceCount].issue,
        issue,
        sizeof(maintenanceRequests[maintenanceCount].issue) - 1
    );

    maintenanceRequests[maintenanceCount]
        .issue[
            sizeof(maintenanceRequests[maintenanceCount].issue) - 1
        ] = '\0';

    maintenanceRequests[maintenanceCount].priority =
        priority;

    maintenanceRequests[maintenanceCount].resolved =
        false;

    maintenanceCount++;

    rooms[roomIndex].status =
        ROOM_MAINTENANCE;

    sprintf(
        message,
        "Maintenance MT-%03d opened for Room %d",
        requestId,
        roomNumber
    );

    addActivity(message);

    return true;
}


bool resolveMaintenanceRequest(int requestId)
{
    int i;
    int roomIndex;

    char message[150];

    for (i = 0; i < maintenanceCount; i++)
    {
        if (
            maintenanceRequests[i].requestId ==
                requestId &&
            !maintenanceRequests[i].resolved
        )
        {
            maintenanceRequests[i].resolved =
                true;

            roomIndex =
                findRoomByNumber(
                    maintenanceRequests[i].roomNumber
                );

            if (roomIndex != -1)
            {
                rooms[roomIndex].status =
                    ROOM_AVAILABLE;
            }

            sprintf(
                message,
                "Maintenance MT-%03d resolved",
                requestId
            );

            addActivity(message);

            return true;
        }
    }

    return false;
}


/* --------------------------------------------------
   Reports
   -------------------------------------------------- */

double calculateOccupancyRate(void)
{
    if (roomCount == 0)
        return 0;

    return
        ((double)countRoomsByStatus(ROOM_OCCUPIED) /
         roomCount) * 100.0;
}


double calculateTotalRevenue(void)
{
    double total = 0;
    int i;

    for (i = 0; i < bookingCount; i++)
    {
        if (
            bookings[i].paymentStatus ==
            PAYMENT_PAID
        )
        {
            total += bookings[i].finalAmount;
        }
    }

    return total;
}


int countActiveReservations(void)
{
    int count = 0;
    int i;

    for (i = 0; i < bookingCount; i++)
    {
        if (
            bookings[i].status == BOOKING_RESERVED ||
            bookings[i].status == BOOKING_CHECKED_IN
        )
        {
            count++;
        }
    }

    return count;
}


int countPendingHousekeepingTasks(void)
{
    int count = 0;
    int i;

    for (i = 0; i < housekeepingTaskCount; i++)
    {
        if (!housekeepingTasks[i].completed)
            count++;
    }

    return count;
}


int countOpenMaintenanceRequests(void)
{
    int count = 0;
    int i;

    for (i = 0; i < maintenanceCount; i++)
    {
        if (!maintenanceRequests[i].resolved)
            count++;
    }

    return count;
}


/* --------------------------------------------------
   Activity log
   -------------------------------------------------- */

void addActivity(const char message[])
{
    int i;

    if (message == NULL)
        return;

    if (activityCount >= MAX_ACTIVITIES)
    {
        for (i = 1; i < MAX_ACTIVITIES; i++)
            activities[i - 1] = activities[i];

        activityCount =
            MAX_ACTIVITIES - 1;
    }

    strncpy(
        activities[activityCount].message,
        message,
        sizeof(activities[activityCount].message) - 1
    );

    activities[activityCount]
        .message[
            sizeof(activities[activityCount].message) - 1
        ] = '\0';

    activityCount++;
}