# Smart Vehicle Rental and Mobility Hub

A menu-driven C program for managing a small vehicle rental desk and smart parking lot from the terminal. Built using standard C (`stdio.h` and `string.h`) with parallel arrays and `struct` records.

## What It Does
- **Admin Login:** Locks the terminal after 3 failed login attempts (`admin` / `jiit128`).
- **Fleet & Bay Rules:** Tracks up to 20 cars and enforces parking rules across 10 bays:
  - Bays 1–3: EVs only (blocks petrol/diesel cars)
  - Bays 4–6: Luxury cars only
  - Bays 7–8: SUVs
  - Bays 9–10: Compact cars (blocks SUVs)
- **Hold My Spot:** Reserves a parking spot for a 30-minute grace period and automatically frees it if the driver doesn't arrive within 30 simulated minutes.
- **Wash Add-ons & Billing:** Lets you attach a rinseless wash or detailing slot to a booking, and generates an itemized console bill with discounts, 1.5x late return penalties, and 15% tax.

## How to Run
Compile with GCC:
```bash
gcc Project_Smart_Vehicle_Rental_and_Mobility_Hub.c -o hub
./hub
```

## Current Limitations
Everything runs in memory—closing the program resets the fleet and bookings (file persistence isn't added yet).

The billing module currently calculates invoices using sample vehicle/customer structs rather than pulling directly from the live fleet array.

The 30-minute spot hold timer advances via manual minute input rather than system clock timestamps.
