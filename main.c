#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hotel.h"
#include "algorithms.h"


#define ID_LOGIN             1

#define ID_ROOMS            10
#define ID_RESERVATIONS     11
#define ID_CHECKINOUT       12
#define ID_SERVICE          13
#define ID_GUESTS           14
#define ID_HOUSEKEEPING     15
#define ID_MAINTENANCE      16
#define ID_REPORTS          17
#define ID_ANALYSIS         18
#define ID_REFRESH          19
#define ID_LOGOUT           20
#define ID_EXIT             21
#define ID_BACK             22

#define ID_ROOM_SEARCH      100
#define ID_ROOM_SORT        101
#define ID_ROOM_AVAILABLE   102
#define ID_ROOM_ALL         103
#define ID_ROOM_ADD         104
#define ID_ROOM_STATUS      105
#define ID_ROOM_DELETE      106

#define ID_RES_CREATE       200
#define ID_REC_FIND         201
#define ID_RES_CANCEL       202

#define ID_FIND_CHECKIN     300
#define ID_DO_CHECKIN       301
#define ID_FIND_CHECKOUT    302
#define ID_DO_CHECKOUT      303
#define ID_FIND_BILL        304
#define ID_APPLY_DISCOUNT   305
#define ID_MARK_PAID        306

#define ID_SERVICE_ADD      400
#define ID_SERVICE_HISTORY  401

#define ID_GUEST_SEARCH     500

#define ID_HK_ADD           600
#define ID_HK_COMPLETE      601
#define ID_HK_OPTIMIZE      602

#define ID_MT_ADD           700
#define ID_MT_RESOLVE       701


HINSTANCE appInstance;

HWND loginWindow = NULL;
HWND mainWindow = NULL;
HWND childWindow = NULL;

HWND usernameBox;
HWND passwordBox;

HWND totalCard;
HWND availableCard;
HWND reservedCard;
HWND occupiedCard;
HWND cleaningCard;
HWND maintenanceCard;
HWND activityBox;


/* Room screen */

HWND roomList;
HWND roomSearch;

HWND newRoomNo;
HWND newRoomType;
HWND newRoomFloor;
HWND newRoomCapacity;
HWND newRoomPrice;

HWND statusRoom;
HWND statusType;
HWND deleteRoomField;


/* Reservation */

HWND resName;
HWND resPhone;
HWND resRoom;
HWND resAdults;
HWND resChildren;
HWND resNights;

HWND recType;
HWND recGuests;
HWND recBudget;

HWND cancelBooking;


/* Check in/out */

HWND checkInId;
HWND checkInInfo;

HWND checkOutId;
HWND checkoutHour;
HWND checkOutInfo;


/* Billing */

HWND billBookingId;
HWND billGuestName;
HWND billInfo;
HWND discountField;
HWND paymentMethod;


/* Room service */

HWND serviceBooking;
HWND serviceItem;
HWND serviceQuantity;
HWND serviceInfo;


/* Guests */

HWND guestSearch;
HWND guestList;


/* Housekeeping */

HWND hkRoom;
HWND hkStart;
HWND hkEnd;
HWND hkPriority;
HWND hkTaskId;
HWND hkList;


/* Maintenance */

HWND mtRoom;
HWND mtIssue;
HWND mtPriority;
HWND mtResolveId;
HWND mtList;


/* Theme */

COLORREF backgroundColor =
    RGB(225, 234, 244);

COLORREF textColor =
    RGB(28, 45, 64);

HBRUSH backgroundBrush;


/* --------------------------------------------------
   Window procedures
   -------------------------------------------------- */

LRESULT CALLBACK LoginProcedure(
    HWND, UINT, WPARAM, LPARAM
);

LRESULT CALLBACK MainProcedure(
    HWND, UINT, WPARAM, LPARAM
);

LRESULT CALLBACK ChildProcedure(
    HWND, UINT, WPARAM, LPARAM
);


/* --------------------------------------------------
   Small UI helpers
   -------------------------------------------------- */

void info(
    HWND parent,
    const char *text,
    const char *title
)
{
    MessageBox(
        parent,
        text,
        title,
        MB_OK | MB_ICONINFORMATION
    );
}


void errorBox(
    HWND parent,
    const char *text,
    const char *title
)
{
    MessageBox(
        parent,
        text,
        title,
        MB_OK | MB_ICONERROR
    );
}


HWND label(
    HWND parent,
    const char *text,
    int x,
    int y,
    int w,
    int h
)
{
    return CreateWindow(
        "STATIC",
        text,
        WS_VISIBLE | WS_CHILD,
        x, y, w, h,
        parent,
        NULL,
        appInstance,
        NULL
    );
}


HWND editBox(
    HWND parent,
    int x,
    int y,
    int w
)
{
    return CreateWindow(
        "EDIT",
        "",
        WS_VISIBLE |
        WS_CHILD |
        WS_BORDER |
        ES_AUTOHSCROLL,
        x, y, w, 28,
        parent,
        NULL,
        appInstance,
        NULL
    );
}


HWND button(
    HWND parent,
    const char *text,
    int id,
    int x,
    int y,
    int w,
    int h
)
{
    return CreateWindow(
        "BUTTON",
        text,
        WS_VISIBLE |
        WS_CHILD |
        BS_MULTILINE,
        x, y, w, h,
        parent,
        (HMENU)(INT_PTR)id,
        appInstance,
        NULL
    );
}


HWND comboBox(
    HWND parent,
    int x,
    int y,
    int w
)
{
    return CreateWindow(
        "COMBOBOX",
        "",
        WS_VISIBLE |
        WS_CHILD |
        CBS_DROPDOWNLIST,
        x, y, w, 180,
        parent,
        NULL,
        appInstance,
        NULL
    );
}


int readInt(HWND box)
{
    char text[40];

    GetWindowText(
        box,
        text,
        sizeof(text)
    );

    return atoi(text);
}


double readDouble(HWND box)
{
    char text[40];

    GetWindowText(
        box,
        text,
        sizeof(text)
    );

    return atof(text);
}


/* --------------------------------------------------
   Dashboard
   -------------------------------------------------- */

void refreshDashboard(void)
{
    char text[80];
    char activity[1800];

    int i;
    int start;

    if (mainWindow == NULL)
        return;

    sprintf(
        text,
        "TOTAL ROOMS\r\n%d",
        roomCount
    );
    SetWindowText(totalCard, text);

    sprintf(
        text,
        "AVAILABLE\r\n%d",
        countRoomsByStatus(ROOM_AVAILABLE)
    );
    SetWindowText(availableCard, text);

    sprintf(
        text,
        "RESERVED\r\n%d",
        countRoomsByStatus(ROOM_RESERVED)
    );
    SetWindowText(reservedCard, text);

    sprintf(
        text,
        "OCCUPIED\r\n%d",
        countRoomsByStatus(ROOM_OCCUPIED)
    );
    SetWindowText(occupiedCard, text);

    sprintf(
        text,
        "CLEANING\r\n%d",
        countRoomsByStatus(ROOM_CLEANING)
    );
    SetWindowText(cleaningCard, text);

    sprintf(
        text,
        "MAINTENANCE\r\n%d",
        countRoomsByStatus(ROOM_MAINTENANCE)
    );
    SetWindowText(maintenanceCard, text);


    activity[0] = '\0';

    start = activityCount - 6;

    if (start < 0)
        start = 0;

    for (i = start; i < activityCount; i++)
    {
        strcat(activity, "- ");
        strcat(activity, activities[i].message);
        strcat(activity, "\r\n");
    }

    SetWindowText(
        activityBox,
        activity
    );
}


void openDashboard(void)
{
    mainWindow = CreateWindow(
        "HotelMainClass",
        "Hotel Operations Management System",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1140,
        780,
        NULL,
        NULL,
        appInstance,
        NULL
    );

    label(
        mainWindow,
        "HOTEL OPERATIONS",
        50, 25, 300, 30
    );

    label(
        mainWindow,
        "Management Dashboard",
        50, 58, 250, 22
    );

    button(
        mainWindow,
        "REFRESH",
        ID_REFRESH,
        940, 28, 120, 38
    );


    label(
        mainWindow,
        "ROOM OVERVIEW",
        50, 105, 200, 25
    );

    totalCard =
        button(
            mainWindow,
            "",
            0,
            50, 140, 310, 68
        );

    availableCard =
        button(
            mainWindow,
            "",
            0,
            390, 140, 310, 68
        );

    reservedCard =
        button(
            mainWindow,
            "",
            0,
            730, 140, 310, 68
        );

    occupiedCard =
        button(
            mainWindow,
            "",
            0,
            50, 225, 310, 68
        );

    cleaningCard =
        button(
            mainWindow,
            "",
            0,
            390, 225, 310, 68
        );

    maintenanceCard =
        button(
            mainWindow,
            "",
            0,
            730, 225, 310, 68
        );


    label(
        mainWindow,
        "HOTEL OPERATIONS",
        50, 325, 220, 25
    );

    button(
        mainWindow,
        "ROOMS",
        ID_ROOMS,
        50, 360, 200, 52
    );

    button(
        mainWindow,
        "RESERVATIONS",
        ID_RESERVATIONS,
        270, 360, 200, 52
    );

    button(
        mainWindow,
        "CHECK-IN / OUT",
        ID_CHECKINOUT,
        490, 360, 200, 52
    );

    button(
        mainWindow,
        "ROOM SERVICE",
        ID_SERVICE,
        710, 360, 200, 52
    );

    button(
        mainWindow,
        "GUESTS",
        ID_GUESTS,
        50, 430, 200, 52
    );

    button(
        mainWindow,
        "HOUSEKEEPING",
        ID_HOUSEKEEPING,
        270, 430, 200, 52
    );

    button(
        mainWindow,
        "MAINTENANCE",
        ID_MAINTENANCE,
        490, 430, 200, 52
    );

    button(
        mainWindow,
        "REPORTS",
        ID_REPORTS,
        710, 430, 200, 52
    );

    button(
        mainWindow,
        "SYSTEM ANALYSIS",
        ID_ANALYSIS,
        930, 360, 150, 122
    );


    label(
        mainWindow,
        "RECENT ACTIVITY",
        50, 530, 200, 25
    );

    activityBox =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL,
            50, 560, 760, 100,
            mainWindow,
            NULL,
            appInstance,
            NULL
        );

    button(
        mainWindow,
        "LOGOUT",
        ID_LOGOUT,
        835, 590, 105, 40
    );

    button(
        mainWindow,
        "EXIT",
        ID_EXIT,
        955, 590, 105, 40
    );

    refreshDashboard();

    ShowWindow(
        mainWindow,
        SW_SHOW
    );
}


/* --------------------------------------------------
   Login
   -------------------------------------------------- */

void openLogin(void)
{
    loginWindow =
        CreateWindow(
            "HotelLoginClass",
            "Hotel Operations - Login",
            WS_OVERLAPPED |
            WS_CAPTION |
            WS_SYSMENU,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            520,
            400,
            NULL,
            NULL,
            appInstance,
            NULL
        );

    label(
        loginWindow,
        "HOTEL OPERATIONS",
        155, 40, 220, 30
    );

    label(
        loginWindow,
        "Management Console",
        170, 75, 200, 25
    );

    label(
        loginWindow,
        "Username",
        90, 130, 100, 25
    );

    usernameBox =
        editBox(
            loginWindow,
            90, 155, 330
        );

    label(
        loginWindow,
        "Password",
        90, 205, 100, 25
    );

    passwordBox =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_PASSWORD,
            90, 230, 330, 28,
            loginWindow,
            NULL,
            appInstance,
            NULL
        );

    button(
        loginWindow,
        "SIGN IN",
        ID_LOGIN,
        90, 290, 330, 40
    );

    label(
        loginWindow,
        "Demo: admin / admin123",
        165, 345, 210, 20
    );

    ShowWindow(
        loginWindow,
        SW_SHOW
    );
}


/* --------------------------------------------------
   Child screen helpers
   -------------------------------------------------- */

void prepareChild(
    const char *title,
    int width,
    int height
)
{
    ShowWindow(
        mainWindow,
        SW_HIDE
    );

    childWindow =
        CreateWindow(
            "HotelChildClass",
            title,
            WS_OVERLAPPEDWINDOW,
            150, 60,
            width, height,
            NULL,
            NULL,
            appInstance,
            NULL
        );

    button(
        childWindow,
        "< BACK",
        ID_BACK,
        25, 18, 110, 32
    );

    ShowWindow(
        childWindow,
        SW_SHOW
    );
}


void backToDashboard(void)
{
    if (childWindow != NULL)
    {
        DestroyWindow(childWindow);
        childWindow = NULL;
    }

    ShowWindow(
        mainWindow,
        SW_SHOW
    );

    refreshDashboard();

    SetForegroundWindow(
        mainWindow
    );
}


/* --------------------------------------------------
   Room Management
   -------------------------------------------------- */

void showRooms(int availableOnly)
{
    char output[12000];

    int i;

    strcpy(
        output,
        "ROOM    TYPE        FLOOR   CAPACITY   RATE/NIGHT       STATUS\r\n"
        "----------------------------------------------------------------------------\r\n"
    );

    for (i = 0; i < roomCount; i++)
    {
        char line[250];

        if (
            availableOnly &&
            rooms[i].status != ROOM_AVAILABLE
        )
        {
            continue;
        }

        sprintf(
            line,
            "%-7d %-11s %-7d %-10d Rs.%-14.2f %s\r\n",
            rooms[i].roomNumber,
            rooms[i].type,
            rooms[i].floor,
            rooms[i].capacity,
            rooms[i].price,
            getRoomStatusText(
                rooms[i].status
            )
        );

        strcat(
            output,
            line
        );
    }

    SetWindowText(
        roomList,
        output
    );
}


void openRooms(void)
{
    prepareChild(
        "Room Management",
        1080,
        730
    );

    label(
        childWindow,
        "ROOM MANAGEMENT",
        25, 70, 250, 30
    );

    label(
        childWindow,
        "Room No.",
        25, 120, 75, 25
    );

    roomSearch =
        editBox(
            childWindow,
            100, 115, 100
        );

    button(
        childWindow,
        "SEARCH",
        ID_ROOM_SEARCH,
        215, 115, 90, 30
    );

    button(
        childWindow,
        "SORT PRICE",
        ID_ROOM_SORT,
        320, 115, 110, 30
    );

    button(
        childWindow,
        "AVAILABLE",
        ID_ROOM_AVAILABLE,
        445, 115, 105, 30
    );

    button(
        childWindow,
        "SHOW ALL",
        ID_ROOM_ALL,
        565, 115, 95, 30
    );

    roomList =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL |
            WS_HSCROLL,
            25, 165, 680, 440,
            childWindow,
            NULL,
            appInstance,
            NULL
        );


    label(
        childWindow,
        "ADD ROOM",
        750, 75, 150, 25
    );

    label(childWindow, "Room No.", 750, 120, 80, 25);
    newRoomNo = editBox(childWindow, 840, 115, 150);

    label(childWindow, "Type", 750, 160, 80, 25);

    newRoomType =
        comboBox(
            childWindow,
            840, 155, 150
        );

    SendMessage(newRoomType, CB_ADDSTRING, 0, (LPARAM)"Single");
    SendMessage(newRoomType, CB_ADDSTRING, 0, (LPARAM)"Double");
    SendMessage(newRoomType, CB_ADDSTRING, 0, (LPARAM)"Deluxe");
    SendMessage(newRoomType, CB_ADDSTRING, 0, (LPARAM)"Suite");
    SendMessage(newRoomType, CB_SETCURSEL, 0, 0);

    label(childWindow, "Floor", 750, 200, 80, 25);
    newRoomFloor = editBox(childWindow, 840, 195, 150);

    label(childWindow, "Capacity", 750, 240, 80, 25);
    newRoomCapacity = editBox(childWindow, 840, 235, 150);

    label(childWindow, "Rate", 750, 280, 80, 25);
    newRoomPrice = editBox(childWindow, 840, 275, 150);

    button(
        childWindow,
        "ADD ROOM",
        ID_ROOM_ADD,
        840, 315, 150, 34
    );


    label(
        childWindow,
        "CHANGE STATUS",
        750, 390, 160, 25
    );

    statusRoom =
        editBox(
            childWindow,
            750, 425, 100
        );

    statusType =
        comboBox(
            childWindow,
            865, 425, 125
        );

    SendMessage(statusType, CB_ADDSTRING, 0, (LPARAM)"Available");
    SendMessage(statusType, CB_ADDSTRING, 0, (LPARAM)"Reserved");
    SendMessage(statusType, CB_ADDSTRING, 0, (LPARAM)"Occupied");
    SendMessage(statusType, CB_ADDSTRING, 0, (LPARAM)"Cleaning");
    SendMessage(statusType, CB_ADDSTRING, 0, (LPARAM)"Maintenance");
    SendMessage(statusType, CB_SETCURSEL, 0, 0);

    button(
        childWindow,
        "UPDATE",
        ID_ROOM_STATUS,
        865, 465, 125, 32
    );


    label(
        childWindow,
        "DELETE ROOM",
        750, 535, 150, 25
    );

    deleteRoomField =
        editBox(
            childWindow,
            750, 570, 100
        );

    button(
        childWindow,
        "DELETE",
        ID_ROOM_DELETE,
        865, 570, 125, 30
    );

    showRooms(0);
}


/* --------------------------------------------------
   Reservations
   -------------------------------------------------- */

void openReservations(void)
{
    prepareChild(
        "Reservations",
        880,
        650
    );

    label(
        childWindow,
        "NEW RESERVATION",
        35, 75, 250, 30
    );

    label(childWindow, "Guest Name", 40, 130, 110, 25);
    resName = editBox(childWindow, 160, 125, 240);

    label(childWindow, "Phone", 40, 170, 110, 25);
    resPhone = editBox(childWindow, 160, 165, 240);

    label(childWindow, "Room No.", 40, 210, 110, 25);
    resRoom = editBox(childWindow, 160, 205, 240);

    label(childWindow, "Adults", 40, 250, 110, 25);
    resAdults = editBox(childWindow, 160, 245, 240);

    label(childWindow, "Children", 40, 290, 110, 25);
    resChildren = editBox(childWindow, 160, 285, 240);

    label(childWindow, "Nights", 40, 330, 110, 25);
    resNights = editBox(childWindow, 160, 325, 240);

    button(
        childWindow,
        "CREATE BOOKING",
        ID_RES_CREATE,
        160, 375, 240, 38
    );


    label(
        childWindow,
        "ROOM RECOMMENDATION",
        475, 75, 280, 30
    );

    label(childWindow, "Type", 475, 135, 90, 25);

    recType =
        comboBox(
            childWindow,
            580, 130, 180
        );

    SendMessage(recType, CB_ADDSTRING, 0, (LPARAM)"Single");
    SendMessage(recType, CB_ADDSTRING, 0, (LPARAM)"Double");
    SendMessage(recType, CB_ADDSTRING, 0, (LPARAM)"Deluxe");
    SendMessage(recType, CB_ADDSTRING, 0, (LPARAM)"Suite");
    SendMessage(recType, CB_SETCURSEL, 0, 0);

    label(childWindow, "Guests", 475, 180, 90, 25);
    recGuests = editBox(childWindow, 580, 175, 180);

    label(childWindow, "Budget", 475, 225, 90, 25);
    recBudget = editBox(childWindow, 580, 220, 180);

    button(
        childWindow,
        "FIND ROOM",
        ID_REC_FIND,
        580, 265, 180, 36
    );


    label(
        childWindow,
        "CANCEL BOOKING",
        475, 365, 200, 25
    );

    label(childWindow, "Booking ID", 475, 410, 90, 25);

    cancelBooking =
        editBox(
            childWindow,
            580, 405, 180
        );

    button(
        childWindow,
        "CANCEL",
        ID_RES_CANCEL,
        580, 450, 180, 34
    );
}


/* --------------------------------------------------
   Booking details helper
   -------------------------------------------------- */

void makeBookingInfo(
    int index,
    char output[]
)
{
    int guestIndex;
    int roomIndex;

    if (
        index < 0 ||
        index >= bookingCount
    )
    {
        strcpy(
            output,
            "Booking not found."
        );

        return;
    }

    guestIndex =
        findGuestById(
            bookings[index].guestId
        );

    roomIndex =
        findRoomByNumber(
            bookings[index].roomNumber
        );

    sprintf(
        output,
        "Booking ID : BK-%d\r\n"
        "Guest      : %s\r\n"
        "Room       : %d - %s\r\n"
        "Nights     : %d\r\n"
        "Status     : %s\r\n"
        "Room Charge: Rs. %.2f",
        bookings[index].bookingId,
        guestIndex >= 0 ?
            guests[guestIndex].name : "-",
        bookings[index].roomNumber,
        roomIndex >= 0 ?
            rooms[roomIndex].type : "-",
        bookings[index].nights,
        getBookingStatusText(
            bookings[index].status
        ),
        bookings[index].roomCharge
    );
}


/* --------------------------------------------------
   Check-In / Checkout / Billing
   -------------------------------------------------- */

void showBill(int index)
{
    char output[3000];

    int guestIndex;

    double subtotal;
    double discountAmount;
    double afterDiscount;
    double tax;

    if (
        index < 0 ||
        index >= bookingCount
    )
    {
        SetWindowText(
            billInfo,
            "Booking not found."
        );

        return;
    }

    guestIndex =
        findGuestById(
            bookings[index].guestId
        );

    bookings[index].foodCharge =
        getBookingFoodTotal(
            bookings[index].bookingId
        );

    bookings[index].laundryCharge =
        getBookingLaundryTotal(
            bookings[index].bookingId
        );

    bookings[index].serviceCharge =
        getBookingServiceTotal(
            bookings[index].bookingId
        );

    subtotal =
        bookings[index].roomCharge +
        bookings[index].foodCharge +
        bookings[index].laundryCharge +
        bookings[index].serviceCharge +
        bookings[index].lateCheckoutFee;

    discountAmount =
        subtotal *
        bookings[index].discountPercent /
        100.0;

    afterDiscount =
        subtotal - discountAmount;

    tax =
        afterDiscount *
        bookings[index].taxPercent /
        100.0;

    bookings[index].finalAmount =
        afterDiscount + tax;

    sprintf(
        output,
        "FINAL BILL\r\n"
        "================================================\r\n"
        "Booking ID        : BK-%d\r\n"
        "Guest             : %s\r\n"
        "Room              : %d\r\n"
        "Nights            : %d\r\n"
        "Booking Status    : %s\r\n\r\n"

        "Room Charges      : Rs. %.2f\r\n"
        "Food Orders       : Rs. %.2f\r\n"
        "Laundry           : Rs. %.2f\r\n"
        "Guest Services    : Rs. %.2f\r\n"
        "Late Checkout     : Rs. %.2f\r\n"
        "------------------------------------------------\r\n"
        "Subtotal          : Rs. %.2f\r\n"
        "Discount (%.2f%%) : - Rs. %.2f\r\n"
        "After Discount    : Rs. %.2f\r\n"
        "Tax (%.2f%%)      : Rs. %.2f\r\n"
        "================================================\r\n"
        "FINAL AMOUNT      : Rs. %.2f\r\n\r\n"
        "Payment Status    : %s\r\n"
        "Payment Method    : %s",
        bookings[index].bookingId,
        guestIndex >= 0 ?
            guests[guestIndex].name : "-",
        bookings[index].roomNumber,
        bookings[index].nights,
        getBookingStatusText(
            bookings[index].status
        ),
        bookings[index].roomCharge,
        bookings[index].foodCharge,
        bookings[index].laundryCharge,
        bookings[index].serviceCharge,
        bookings[index].lateCheckoutFee,
        subtotal,
        bookings[index].discountPercent,
        discountAmount,
        afterDiscount,
        bookings[index].taxPercent,
        tax,
        bookings[index].finalAmount,
        getPaymentStatusText(
            bookings[index].paymentStatus
        ),
        bookings[index].paymentMethod
    );

    SetWindowText(
        billInfo,
        output
    );
}


void openCheckInOut(void)
{
    prepareChild(
        "Check-In, Check-Out & Billing",
        1080,
        730
    );

    label(
        childWindow,
        "CHECK-IN",
        30, 75, 180, 25
    );

    label(
        childWindow,
        "Booking ID",
        30, 115, 90, 25
    );

    checkInId =
        editBox(
            childWindow,
            125, 110, 130
        );

    button(
        childWindow,
        "FIND",
        ID_FIND_CHECKIN,
        270, 110, 80, 30
    );

    checkInInfo =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY,
            30, 155, 320, 145,
            childWindow,
            NULL,
            appInstance,
            NULL
        );

    button(
        childWindow,
        "CHECK-IN",
        ID_DO_CHECKIN,
        125, 315, 130, 34
    );


    label(
        childWindow,
        "CHECK-OUT",
        30, 400, 180, 25
    );

    label(
        childWindow,
        "Booking ID",
        30, 440, 90, 25
    );

    checkOutId =
        editBox(
            childWindow,
            125, 435, 130
        );

    button(
        childWindow,
        "FIND",
        ID_FIND_CHECKOUT,
        270, 435, 80, 30
    );

    checkOutInfo =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY,
            30, 480, 320, 100,
            childWindow,
            NULL,
            appInstance,
            NULL
        );

    label(
        childWindow,
        "Checkout Hour",
        30, 600, 100, 25
    );

    checkoutHour =
        editBox(
            childWindow,
            135, 595, 120
        );

    button(
        childWindow,
        "CHECK-OUT",
        ID_DO_CHECKOUT,
        270, 595, 100, 32
    );


    /* Billing */

    label(
        childWindow,
        "BILLING",
        405, 75, 200, 25
    );

    label(
        childWindow,
        "Booking ID",
        405, 115, 90, 25
    );

    billBookingId =
        editBox(
            childWindow,
            500, 110, 130
        );

    label(
        childWindow,
        "OR Guest Name",
        650, 115, 105, 25
    );

    billGuestName =
        editBox(
            childWindow,
            760, 110, 180
        );

    button(
        childWindow,
        "FIND BILL",
        ID_FIND_BILL,
        950, 110, 90, 30
    );

    billInfo =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL,
            405, 155, 635, 355,
            childWindow,
            NULL,
            appInstance,
            NULL
        );

    label(
        childWindow,
        "Discount %",
        405, 535, 90, 25
    );

    discountField =
        editBox(
            childWindow,
            500, 530, 100
        );

    button(
        childWindow,
        "CALCULATE",
        ID_APPLY_DISCOUNT,
        615, 530, 110, 30
    );


    label(
        childWindow,
        "Payment",
        405, 585, 80, 25
    );

    paymentMethod =
        comboBox(
            childWindow,
            500, 580, 140
        );

    SendMessage(paymentMethod, CB_ADDSTRING, 0, (LPARAM)"Cash");
    SendMessage(paymentMethod, CB_ADDSTRING, 0, (LPARAM)"UPI");
    SendMessage(paymentMethod, CB_ADDSTRING, 0, (LPARAM)"Card");
    SendMessage(paymentMethod, CB_SETCURSEL, 0, 0);

    button(
        childWindow,
        "MARK PAID",
        ID_MARK_PAID,
        655, 580, 120, 32
    );
}


/* --------------------------------------------------
   Room Service
   -------------------------------------------------- */

typedef struct
{
    const char *name;
    const char *category;
    double price;
} MenuItem;


MenuItem menu[] =
{
    {"Tea / Coffee", "Food", 80},
    {"Breakfast", "Food", 250},
    {"Veg Sandwich", "Food", 180},
    {"Burger", "Food", 220},
    {"Pasta", "Food", 300},
    {"Veg Thali", "Food", 350},
    {"Paneer Meal", "Food", 450},
    {"Soft Drink", "Food", 100},
    {"Water Bottle", "Food", 40},

    {"Laundry - Shirt", "Laundry", 80},
    {"Laundry - Trousers", "Laundry", 100},
    {"Laundry - Suit", "Laundry", 250},
    {"Laundry - Jacket", "Laundry", 200},

    {"Extra Bed", "Service", 800},
    {"Airport Pickup", "Service", 1200},
    {"Airport Drop", "Service", 1200},
    {"Room Decoration", "Service", 1500}
};

#define MENU_COUNT 17


void showOrderHistory(int bookingId)
{
    char output[5000];

    int i;
    int found = 0;

    double total = 0;

    strcpy(
        output,
        "ORDER HISTORY\r\n"
        "================================================\r\n"
    );

    for (i = 0; i < orderCount; i++)
    {
        if (
            orders[i].bookingId ==
            bookingId
        )
        {
            char line[250];

            sprintf(
                line,
                "%-24s  %d x Rs. %.2f = Rs. %.2f\r\n",
                orders[i].itemName,
                orders[i].quantity,
                orders[i].unitPrice,
                orders[i].total
            );

            strcat(output, line);

            total += orders[i].total;

            found = 1;
        }
    }

    if (!found)
    {
        strcat(
            output,
            "\r\nNo orders added yet."
        );
    }
    else
    {
        char line[100];

        sprintf(
            line,
            "\r\nTOTAL EXTRA SERVICES: Rs. %.2f",
            total
        );

        strcat(output, line);
    }

    SetWindowText(
        serviceInfo,
        output
    );
}


void openRoomService(void)
{
    int i;

    prepareChild(
        "Room Service",
        850,
        650
    );

    label(
        childWindow,
        "ROOM SERVICE & GUEST SERVICES",
        35, 75, 350, 30
    );

    label(
        childWindow,
        "Booking ID",
        40, 130, 90, 25
    );

    serviceBooking =
        editBox(
            childWindow,
            135, 125, 130
        );

    label(
        childWindow,
        "Select Item",
        40, 175, 90, 25
    );

    serviceItem =
        comboBox(
            childWindow,
            135, 170, 280
        );

    for (i = 0; i < MENU_COUNT; i++)
    {
        char item[100];

        sprintf(
            item,
            "%s - Rs. %.0f",
            menu[i].name,
            menu[i].price
        );

        SendMessage(
            serviceItem,
            CB_ADDSTRING,
            0,
            (LPARAM)item
        );
    }

    SendMessage(
        serviceItem,
        CB_SETCURSEL,
        0,
        0
    );

    label(
        childWindow,
        "Quantity",
        40, 220, 90, 25
    );

    serviceQuantity =
        editBox(
            childWindow,
            135, 215, 100
        );

    button(
        childWindow,
        "ADD ORDER",
        ID_SERVICE_ADD,
        255, 215, 160, 32
    );

    button(
        childWindow,
        "VIEW ORDERS",
        ID_SERVICE_HISTORY,
        435, 215, 150, 32
    );


    label(
        childWindow,
        "MENU",
        470, 80, 100, 25
    );

    label(
        childWindow,
        "Tea / Coffee        Rs. 80\r\n"
        "Breakfast           Rs. 250\r\n"
        "Veg Sandwich        Rs. 180\r\n"
        "Burger              Rs. 220\r\n"
        "Pasta               Rs. 300\r\n"
        "Veg Thali           Rs. 350\r\n"
        "Paneer Meal         Rs. 450\r\n"
        "Soft Drink          Rs. 100\r\n"
        "Water Bottle        Rs. 40\r\n\r\n"
        "Laundry Shirt       Rs. 80\r\n"
        "Laundry Trousers    Rs. 100\r\n"
        "Laundry Suit        Rs. 250\r\n"
        "Laundry Jacket      Rs. 200\r\n\r\n"
        "Extra Bed           Rs. 800\r\n"
        "Airport Pickup      Rs. 1200\r\n"
        "Airport Drop        Rs. 1200\r\n"
        "Room Decoration     Rs. 1500",
        470, 115, 310, 390
    );


    serviceInfo =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL,
            40, 285, 375, 260,
            childWindow,
            NULL,
            appInstance,
            NULL
        );
}


/* --------------------------------------------------
   Guests
   -------------------------------------------------- */

void showGuests(const char *search)
{
    char output[7000];

    int i;

    strcpy(
        output,
        "GUEST ID     NAME                     PHONE             STAYS     SPENT\r\n"
        "----------------------------------------------------------------------------\r\n"
    );

    for (i = 0; i < guestCount; i++)
    {
        char line[250];

        if (
            search != NULL &&
            strlen(search) > 0 &&
            kmpStringSearch(
                guests[i].name,
                search
            ) == -1
        )
        {
            continue;
        }

        sprintf(
            line,
            "GST-%04d     %-24s %-17s %-9d Rs. %.2f\r\n",
            guests[i].guestId,
            guests[i].name,
            guests[i].phone,
            guests[i].totalStays,
            guests[i].totalSpent
        );

        strcat(output, line);
    }

    SetWindowText(
        guestList,
        output
    );
}


void openGuests(void)
{
    prepareChild(
        "Guest Management",
        850,
        600
    );

    label(
        childWindow,
        "GUEST MANAGEMENT",
        35, 75, 250, 30
    );

    label(
        childWindow,
        "Search Name",
        35, 125, 100, 25
    );

    guestSearch =
        editBox(
            childWindow,
            140, 120, 220
        );

    button(
        childWindow,
        "SEARCH",
        ID_GUEST_SEARCH,
        375, 120, 100, 30
    );

    guestList =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL,
            35, 170, 750, 340,
            childWindow,
            NULL,
            appInstance,
            NULL
        );

    showGuests("");
}


/* --------------------------------------------------
   Housekeeping
   -------------------------------------------------- */

void showHousekeeping(void)
{
    char output[6000];

    int i;

    strcpy(
        output,
        "TASK      ROOM      START      END      PRIORITY      STATUS\r\n"
        "--------------------------------------------------------------------\r\n"
    );

    for (i = 0; i < housekeepingTaskCount; i++)
    {
        char line[220];

        const char *priority = "Low";

        if (housekeepingTasks[i].priority == 2)
            priority = "Medium";

        if (housekeepingTasks[i].priority == 3)
            priority = "High";

        sprintf(
            line,
            "HK-%03d    %-9d %-10d %-8d %-13s %s\r\n",
            housekeepingTasks[i].taskId,
            housekeepingTasks[i].roomNumber,
            housekeepingTasks[i].startTime,
            housekeepingTasks[i].endTime,
            priority,
            housekeepingTasks[i].completed ?
                "Completed" : "Pending"
        );

        strcat(output, line);
    }

    SetWindowText(
        hkList,
        output
    );
}


void openHousekeeping(void)
{
    prepareChild(
        "Housekeeping",
        850,
        620
    );

    label(
        childWindow,
        "HOUSEKEEPING",
        35, 75, 220, 30
    );

    label(childWindow, "Room", 35, 130, 50, 25);
    hkRoom = editBox(childWindow, 90, 125, 90);

    label(childWindow, "Start", 195, 130, 45, 25);
    hkStart = editBox(childWindow, 240, 125, 80);

    label(childWindow, "End", 335, 130, 40, 25);
    hkEnd = editBox(childWindow, 375, 125, 80);

    hkPriority =
        comboBox(
            childWindow,
            475, 125, 120
        );

    SendMessage(hkPriority, CB_ADDSTRING, 0, (LPARAM)"Low");
    SendMessage(hkPriority, CB_ADDSTRING, 0, (LPARAM)"Medium");
    SendMessage(hkPriority, CB_ADDSTRING, 0, (LPARAM)"High");
    SendMessage(hkPriority, CB_SETCURSEL, 1, 0);

    button(
        childWindow,
        "ADD TASK",
        ID_HK_ADD,
        615, 125, 110, 30
    );

    hkList =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL,
            35, 180, 750, 280,
            childWindow,
            NULL,
            appInstance,
            NULL
        );

    button(
        childWindow,
        "OPTIMIZE",
        ID_HK_OPTIMIZE,
        35, 495, 120, 32
    );

    label(
        childWindow,
        "Task ID",
        210, 500, 60, 25
    );

    hkTaskId =
        editBox(
            childWindow,
            275, 495, 90
        );

    button(
        childWindow,
        "COMPLETE",
        ID_HK_COMPLETE,
        380, 495, 120, 32
    );

    showHousekeeping();
}


/* --------------------------------------------------
   Maintenance
   -------------------------------------------------- */

void showMaintenance(void)
{
    char output[6000];

    int i;

    strcpy(
        output,
        "REQUEST     ROOM      PRIORITY      ISSUE                       STATUS\r\n"
        "-------------------------------------------------------------------------\r\n"
    );

    for (i = 0; i < maintenanceCount; i++)
    {
        char line[260];

        const char *priority = "Low";

        if (maintenanceRequests[i].priority == 2)
            priority = "Medium";

        if (maintenanceRequests[i].priority == 3)
            priority = "High";

        sprintf(
            line,
            "MT-%03d      %-9d %-13s %-27s %s\r\n",
            maintenanceRequests[i].requestId,
            maintenanceRequests[i].roomNumber,
            priority,
            maintenanceRequests[i].issue,
            maintenanceRequests[i].resolved ?
                "Resolved" : "Open"
        );

        strcat(output, line);
    }

    SetWindowText(
        mtList,
        output
    );
}


void openMaintenance(void)
{
    prepareChild(
        "Maintenance",
        850,
        600
    );

    label(
        childWindow,
        "MAINTENANCE",
        35, 75, 220, 30
    );

    label(childWindow, "Room", 35, 130, 50, 25);
    mtRoom = editBox(childWindow, 90, 125, 90);

    label(childWindow, "Issue", 200, 130, 50, 25);
    mtIssue = editBox(childWindow, 250, 125, 240);

    mtPriority =
        comboBox(
            childWindow,
            510, 125, 120
        );

    SendMessage(mtPriority, CB_ADDSTRING, 0, (LPARAM)"Low");
    SendMessage(mtPriority, CB_ADDSTRING, 0, (LPARAM)"Medium");
    SendMessage(mtPriority, CB_ADDSTRING, 0, (LPARAM)"High");
    SendMessage(mtPriority, CB_SETCURSEL, 1, 0);

    button(
        childWindow,
        "ADD",
        ID_MT_ADD,
        650, 125, 100, 30
    );

    mtList =
        CreateWindow(
            "EDIT",
            "",
            WS_VISIBLE |
            WS_CHILD |
            WS_BORDER |
            ES_MULTILINE |
            ES_READONLY |
            WS_VSCROLL,
            35, 180, 750, 280,
            childWindow,
            NULL,
            appInstance,
            NULL
        );

    label(
        childWindow,
        "Resolve ID",
        35, 495, 80, 25
    );

    mtResolveId =
        editBox(
            childWindow,
            120, 490, 90
        );

    button(
        childWindow,
        "RESOLVE",
        ID_MT_RESOLVE,
        225, 490, 110, 32
    );

    showMaintenance();
}


/* --------------------------------------------------
   Reports
   -------------------------------------------------- */

void openReports(void)
{
    char report[4000];

    prepareChild(
        "Reports",
        800,
        600
    );

    label(
        childWindow,
        "REPORTS & ANALYTICS",
        35, 75, 280, 30
    );

    sprintf(
        report,
        "HOTEL PERFORMANCE SUMMARY\r\n"
        "================================================\r\n\r\n"
        "Total Rooms              : %d\r\n"
        "Available                : %d\r\n"
        "Reserved                 : %d\r\n"
        "Occupied                 : %d\r\n"
        "Cleaning                 : %d\r\n"
        "Maintenance              : %d\r\n\r\n"
        "Occupancy Rate           : %.2f%%\r\n"
        "Active Reservations      : %d\r\n"
        "Registered Guests        : %d\r\n"
        "Pending Housekeeping     : %d\r\n"
        "Open Maintenance         : %d\r\n"
        "Total Orders             : %d\r\n"
        "Paid Revenue             : Rs. %.2f",
        roomCount,
        countRoomsByStatus(ROOM_AVAILABLE),
        countRoomsByStatus(ROOM_RESERVED),
        countRoomsByStatus(ROOM_OCCUPIED),
        countRoomsByStatus(ROOM_CLEANING),
        countRoomsByStatus(ROOM_MAINTENANCE),
        calculateOccupancyRate(),
        countActiveReservations(),
        guestCount,
        countPendingHousekeepingTasks(),
        countOpenMaintenanceRequests(),
        orderCount,
        calculateTotalRevenue()
    );

    CreateWindow(
        "EDIT",
        report,
        WS_VISIBLE |
        WS_CHILD |
        WS_BORDER |
        ES_MULTILINE |
        ES_READONLY,
        35, 135, 700, 370,
        childWindow,
        NULL,
        appInstance,
        NULL
    );
}


/* --------------------------------------------------
   DAA analysis
   -------------------------------------------------- */

void openAnalysis(void)
{
    char output[4500];

    AlgorithmResult mergeResult;
    AlgorithmResult quickResult;

    int costs[] =
        {2, 3, 4, 5};

    int benefits[] =
        {4, 5, 7, 9};

    int result;

    mergeResult =
        testMergeSortPerformance(
            rooms,
            roomCount
        );

    quickResult =
        testQuickSortPerformance(
            rooms,
            roomCount
        );

    result =
        resourceAllocationKnapsack(
            8,
            costs,
            benefits,
            4
        );

    prepareChild(
        "System Analysis",
        800,
        620
    );

    label(
        childWindow,
        "SYSTEM & DAA ANALYSIS",
        35, 75, 300, 30
    );

    sprintf(
        output,
        "Dataset: %d Rooms\r\n"
        "================================================\r\n\r\n"

        "Binary Search\r\n"
        "Use: Room Search\r\n"
        "Complexity: O(log n)\r\n\r\n"

        "Merge Sort\r\n"
        "Use: Sort Rooms by Price\r\n"
        "Runtime: %.6f sec\r\n"
        "Operations: %lld\r\n"
        "Complexity: O(n log n)\r\n\r\n"

        "Quick Sort\r\n"
        "Runtime: %.6f sec\r\n"
        "Operations: %lld\r\n"
        "Average: O(n log n)\r\n\r\n"

        "Greedy Activity Selection\r\n"
        "Use: Housekeeping Scheduling\r\n\r\n"

        "0/1 Knapsack\r\n"
        "Use: Resource Allocation\r\n"
        "Demo Benefit: %d\r\n\r\n"

        "KMP String Matching\r\n"
        "Use: Guest Search\r\n"
        "Complexity: O(n + m)",
        roomCount,
        mergeResult.executionTime,
        mergeResult.operations,
        quickResult.executionTime,
        quickResult.operations,
        result
    );

    CreateWindow(
        "EDIT",
        output,
        WS_VISIBLE |
        WS_CHILD |
        WS_BORDER |
        ES_MULTILINE |
        ES_READONLY |
        WS_VSCROLL,
        35, 135, 700, 400,
        childWindow,
        NULL,
        appInstance,
        NULL
    );
}


/* --------------------------------------------------
   Login procedure
   -------------------------------------------------- */

LRESULT CALLBACK LoginProcedure(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
)
{
    if (
        message == WM_COMMAND &&
        LOWORD(wParam) == ID_LOGIN
    )
    {
        char username[40];
        char password[40];

        GetWindowText(
            usernameBox,
            username,
            sizeof(username)
        );

        GetWindowText(
            passwordBox,
            password,
            sizeof(password)
        );

        if (
            strcmp(username, "admin") == 0 &&
            strcmp(password, "admin123") == 0
        )
        {
            DestroyWindow(hwnd);

            loginWindow = NULL;

            openDashboard();
        }
        else
        {
            errorBox(
                hwnd,
                "Incorrect username or password.",
                "Login"
            );
        }

        return 0;
    }


    if (message == WM_CTLCOLORSTATIC)
    {
        SetBkColor(
            (HDC)wParam,
            backgroundColor
        );

        SetTextColor(
            (HDC)wParam,
            textColor
        );

        return (LRESULT)backgroundBrush;
    }


    if (message == WM_CLOSE)
    {
        DestroyWindow(hwnd);

        PostQuitMessage(0);

        return 0;
    }


    return DefWindowProc(
        hwnd,
        message,
        wParam,
        lParam
    );
}


/* --------------------------------------------------
   Main procedure
   -------------------------------------------------- */

LRESULT CALLBACK MainProcedure(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
)
{
    if (message == WM_COMMAND)
    {
        int id =
            LOWORD(wParam);

        if (id == ID_ROOMS)
            openRooms();

        else if (id == ID_RESERVATIONS)
            openReservations();

        else if (id == ID_CHECKINOUT)
            openCheckInOut();

        else if (id == ID_SERVICE)
            openRoomService();

        else if (id == ID_GUESTS)
            openGuests();

        else if (id == ID_HOUSEKEEPING)
            openHousekeeping();

        else if (id == ID_MAINTENANCE)
            openMaintenance();

        else if (id == ID_REPORTS)
            openReports();

        else if (id == ID_ANALYSIS)
            openAnalysis();

        else if (id == ID_REFRESH)
            refreshDashboard();

        else if (id == ID_LOGOUT)
        {
            DestroyWindow(hwnd);

            mainWindow = NULL;

            openLogin();
        }

        else if (id == ID_EXIT)
        {
            DestroyWindow(hwnd);
        }

        return 0;
    }


    if (message == WM_CTLCOLORSTATIC)
    {
        SetBkColor(
            (HDC)wParam,
            backgroundColor
        );

        SetTextColor(
            (HDC)wParam,
            textColor
        );

        return (LRESULT)backgroundBrush;
    }


    if (message == WM_DESTROY)
    {
        mainWindow = NULL;

        PostQuitMessage(0);

        return 0;
    }


    return DefWindowProc(
        hwnd,
        message,
        wParam,
        lParam
    );
}


/* --------------------------------------------------
   Child window procedure
   -------------------------------------------------- */

LRESULT CALLBACK ChildProcedure(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
)
{
    if (message == WM_COMMAND)
    {
        int id =
            LOWORD(wParam);


        if (id == ID_BACK)
        {
            backToDashboard();

            return 0;
        }


        /* ---------- Rooms ---------- */

        if (id == ID_ROOM_SEARCH)
        {
            int roomNo =
                readInt(roomSearch);

            int index =
                findRoomByNumber(roomNo);

            if (index == -1)
            {
                errorBox(
                    hwnd,
                    "Room not found.",
                    "Room Search"
                );
            }
            else
            {
                char result[500];

                sprintf(
                    result,
                    "Room: %d\n"
                    "Type: %s\n"
                    "Floor: %d\n"
                    "Capacity: %d\n"
                    "Rate: Rs. %.2f\n"
                    "Status: %s\n\n"
                    "AC: %s\n"
                    "Wi-Fi: %s\n"
                    "TV: %s\n"
                    "Breakfast: %s",
                    rooms[index].roomNumber,
                    rooms[index].type,
                    rooms[index].floor,
                    rooms[index].capacity,
                    rooms[index].price,
                    getRoomStatusText(
                        rooms[index].status
                    ),
                    rooms[index].ac ? "Yes" : "No",
                    rooms[index].wifi ? "Yes" : "No",
                    rooms[index].tv ? "Yes" : "No",
                    rooms[index].breakfast ? "Yes" : "No"
                );

                info(
                    hwnd,
                    result,
                    "Room Details"
                );
            }
        }


        else if (id == ID_ROOM_SORT)
        {
            if (roomCount > 0)
            {
                mergeSortByPrice(
                    rooms,
                    0,
                    roomCount - 1
                );
            }

            showRooms(0);
        }


        else if (id == ID_ROOM_AVAILABLE)
        {
            showRooms(1);
        }


        else if (id == ID_ROOM_ALL)
        {
            showRooms(0);
        }


        else if (id == ID_ROOM_ADD)
        {
            char type[20];

            int selection =
                (int)SendMessage(
                    newRoomType,
                    CB_GETCURSEL,
                    0,
                    0
                );

            strcpy(type, "Single");

            if (selection == 1)
                strcpy(type, "Double");

            else if (selection == 2)
                strcpy(type, "Deluxe");

            else if (selection == 3)
                strcpy(type, "Suite");


            if (
                addRoom(
                    readInt(newRoomNo),
                    type,
                    readInt(newRoomFloor),
                    readInt(newRoomCapacity),
                    readDouble(newRoomPrice),
                    true,
                    true,
                    true,
                    false
                )
            )
            {
                showRooms(0);

                info(
                    hwnd,
                    "Room added successfully.",
                    "Room Management"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Unable to add room.",
                    "Room Management"
                );
            }
        }


        else if (id == ID_ROOM_STATUS)
        {
            int selection =
                (int)SendMessage(
                    statusType,
                    CB_GETCURSEL,
                    0,
                    0
                );

            RoomStatus status =
                ROOM_AVAILABLE;

            if (selection == 1)
                status = ROOM_RESERVED;

            else if (selection == 2)
                status = ROOM_OCCUPIED;

            else if (selection == 3)
                status = ROOM_CLEANING;

            else if (selection == 4)
                status = ROOM_MAINTENANCE;


            if (
                updateRoomStatus(
                    readInt(statusRoom),
                    status
                )
            )
            {
                showRooms(0);

                info(
                    hwnd,
                    "Room status updated.",
                    "Room Management"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Room not found.",
                    "Room Management"
                );
            }
        }


        else if (id == ID_ROOM_DELETE)
        {
            if (
                deleteRoom(
                    readInt(deleteRoomField)
                )
            )
            {
                showRooms(0);

                info(
                    hwnd,
                    "Room deleted.",
                    "Room Management"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Room cannot be deleted.",
                    "Room Management"
                );
            }
        }


        /* ---------- Reservation ---------- */

        else if (id == ID_RES_CREATE)
        {
            char name[60];
            char phone[20];

            int bookingId;

            GetWindowText(
                resName,
                name,
                sizeof(name)
            );

            GetWindowText(
                resPhone,
                phone,
                sizeof(phone)
            );

            if (
                createReservation(
                    name,
                    phone,
                    readInt(resRoom),
                    readInt(resAdults),
                    readInt(resChildren),
                    readInt(resNights),
                    &bookingId
                )
            )
            {
                char result[500];

                sprintf(
                    result,
                    "BOOKING CONFIRMED\n\n"
                    "Booking ID: BK-%d\n"
                    "Guest: %s\n"
                    "Room: %d\n"
                    "Nights: %d\n\n"
                    "Please keep the Booking ID for check-in.",
                    bookingId,
                    name,
                    readInt(resRoom),
                    readInt(resNights)
                );

                info(
                    hwnd,
                    result,
                    "Reservation"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Reservation failed.\n"
                    "Check room availability and capacity.",
                    "Reservation"
                );
            }
        }


        else if (id == ID_REC_FIND)
        {
            char type[20];

            int selection;
            int index;

            selection =
                (int)SendMessage(
                    recType,
                    CB_GETCURSEL,
                    0,
                    0
                );

            strcpy(type, "Single");

            if (selection == 1)
                strcpy(type, "Double");

            else if (selection == 2)
                strcpy(type, "Deluxe");

            else if (selection == 3)
                strcpy(type, "Suite");


            index =
                recommendRoom(
                    rooms,
                    roomCount,
                    type,
                    readInt(recGuests),
                    readDouble(recBudget)
                );

            if (index == -1)
            {
                errorBox(
                    hwnd,
                    "No suitable room found.",
                    "Recommendation"
                );
            }
            else
            {
                char result[400];
                char roomNo[20];

                sprintf(
                    result,
                    "Recommended Room: %d\n"
                    "Type: %s\n"
                    "Capacity: %d\n"
                    "Rate: Rs. %.2f",
                    rooms[index].roomNumber,
                    rooms[index].type,
                    rooms[index].capacity,
                    rooms[index].price
                );

                info(
                    hwnd,
                    result,
                    "Best Match"
                );

                sprintf(
                    roomNo,
                    "%d",
                    rooms[index].roomNumber
                );

                SetWindowText(
                    resRoom,
                    roomNo
                );
            }
        }


        else if (id == ID_RES_CANCEL)
        {
            if (
                cancelReservation(
                    readInt(cancelBooking)
                )
            )
            {
                info(
                    hwnd,
                    "Reservation cancelled.",
                    "Reservation"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Unable to cancel reservation.",
                    "Reservation"
                );
            }
        }


        /* ---------- Check-in ---------- */

        else if (id == ID_FIND_CHECKIN)
        {
            char output[500];

            int index =
                findBookingById(
                    readInt(checkInId)
                );

            makeBookingInfo(
                index,
                output
            );

            SetWindowText(
                checkInInfo,
                output
            );
        }


        else if (id == ID_DO_CHECKIN)
        {
            if (
                checkInGuest(
                    readInt(checkInId)
                )
            )
            {
                char output[500];

                int index =
                    findBookingById(
                        readInt(checkInId)
                    );

                makeBookingInfo(
                    index,
                    output
                );

                SetWindowText(
                    checkInInfo,
                    output
                );

                info(
                    hwnd,
                    "Guest checked in successfully.",
                    "Check-In"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Check-in failed.",
                    "Check-In"
                );
            }
        }


        /* ---------- Checkout ---------- */

        else if (id == ID_FIND_CHECKOUT)
        {
            char output[500];

            int index =
                findBookingById(
                    readInt(checkOutId)
                );

            makeBookingInfo(
                index,
                output
            );

            SetWindowText(
                checkOutInfo,
                output
            );
        }


        else if (id == ID_DO_CHECKOUT)
        {
            int bookingId =
                readInt(checkOutId);

            if (
                checkOutGuest(
                    bookingId,
                    readInt(checkoutHour)
                )
            )
            {
                int index =
                    findBookingById(
                        bookingId
                    );

                char result[500];

                sprintf(
                    result,
                    "CHECK-OUT COMPLETE\n\n"
                    "Booking ID: BK-%d\n"
                    "Late Checkout Fee: Rs. %.2f\n"
                    "Current Bill: Rs. %.2f\n\n"
                    "Room moved to Cleaning.",
                    bookingId,
                    bookings[index].lateCheckoutFee,
                    bookings[index].finalAmount
                );

                info(
                    hwnd,
                    result,
                    "Check-Out"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Check-out failed.",
                    "Check-Out"
                );
            }
        }


        /* ---------- Find Bill ---------- */

        else if (id == ID_FIND_BILL)
        {
            int index = -1;

            char guestName[60];

            int bookingId =
                readInt(billBookingId);

            if (bookingId > 0)
            {
                index =
                    findBookingById(
                        bookingId
                    );
            }
            else
            {
                GetWindowText(
                    billGuestName,
                    guestName,
                    sizeof(guestName)
                );

                if (strlen(guestName) > 0)
                {
                    index =
                        findActiveBookingByGuestName(
                            guestName
                        );
                }
            }

            if (index == -1)
            {
                SetWindowText(
                    billInfo,
                    "No booking found."
                );
            }
            else
            {
                char idText[20];

                sprintf(
                    idText,
                    "%d",
                    bookings[index].bookingId
                );

                SetWindowText(
                    billBookingId,
                    idText
                );

                showBill(index);
            }
        }


        else if (id == ID_APPLY_DISCOUNT)
        {
            int bookingId =
                readInt(billBookingId);

            int index =
                findBookingById(
                    bookingId
                );

            if (
                index != -1 &&
                setDiscount(
                    bookingId,
                    readDouble(discountField)
                )
            )
            {
                showBill(index);
            }
            else
            {
                errorBox(
                    hwnd,
                    "Invalid booking or discount.",
                    "Billing"
                );
            }
        }


        else if (id == ID_MARK_PAID)
        {
            char method[30];

            int bookingId =
                readInt(billBookingId);

            int selection =
                (int)SendMessage(
                    paymentMethod,
                    CB_GETCURSEL,
                    0,
                    0
                );

            strcpy(method, "Cash");

            if (selection == 1)
                strcpy(method, "UPI");

            else if (selection == 2)
                strcpy(method, "Card");


            if (
                markBookingPaid(
                    bookingId,
                    method
                )
            )
            {
                int index =
                    findBookingById(
                        bookingId
                    );

                showBill(index);

                info(
                    hwnd,
                    "Payment marked as Paid.",
                    "Payment"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Booking not found.",
                    "Payment"
                );
            }
        }


        /* ---------- Room Service ---------- */

        else if (id == ID_SERVICE_ADD)
        {
            int bookingId =
                readInt(serviceBooking);

            int quantity =
                readInt(serviceQuantity);

            int selection =
                (int)SendMessage(
                    serviceItem,
                    CB_GETCURSEL,
                    0,
                    0
                );

            if (
                selection >= 0 &&
                selection < MENU_COUNT &&
                addServiceOrder(
                    bookingId,
                    menu[selection].name,
                    menu[selection].category,
                    menu[selection].price,
                    quantity
                )
            )
            {
                showOrderHistory(
                    bookingId
                );

                info(
                    hwnd,
                    "Order added to guest bill.",
                    "Room Service"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Unable to add order.\n"
                    "Check Booking ID and quantity.",
                    "Room Service"
                );
            }
        }


        else if (id == ID_SERVICE_HISTORY)
        {
            showOrderHistory(
                readInt(serviceBooking)
            );
        }


        /* ---------- Guests ---------- */

        else if (id == ID_GUEST_SEARCH)
        {
            char search[60];

            GetWindowText(
                guestSearch,
                search,
                sizeof(search)
            );

            showGuests(search);
        }


        /* ---------- Housekeeping ---------- */

        else if (id == ID_HK_ADD)
        {
            int priority =
                (int)SendMessage(
                    hkPriority,
                    CB_GETCURSEL,
                    0,
                    0
                ) + 1;

            if (
                addHousekeepingTask(
                    readInt(hkRoom),
                    readInt(hkStart),
                    readInt(hkEnd),
                    priority
                )
            )
            {
                showHousekeeping();

                info(
                    hwnd,
                    "Housekeeping task added.",
                    "Housekeeping"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Unable to add task.",
                    "Housekeeping"
                );
            }
        }


        else if (id == ID_HK_COMPLETE)
        {
            if (
                completeHousekeepingTask(
                    readInt(hkTaskId)
                )
            )
            {
                showHousekeeping();

                info(
                    hwnd,
                    "Task completed. Room is Available.",
                    "Housekeeping"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Task not found.",
                    "Housekeeping"
                );
            }
        }


        else if (id == ID_HK_OPTIMIZE)
        {
            HousekeepingTask selected[MAX_TASKS];

            char output[3000];

            int count;
            int i;

            count =
                optimizeHousekeepingSchedule(
                    housekeepingTasks,
                    housekeepingTaskCount,
                    selected
                );

            if (count == 0)
            {
                errorBox(
                    hwnd,
                    "No pending tasks available.",
                    "Schedule"
                );
            }
            else
            {
                strcpy(
                    output,
                    "OPTIMIZED SCHEDULE\n\n"
                );

                for (i = 0; i < count; i++)
                {
                    char line[120];

                    sprintf(
                        line,
                        "Room %d : %d - %d\n",
                        selected[i].roomNumber,
                        selected[i].startTime,
                        selected[i].endTime
                    );

                    strcat(
                        output,
                        line
                    );
                }

                info(
                    hwnd,
                    output,
                    "Greedy Schedule"
                );
            }
        }


        /* ---------- Maintenance ---------- */

        else if (id == ID_MT_ADD)
        {
            char issue[100];

            int priority =
                (int)SendMessage(
                    mtPriority,
                    CB_GETCURSEL,
                    0,
                    0
                ) + 1;

            GetWindowText(
                mtIssue,
                issue,
                sizeof(issue)
            );

            if (
                addMaintenanceRequest(
                    readInt(mtRoom),
                    issue,
                    priority
                )
            )
            {
                showMaintenance();

                info(
                    hwnd,
                    "Maintenance request created.",
                    "Maintenance"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Unable to create request.",
                    "Maintenance"
                );
            }
        }


        else if (id == ID_MT_RESOLVE)
        {
            if (
                resolveMaintenanceRequest(
                    readInt(mtResolveId)
                )
            )
            {
                showMaintenance();

                info(
                    hwnd,
                    "Maintenance resolved.",
                    "Maintenance"
                );
            }
            else
            {
                errorBox(
                    hwnd,
                    "Request not found.",
                    "Maintenance"
                );
            }
        }


        return 0;
    }


    if (message == WM_CTLCOLORSTATIC)
    {
        SetBkColor(
            (HDC)wParam,
            backgroundColor
        );

        SetTextColor(
            (HDC)wParam,
            textColor
        );

        return (LRESULT)backgroundBrush;
    }


    if (message == WM_CLOSE)
    {
        backToDashboard();

        return 0;
    }


    return DefWindowProc(
        hwnd,
        message,
        wParam,
        lParam
    );
}


/* --------------------------------------------------
   Register classes
   -------------------------------------------------- */

void registerWindowClass(
    const char *name,
    WNDPROC procedure
)
{
    WNDCLASS wc;

    ZeroMemory(
        &wc,
        sizeof(wc)
    );

    wc.lpfnWndProc =
        procedure;

    wc.hInstance =
        appInstance;

    wc.lpszClassName =
        name;

    wc.hCursor =
        LoadCursor(
            NULL,
            IDC_ARROW
        );

    wc.hbrBackground =
        backgroundBrush;

    RegisterClass(
        &wc
    );
}


/* --------------------------------------------------
   Program start
   -------------------------------------------------- */

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    MSG message;

    appInstance =
        hInstance;

    backgroundBrush =
        CreateSolidBrush(
            backgroundColor
        );

    initializeHotelData();


    registerWindowClass(
        "HotelLoginClass",
        LoginProcedure
    );

    registerWindowClass(
        "HotelMainClass",
        MainProcedure
    );

    registerWindowClass(
        "HotelChildClass",
        ChildProcedure
    );


    openLogin();


    while (
        GetMessage(
            &message,
            NULL,
            0,
            0
        )
    )
    {
        TranslateMessage(
            &message
        );

        DispatchMessage(
            &message
        );
    }


    DeleteObject(
        backgroundBrush
    );

    return 0;
}