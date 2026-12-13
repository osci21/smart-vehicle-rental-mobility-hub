## Summary
Brief Overview of the Project
The Smart Vehicle Rental and Mobility Hub Management System is a console-based program written in C that lets a hub administrator run day-to-day rentals and parking from a single terminal. It keeps track of the fleet, assigns cars to the right parking bays, lets customers 'Hold My Spot' for 30 minutes before the reservation lapses, schedules car wash add-ons, and prints an itemized bill at the end.
## Objectives
•	Build a clean, menu-driven C program that makes use of arrays, structures, functions, and string handling.
•	Make the program enforce real parking rules on its own, like keeping petrol and diesel cars out of EV charging bays.
•	Add a 'Hold My Spot' feature that reserves a bay for 30 minutes and releases it automatically if the customer doesn't show up.
•	Calculate rental bills correctly, including discounts, late return fees, and tax.
1. Introduction
1.1 Background and Context
Mobility hubs today do a lot more than rent out cars. They also run EV charging bays, reserved parking zones, and basic services like car washing. In smaller setups all of this usually lives in paper registers or a few separate spreadsheets, and that is where things go wrong: a car gets double-booked, a petrol car ends up on an EV charger, or a late fee is worked out incorrectly. We chose to build this system in C so we could model these operations in a fast, structured terminal program that is easy to follow.
1.2 Problem Statement
Traditional parking lots and small rental desks usually run into four problems. Petrol or diesel cars block EV charging points (known as 'ICE-ing'), large SUVs and luxury cars end up in slots that don't suit them, drivers waste time hunting for a free bay when they arrive, and things like car washes and late returns get billed separately by hand. Our project handles all of this in one console application by combining fleet tracking, rule-based bay assignment, timed spot holds, and automatic invoicing.
1.3 Project Objectives
•	Protect the system with an admin login that allows up to 3 password attempts.
•	Keep a fleet inventory where the admin can add new cars, view every vehicle, or filter to show only Electric Vehicles (EVs).
•	Apply bay rules across 10 parking spots: Bays 1–3 for EVs only, Bays 4–6 for Luxury cars, Bays 7–8 for SUVs, and Bays 9–10 for Compact cars.
•	Let customers rent a vehicle or hold a parking spot in advance, with the hold cancelled automatically after 30 minutes.
•	Allow a Rinseless Wash or Full Interior Detailing slot to be added to a booking.
•	Print a clear console invoice that covers base rent, discounts, 1.5x late penalties, and 15% tax.
1.4 Scope of the Project
The program handles up to 20 vehicles, 10 smart parking bays, and 20 active bookings in a single run. It covers login, fleet management, bay allocation, spot reservations, expiry simulation, wash scheduling, and billing.
## 2. System Requirements
2.1 Functional Requirements
•	FR1 (Login Verification): Checks the administrator's credentials ('admin' / 'jiit128') and allows only 3 attempts.
•	FR2 (Fleet Management): Lets the admin register new vehicles (number, model, category, fuel type, daily rate), view the full fleet, and filter EVs.
•	FR3 (Rule-Based Bay Assignment): Checks that a bay is free and applies the EV-only, Luxury-only, and SUV size rules before a car is parked.
•	FR4 (Rentals and Advance Spot Holds): Creates rental bookings or reserves spots 1–10, each with a unique ID (starting from 101) and an optional wash slot.
•	FR5 (30-Minute Spot Expiry): Simulates elapsed time in minutes and frees a reserved spot automatically if the customer hasn't arrived within 30 minutes.
•	FR6 (Billing and Invoicing): Works out the total payable amount from the expected days, actual days kept, discount percentage, 1.5x late fee, and 15% tax.
2.2 Non-Functional Requirements
•	Usability: Simple numbered menus (0–13), with prompts that remind the user to use underscores in names and models.
•	Input Safety: A helper function, clearInputBuffer(), clears stray input so typing letters by mistake doesn't crash the program or send the menu into a loop.
•	Speed and Footprint: Runs instantly and uses very little memory, since it only relies on the standard C libraries (stdio.h and string.h).
2.3 Hardware and Software Requirements
•	Hardware: Any ordinary PC or laptop (Intel/AMD processor, 2 GB+ RAM, 50 MB of free disk space).
•	Software: Windows 10/11 or Ubuntu Linux; GCC compiler; Visual Studio Code or Code::Blocks.
## 3. Design and Implementation
3.1 Software Requirement Specification (SRS)
The system is a single-user administrative console. Its inputs are login credentials, vehicle details (registration plate, model, category code, fuel type, daily rate), bay numbers, customer names, simulated minutes, and rental days. Its outputs are confirmation messages, rule-violation warnings, fleet and booking lists, bay occupancy status, and formatted text invoices.
3.2 Flowchart
Figure 3.1 shows how control moves from the login screen to the Master Menu and then into the three main modules the team worked on:
                        [ START ]
                            │
                            ▼
          [ Admin Login (Max 3 Attempts) ] ──(Fail)──► [ System Locked / END ]
                            │ (Success)
                            ▼
               [ Master Menu (Options 0–13) ] ◄───────────────┐
                            │                                 │
        ┌───────────────────┼───────────────────┐             │
        ▼                   ▼                   ▼             │
 [ Options 1–6 ]     [ Options 7–12 ]    [ Option 13 ]        │
 Fleet and Bay Engine  Booking and Expiry    Billing and Invoice    │
        │                   │                   │             │
        └───────────────────┼───────────────────┘             │
                            │                                 │
                   (Choice != 0) ─────────────────────────────┘
                            │ (Choice == 0)
                            ▼
                [ Logout and Exit / END ]

Fig. 3.1: Program Control Flow and Module Dispatch
3.3 Data Structures Used
•	Parallel Arrays (Fleet and Bays): regNo[20][20], model[20][30], category[20], fuelType[20], status[20], rate[20], bay[20], and bayFull[10] store the vehicle details, and the same index always refers to the same car across all of them.
•	Parallel Arrays (Bookings and Timers): bookingId[20], customerName[20][30], carNo[20][20], bookingType[20], spotNumber[20], minutesElapsed[20], carWashAddon[20], washSlot[20][20], bookingStatus[20], and spotReserved[10] keep track of active rentals and spot holds.
•	C Structures (Billing Module): typedef struct blocks for Vehicle, Customer, and BillingRecord group the related billing fields together, so they can be passed neatly into processBilling() and generateInvoice().
•	Strings and Character Arrays: Character arrays are passed to strcmp() and strcpy() to search for car numbers and check passwords.
3.4 Code Snippets Demonstrating C Concepts
1. Login Authentication Loop (authenticateUser):
for (attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; attempt++) {
    printf("Enter Username: ");
    scanf("%19s", inputUser);
    printf("Enter Password: ");
    scanf("%19s", inputPass);

    if (strcmp(inputUser, ADMIN_USER) == 0 && strcmp(inputPass, ADMIN_PASS) == 0) {
        printf("\n[Access Granted] Welcome, Admin!\n");
        return 1;
    }
}

A for-loop with a width-limited scanf("%19s") prevents buffer overflow, and strcmp() checks the credentials.
2. Bay Assignment Validation Rules (assignBay):
// Anti-ICE-ing Rule: Petrol/Diesel cannot use Bays 1-3
if (chosenBay <= 3 & fuelType[carIndex] != 2) {
    printf("\nERROR: Bays 1-3 are ONLY for Electric Vehicles (EV)!\n");
    return;
}
// Luxury Car Rule: Luxury cars must use Bays 4-6
if (category[carIndex] == 3 & (chosenBay < 4 || chosenBay > 6)) {
    printf("\nERROR: Luxury cars can ONLY be parked in secure Bays 4-6!\n");
    return;
}
// SUV Size Rule: SUVs cannot fit in Compact Bays 9-10
if (category[carIndex] == 2 & chosenBay >= 9) {
    printf("\nERROR: SUV is too big for Compact Bays 9-10!\n");
    return;
}

Shows conditional logic that checks the fuel type and vehicle category before a parking bay is marked as occupied.
3. 30-Minute Spot Expiry Check (checkSpotExpiry):
if (bookingType[i] == 2 & bookingStatus[i] == 1) {
    minutesElapsed[i] = minutesElapsed[i] + addedMins;
    if (minutesElapsed[i] > 30) {
        bookingStatus[i] = 3; // Expired
        int freedSpot = spotNumber[i];
        spotReserved[freedSpot - 1] = 0; // Release spot
    }
}

Adds the elapsed time to each active spot reservation and frees the spot automatically once 30 minutes have passed.
4. Billing Calculation with Structs (processBilling):
BillingRecord processBilling(Vehicle vehicle, int expected_days, int actual_days, double discount_percentage) {
    BillingRecord bill;
    int late_days = calculateLateDays(expected_days, actual_days);
    bill.base_charge = expected_days * vehicle.daily_rate;
    bill.discount_amount = bill.base_charge * (discount_percentage / 100.0);
    bill.late_fee = late_days * (vehicle.daily_rate * LATE_FEE_MULTIPLIER);
    double subtotal = (bill.base_charge - bill.discount_amount) + bill.late_fee;
    bill.tax_amount = subtotal * TAX_RATE;
    bill.total_payable = subtotal + bill.tax_amount;
    return bill;
}

Shows how a struct is filled in with the base charge, late fee, and tax, then returned so the invoice can be generated.
3.5 Output Screenshots / Walkthroughs
Here are sample console outputs recorded while testing the bay validation and billing features:
--- PARKING BAY STATUS ---
Bays 1-3: EV Only | Bays 4-6: Luxury | Bays 7-8: SUV | Bays 9-10: Compact

Bay 1: [EMPTY]
Bay 2: [EMPTY]
...
Enter Car Number to park: UP32AB1234
Enter Bay Number (1 to 10): 2
ERROR: Bays 1-3 are ONLY for Electric Vehicles (EV)!

Fig. 3.2: System rejecting a petrol vehicle from EV Charging Bay 2
========================================================
                 VEHICLE RENTAL INVOICE                 
========================================================
CUSTOMER DETAILS:
Name:  Alex Johnson
Phone: 555-0198
ID:    C-8831

VEHICLE DETAILS:
Model: Toyota Camry (Sedan)
Rate:  Rs.45.00 / day
========================================================
BILLING BREAKDOWN:
Expected Rental Duration:      5 days
Actual Days Kept:              6 days
Base Rental Charge:            Rs.  225.00
Late Return Fee (1 days):      +Rs.   67.50
Taxes (15.0%):                 +Rs.   43.88
========================================================
TOTAL AMOUNT PAYABLE:          Rs.  336.38
========================================================
        Thank you for choosing our rental service!      
========================================================

Fig. 3.3: Generated invoice showing base rent, 1-day late fee (1.5x rate), and 15% tax
## 4. Conclusion
4.1 Summary and Achievement of Objectives
We built and tested the Smart Vehicle Rental and Mobility Hub Management System in C, and all of its modules work together through a single menu: login, bay segmentation, the 30-minute spot hold timer, and itemized billing. Working on this project gave our team hands-on experience in structuring a larger C program, avoiding input buffer bugs, and splitting the code cleanly among team members.
4.2 Future Work and Recommendations
•	File Handling (.dat / .txt): Save the vehicle and booking arrays to binary files so the data is still there after the program is closed.
•	Direct Billing Link: Connect runBilling() directly to the live regNo[] and rate[] arrays so that any newly added car can be billed on the spot.
•	Real-Time Clock and GUI: Use <time.h> for real system timestamps instead of typing minutes in manually, and build a graphical front-end.
## 5. References
•	[1] Department of CSE, JIIT Noida, Odd Semester 2026 and PowerPoint Slides.
•	[2] Y. Kanetkar, Let Us C, 21st ed. BPB Publications, 2025.
