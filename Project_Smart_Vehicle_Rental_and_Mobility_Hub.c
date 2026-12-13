#include <stdio.h>
#include <string.h>

#define MAX_CARS 20             // can store up to 20 cars
#define TOTAL_BAYS 10           // hub has 10 smart parking bays
#define MAX_BOOKINGS 20         // maximum bookings we can store
#define TOTAL_SPOTS 10          // 10 parking spots for advance hold
#define TAX_RATE 0.15           // 15% tax rate
#define LATE_FEE_MULTIPLIER 1.5 // late days cost 1.5x the daily rate
#define MAX_LOGIN_ATTEMPTS 3    // wrong password tries allowed

// Admin credentials
#define ADMIN_USER "admin"
#define ADMIN_PASS "jiit128"

// Utilities
void printDivider() {
    printf("========================================================\n");
}

// Clears leftover characters in the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Returns 1 if login succeeds, 0 if all attempts are used up
int authenticateUser() {
    char inputUser[20], inputPass[20];
    int attempt;

    
    printf("         SMART VEHICLE HUB - SYSTEM LOGIN         \n");
    

    for (attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; attempt++) {
        printf("Enter Username: ");
        scanf("%19s", inputUser);
        printf("Enter Password: ");
        scanf("%19s", inputPass);

        if (strcmp(inputUser, ADMIN_USER) == 0 && strcmp(inputPass, ADMIN_PASS) == 0) {
            printf("\n[Access Granted] Welcome, Admin!\n");
            return 1;
        }

        printf("\n[Access Denied] Wrong credentials. Attempt %d of %d.\n\n",
               attempt, MAX_LOGIN_ATTEMPTS);
    }

    return 0;
}

// ---------- FLEET MANAGEMENT AND SEGMENTATION ENGINE (Shreiyas)

char regNo[MAX_CARS][20];       // Car Number
char model[MAX_CARS][30];       // Car Name
int category[MAX_CARS];         // 1 = Compact, 2 = SUV, 3 = Luxury
int fuelType[MAX_CARS];         // 1 = Petrol/Diesel (ICE), 2 = Electric (EV)
int status[MAX_CARS];           // 0 = Available, 1 = Rented
int rate[MAX_CARS];             // Daily rent in Rs.
int bay[MAX_CARS];              // Parked bay number (1 to 10), 0 = Not parked

int totalCars = 0;              // how many cars are currently added

/* Parking Bays:
   Bays 1 to 3  : EV Charging Only
   Bays 4 to 6  : Luxury Cars Only
   Bays 7 to 8  : Full-Size SUV Bays
   Bays 9 to 10 : Compact Car Bays */
int bayFull[TOTAL_BAYS];        // 0 = Empty, 1 = Full

// 1. ADD A NEW VEHICLE
void addVehicle() {
    if (totalCars >= MAX_CARS) {
        printf("\nGarage is full! Cannot add more cars.\n");
        return;
    }

    printf("\n--- ADD NEW VEHICLE ---\n");
    printf("Enter Car Number (no spaces, e.g., UP32AB1234): ");
    scanf("%s", regNo[totalCars]);

    printf("Enter Car Model (use underscore, e.g., Tata_Nexon): ");
    scanf("%s", model[totalCars]);

    printf("Enter Category (1 = Compact, 2 = SUV, 3 = Luxury): ");
    scanf("%d", &category[totalCars]);

    printf("Enter Fuel Type (1 = Petrol/Diesel, 2 = Electric EV): ");
    scanf("%d", &fuelType[totalCars]);

    printf("Enter Daily Rent (Rs.): ");
    scanf("%d", &rate[totalCars]);

    status[totalCars] = 0;   // 0 means Available
    bay[totalCars] = 0;      // 0 means not parked in a bay yet

    totalCars++;             // Increase total car count by 1
    printf("\nVehicle Added Successfully!\n");
}

// 2. SHOW ALL VEHICLES
void showAllVehicles() {
    int i;
    if (totalCars == 0) {
        printf("\nNo vehicles added yet!\n");
        return;
    }

    printf("\n--- ALL VEHICLES IN FLEET ---\n");
    for (i = 0; i < totalCars; i++) {
        printf("%d. Number: %s | Model: %s | ", i + 1, regNo[i], model[i]);

        // Print Category
        if (category[i] == 1) printf("Compact | ");
        else if (category[i] == 2) printf("SUV | ");
        else printf("Luxury | ");

        // Print Fuel Type
        if (fuelType[i] == 2) printf("EV | ");
        else printf("Petrol/Diesel | ");

        // Print Rate and Status
        printf("Rs.%d/day | ", rate[i]);
        if (status[i] == 0) printf("Available | ");
        else printf("Rented | ");

        // Print Bay
        if (bay[i] > 0) printf("Bay %d\n", bay[i]);
        else printf("No Bay\n");
    }
}

// 3. SHOW ONLY ELECTRIC VEHICLES (EV)
void showEVOnly() {
    int i, found = 0;
    printf("\n--- ELECTRIC VEHICLES (EV) ONLY ---\n");

    for (i = 0; i < totalCars; i++) {
        if (fuelType[i] == 2) {
            printf("- %s (%s) | Rent: Rs.%d/day\n", regNo[i], model[i], rate[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("No Electric Vehicles found.\n");
    }
}

// 4. SHOW PARKING BAY STATUS
void showBays() {
    int i;
    printf("\n--- PARKING BAY STATUS ---\n");
    printf("Bays 1-3: EV Only | Bays 4-6: Luxury | Bays 7-8: SUV | Bays 9-10: Compact\n\n");

    for (i = 0; i < TOTAL_BAYS; i++) {
        printf("Bay %d: ", i + 1);
        if (bayFull[i] == 1) {
            printf("[OCCUPIED]\n");
        } else {
            printf("[EMPTY]\n");
        }
    }
}

// 5. ASSIGN PARKING BAY
void assignBay() {
    char searchNo[20];
    int i, carIndex = -1;

    printf("\nEnter Car Number to park: ");
    scanf("%s", searchNo);

    // Find the car in our array
    for (i = 0; i < totalCars; i++) {
        if (strcmp(regNo[i], searchNo) == 0) {
            carIndex = i;
            break;
        }
    }

    if (carIndex == -1) {
        printf("\nCar not found!\n");
        return;
    }

    showBays();

    int chosenBay;
    printf("\nEnter Bay Number (1 to 10): ");
    scanf("%d", &chosenBay);

    // Check 1: Valid bay number
    if (chosenBay < 1 || chosenBay > 10) {
        printf("\nInvalid Bay Number!\n");
        return;
    }

    // Check 2: Is bay already full?
    if (bayFull[chosenBay - 1] == 1) {
        printf("\nSorry! Bay %d is already occupied.\n", chosenBay);
        return;
    }

    // Check 3: Anti-ICE-ing Rule (Petrol/Diesel cannot use Bays 1-3)
    if (chosenBay <= 3 && fuelType[carIndex] != 2) {
        printf("\nERROR: Bays 1-3 are ONLY for Electric Vehicles (EV)!\n");
        return;
    }

    // Check 4: Luxury Car Rule (Luxury cars must use Bays 4-6)
    if (category[carIndex] == 3 && (chosenBay < 4 || chosenBay > 6)) {
        printf("\nERROR: Luxury cars can ONLY be parked in secure Bays 4-6!\n");
        return;
    }

    // Check 5: SUV Size Rule (SUVs cannot fit in Compact Bays 9-10)
    if (category[carIndex] == 2 && chosenBay >= 9) {
        printf("\nERROR: SUV is too big for Compact Bays 9-10!\n");
        return;
    }

    // Free old bay if the car was already parked earlier
    if (bay[carIndex] > 0) {
        bayFull[bay[carIndex] - 1] = 0;
    }

    // Park the car in the new bay
    bay[carIndex] = chosenBay;
    bayFull[chosenBay - 1] = 1;
    printf("\nSuccess! %s is now parked in Bay %d.\n", regNo[carIndex], chosenBay);
}

// 6. RENT OR RETURN A VEHICLE (CHANGE STATUS)
void changeStatus() {
    char searchNo[20];
    int i, carIndex = -1;

    printf("\nEnter Car Number: ");
    scanf("%s", searchNo);

    for (i = 0; i < totalCars; i++) {
        if (strcmp(regNo[i], searchNo) == 0) {
            carIndex = i;
            break;
        }
    }

    if (carIndex == -1) {
        printf("\nCar not found!\n");
        return;
    }

    int newStatus;
    printf("Enter Status (0 = Available, 1 = Rented): ");
    scanf("%d", &newStatus);

    status[carIndex] = newStatus;

    // If car is rented out, empty its parking bay
    if (newStatus == 1 && bay[carIndex] > 0) {
        bayFull[bay[carIndex] - 1] = 0;
        bay[carIndex] = 0;
        printf("Parking bay is now empty.\n");
    }

    printf("\nStatus Updated!\n");
}

// ---------- BOOKING & SPOT RESERVATION ENGINE (Geetansh)

int bookingId[MAX_BOOKINGS];        // Unique ID (101, 102, 103...)
char customerName[MAX_BOOKINGS][30];// Customer Name (no spaces)
char carNo[MAX_BOOKINGS][20];       // Car Number
int bookingType[MAX_BOOKINGS];      // 1 = Vehicle Rental, 2 = Hold My Spot
int spotNumber[MAX_BOOKINGS];       // Reserved Spot (1 to 10), 0 if Rental
int minutesElapsed[MAX_BOOKINGS];   // Time passed since spot hold (for 30-min expiry)
int carWashAddon[MAX_BOOKINGS];     // 0 = No Wash, 1 = Basic Wash, 2 = Full Detailing
char washSlot[MAX_BOOKINGS][20];    // Time slot for car wash
int bookingStatus[MAX_BOOKINGS];    // 1 = Active, 2 = Completed/Returned, 3 = Expired/Cancelled

int totalBookings = 0;              // Total bookings created so far
int spotReserved[TOTAL_SPOTS];      // 0 = Free, 1 = Held/Reserved

// 1. BOOK A VEHICLE RENTAL (WITH OPTIONAL CAR WASH ADD-ON)
void rentVehicle() {
    if (totalBookings >= MAX_BOOKINGS) {
        printf("\nBooking limit reached!\n");
        return;
    }

    int idx = totalBookings;
    bookingId[idx] = 101 + idx;
    bookingType[idx] = 1;           // 1 = Vehicle Rental
    spotNumber[idx] = 0;
    minutesElapsed[idx] = 0;

    printf("\n--- NEW VEHICLE RENTAL BOOKING ---\n");
    printf("Enter Customer Name (use underscore, e.g., Aman_Verma): ");
    scanf("%s", customerName[idx]);

    printf("Enter Car Number to Rent (e.g., DL01AB1234): ");
    scanf("%s", carNo[idx]);

    // Optional Add on Service
    printf("\nAdd-On Service: Would you like a Car Wash?\n");
    printf("0 = No Wash | 1 = Rinseless Wash | 2 = Full Interior Detailing\n");
    printf("Enter choice: ");
    scanf("%d", &carWashAddon[idx]);

    if (carWashAddon[idx] == 1 || carWashAddon[idx] == 2) {
        printf("Enter Preferred Wash Time Slot (e.g., 04:00_PM): ");
        scanf("%s", washSlot[idx]);
    } else {
        carWashAddon[idx] = 0;
        strcpy(washSlot[idx], "None");
    }

    bookingStatus[idx] = 1; // 1 = Active
    totalBookings++;

    printf("\n[Success] Rental Confirmed! Your Booking ID is: %d\n", bookingId[idx]);
}

// 2. HOLD MY SPOT ADVANCE BAY RESERVATION (30 MINUTE WINDOW)
void holdMySpot() {
    if (totalBookings >= MAX_BOOKINGS) {
        printf("\nBooking limit reached!\n");
        return;
    }

    int i;
    printf("\n--- 'HOLD MY SPOT' ADVANCE RESERVATION ---\n");
    printf("Available Spots: ");
    for (i = 0; i < TOTAL_SPOTS; i++) {
        if (spotReserved[i] == 0) {
            printf("[Spot %d] ", i + 1);
        }
    }
    printf("\n");

    int chosenSpot;
    printf("Enter Spot Number to Hold (1 to 10): ");
    scanf("%d", &chosenSpot);

    if (chosenSpot < 1 || chosenSpot > 10) {
        printf("\nInvalid Spot Number!\n");
        return;
    }

    if (spotReserved[chosenSpot - 1] == 1) {
        printf("\nSorry! Spot %d is already reserved.\n", chosenSpot);
        return;
    }

    int idx = totalBookings;
    bookingId[idx] = 101 + idx;
    bookingType[idx] = 2;           // 2 = Hold My Spot
    spotNumber[idx] = chosenSpot;
    minutesElapsed[idx] = 0;        // Timer starts at 0 minutes

    printf("Enter Customer Name (no spaces): ");
    scanf("%s", customerName[idx]);

    printf("Enter Your Car Number: ");
    scanf("%s", carNo[idx]);

    // Optional Car Wash while parked
    printf("Add Scheduled Car Wash while parked? (0 = No, 1 = Wash, 2 = Detailing): ");
    scanf("%d", &carWashAddon[idx]);

    if (carWashAddon[idx] == 1 || carWashAddon[idx] == 2) {
        printf("Enter Wash Time Slot (e.g., 11:30_AM): ");
        scanf("%s", washSlot[idx]);
    } else {
        carWashAddon[idx] = 0;
        strcpy(washSlot[idx], "None");
    }

    spotReserved[chosenSpot - 1] = 1; // Lock the spot
    bookingStatus[idx] = 1;           // Active
    totalBookings++;

    printf("\n[Success] Spot %d is HELD for %s!\n", chosenSpot, customerName[idx]);
    printf("Booking Token ID: %d (Valid for 30 minutes grace period)\n", bookingId[idx]);
}

// 3. CHECK AND RELEASE EXPIRED SPOT HOLDS (30-MIN GRACE PERIOD LOGIC)
void checkSpotExpiry() {
    int i, expiredCount = 0;
    int addedMins;

    printf("\n--- SIMULATE TIME & CHECK SPOT EXPIRY ---\n");
    printf("Enter minutes passed since last check (e.g., 15 or 35): ");
    scanf("%d", &addedMins);

    for (i = 0; i < totalBookings; i++) {
        // Check only active Hold My Spot bookings
        if (bookingType[i] == 2 && bookingStatus[i] == 1) {
            minutesElapsed[i] = minutesElapsed[i] + addedMins;

            // If customer did not arrive within 30 minutes, expire the hold
            if (minutesElapsed[i] > 30) {
                bookingStatus[i] = 3; // 3 = Expired
                int freedSpot = spotNumber[i];
                spotReserved[freedSpot - 1] = 0; // Free the spot automatically
                printf("[Expired] Booking ID %d (%s) exceeded 30 mins. Spot %d is now FREE!\n",
                       bookingId[i], customerName[i], freedSpot);
                expiredCount++;
            } else {
                printf("[Active] Booking ID %d: %d/30 mins used (Spot %d still held).\n",
                       bookingId[i], minutesElapsed[i], spotNumber[i]);
            }
        }
    }

    if (expiredCount == 0) {
        printf("Expiry check complete.\n");
    }
}

// 4. SCHEDULE OR UPDATE CAR WASH ADD-ON FOR AN EXISTING BOOKING
void scheduleCarWash() {
    int searchId, i, found = -1;

    printf("\n--- SCHEDULE CAR WASH / DETAILING ADD-ON ---\n");
    printf("Enter Booking ID: ");
    scanf("%d", &searchId);

    for (i = 0; i < totalBookings; i++) {
        if (bookingId[i] == searchId) {
            found = i;
            break;
        }
    }

    if (found == -1 || bookingStatus[found] != 1) {
        printf("\nActive Booking ID not found!\n");
        return;
    }

    printf("Select Service (1 = Eco Rinseless Wash, 2 = Full Interior Detailing): ");
    scanf("%d", &carWashAddon[found]);

    printf("Enter Time Slot (e.g., 02:00_PM): ");
    scanf("%s", washSlot[found]);

    printf("\n[Success] Car Wash scheduled for Booking ID %d at %s!\n",
           searchId, washSlot[found]);
}

// 5. COMPLETE RENTAL RETURN OR CANCEL SPOT HOLD
void completeOrCancelBooking() {
    int searchId, i, found = -1;

    printf("\n--- RETURN VEHICLE / CANCEL SPOT HOLD ---\n");
    printf("Enter Booking ID: ");
    scanf("%d", &searchId);

    for (i = 0; i < totalBookings; i++) {
        if (bookingId[i] == searchId) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nBooking ID not found!\n");
        return;
    }

    if (bookingStatus[found] != 1) {
        printf("\nThis booking is already closed or expired.\n");
        return;
    }

    // Free the parking spot if it was a "Hold My Spot" booking
    if (bookingType[found] == 2 && spotNumber[found] > 0) {
        spotReserved[spotNumber[found] - 1] = 0;
        printf("Spot %d has been released.\n", spotNumber[found]);
    }

    bookingStatus[found] = 2; // 2 = Completed / Closed
    printf("\n[Success] Booking ID %d is now closed!\n", searchId);
}

// 6. VIEW ALL BOOKINGS
void viewAllBookings() {
    int i;
    if (totalBookings == 0) {
        printf("\nNo bookings found yet!\n");
        return;
    }

    printf("\n--- ALL RESERVATIONS & BOOKINGS ---\n");
    for (i = 0; i < totalBookings; i++) {
        printf("ID: %d | Customer: %s | Car: %s | ",
               bookingId[i], customerName[i], carNo[i]);

        // Type
        if (bookingType[i] == 1) printf("Type: Rental | ");
        else printf("Type: Spot Hold (Spot %d) | ", spotNumber[i]);

        // Add-on
        if (carWashAddon[i] == 1) printf("Wash: Basic (%s) | ", washSlot[i]);
        else if (carWashAddon[i] == 2) printf("Wash: Detailing (%s) | ", washSlot[i]);
        else printf("Wash: None | ");

        // Status
        if (bookingStatus[i] == 1) printf("Status: ACTIVE\n");
        else if (bookingStatus[i] == 2) printf("Status: COMPLETED\n");
        else printf("Status: EXPIRED\n");
    }
}

// ---------- BILLING & INVOICING ENGINE (Vansh)

typedef struct {
    char id[15];
    char make_model[50];
    double daily_rate;
} Vehicle;

typedef struct {
    char id[15];
    char name[50];
    char phone[15];
} Customer;

typedef struct {
    int expected_days;
    int actual_days_kept;
    double base_charge;
    double discount_amount;
    double late_fee;
    double tax_amount;
    double total_payable;
} BillingRecord;

// Utility to calculate late days
int calculateLateDays(int expected, int actual) {
    if (actual > expected) {
        return actual - expected;
    }
    return 0;
}

/*
 * Calculates all financial metrics for the rental.
 * Handles base calculations, late penalties, discounts, and taxes.
 */
BillingRecord processBilling(Vehicle vehicle, int expected_days, int actual_days, double discount_percentage) {
    BillingRecord bill;
    bill.expected_days = expected_days;
    bill.actual_days_kept = actual_days;

    int late_days = calculateLateDays(expected_days, actual_days);

    // Calculate base charge (only for the days they booked)
    bill.base_charge = expected_days * vehicle.daily_rate;

    // Calculate discount
    bill.discount_amount = bill.base_charge * (discount_percentage / 100.0);

    // Calculate late fee (Penalty rate for days exceeded)
    bill.late_fee = late_days * (vehicle.daily_rate * LATE_FEE_MULTIPLIER);

    // Subtotal before tax
    double subtotal = (bill.base_charge - bill.discount_amount) + bill.late_fee;

    // Calculate Tax
    bill.tax_amount = subtotal * TAX_RATE;

    // Final Total
    bill.total_payable = subtotal + bill.tax_amount;

    return bill;
}

// Generates and prints a formatted invoice to the console.
void generateInvoice(Customer customer, Vehicle vehicle, BillingRecord bill) {
    printf("\n");
    printDivider();
    printf("                 VEHICLE RENTAL INVOICE                 \n");
    printDivider();

    // Customer & Vehicle Info
    printf("CUSTOMER DETAILS:\n");
    printf("Name:  %s\n", customer.name);
    printf("Phone: %s\n", customer.phone);
    printf("ID:    %s\n\n", customer.id);

    printf("VEHICLE DETAILS:\n");
    printf("Model: %s\n", vehicle.make_model);
    printf("Rate:  Rs.%.2f / day\n", vehicle.daily_rate);
    printDivider();

    // Billing Breakdown
    printf("BILLING BREAKDOWN:\n");
    printf("Expected Rental Duration:      %d days\n", bill.expected_days);
    printf("Actual Days Kept:              %d days\n", bill.actual_days_kept);
    printf("Base Rental Charge:            Rs.%8.2f\n", bill.base_charge);

    if (bill.discount_amount > 0) {
        printf("Discount Applied:             -Rs.%8.2f\n", bill.discount_amount);
    }

    if (bill.late_fee > 0) {
        int late_days = bill.actual_days_kept - bill.expected_days;
        printf("Late Return Fee (%d days):      +Rs.%8.2f\n", late_days, bill.late_fee);
    }

    printf("Taxes (%.1f%%):                  +Rs.%8.2f\n", (TAX_RATE * 100), bill.tax_amount);
    printDivider();

    // Final Total
    printf("TOTAL AMOUNT PAYABLE:          Rs.%8.2f\n", bill.total_payable);
    printDivider();
    printf("        Thank you for choosing our rental service!      \n");
    printDivider();
    printf("\n");
}

// Billing driver (Vansh's original main, now called from the master menu)
void runBilling() {
    // Mock Data Setup (Normally fetched from a database)
    Vehicle myVehicle = {"V-1042", "Toyota Camry (Sedan)", 45.00};
    Customer myCustomer = {"C-8831", "Alex Johnson", "555-0198"};

    int expected_days, actual_days;
    double discount;

    printf("\n--- Vehicle Rental Billing System ---\n");

    printf("Enter expected rental days: ");
    if (scanf("%d", &expected_days) != 1) { clearInputBuffer(); printf("\nInvalid input!\n"); return; }

    printf("Enter actual days vehicle was kept: ");
    if (scanf("%d", &actual_days) != 1) { clearInputBuffer(); printf("\nInvalid input!\n"); return; }

    printf("Enter discount percentage (0-100): ");
    if (scanf("%lf", &discount) != 1) { clearInputBuffer(); printf("\nInvalid input!\n"); return; }

    BillingRecord final_bill = processBilling(myVehicle, expected_days, actual_days, discount);
    generateInvoice(myCustomer, myVehicle, final_bill);
}

// ---------- MASTER MENU (Core Architecture) (Om Sharma - me)

int main() {
    int i, choice;

    // Initialising all parking bays and spots as free
    for (i = 0; i < TOTAL_BAYS; i++) {
        bayFull[i] = 0;
    }
    for (i = 0; i < TOTAL_SPOTS; i++) {
        spotReserved[i] = 0;
    }

    if (!authenticateUser()) {
        printf("\nToo many failed attempts. System locked.\n");
        return 0;
    }

    // Master menu
    while (1) {
        printf("\n\n");
        printf("        SMART VEHICLE HUB - MASTER MENU           \n");
        printf("\n");
        printf("--- FLEET MANAGEMENT & SEGMENTATION ---\n");
        printf(" 1. Add New Vehicle\n");
        printf(" 2. Show All Vehicles\n");
        printf(" 3. Show Electric Vehicles Only\n");
        printf(" 4. Show Parking Bay Status\n");
        printf(" 5. Assign Parking Bay\n");
        printf(" 6. Rent / Return Vehicle (Change Status)\n");
        printf("\n--- BOOKING & SPOT RESERVATION ---\n");
        printf(" 7. Rent a Vehicle (Booking)\n");
        printf(" 8. 'Hold My Spot' Advance Reservation\n");
        printf(" 9. Check & Expire Old Spot Holds (30-min rule)\n");
        printf("10. Add / Update Car Wash Schedule\n");
        printf("11. Return Vehicle / Cancel Spot Hold\n");
        printf("12. View All Bookings\n");
        printf("\n--- BILLING & INVOICING ---\n");
        printf("13. Process Rental Billing & Generate Invoice\n");
        printf("\n 0. Logout & Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\nInvalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:  addVehicle();             break;
            case 2:  showAllVehicles();        break;
            case 3:  showEVOnly();             break;
            case 4:  showBays();               break;
            case 5:  assignBay();              break;
            case 6:  changeStatus();           break;
            case 7:  rentVehicle();            break;
            case 8:  holdMySpot();             break;
            case 9:  checkSpotExpiry();        break;
            case 10: scheduleCarWash();        break;
            case 11: completeOrCancelBooking();break;
            case 12: viewAllBookings();        break;
            case 13: runBilling();             break;
            case 0:
                printf("\nLogging out. Goodbye!\n");
                return 0;
            default:
                printf("\nWrong choice! Try again.\n");
        }
    }

    return 0;
}