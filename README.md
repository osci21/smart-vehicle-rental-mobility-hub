# Smart Vehicle Rental and Mobility Hub Management System

A console-based application written in C that allows a hub administrator to manage vehicle rentals, rule-based smart parking bays, timed spot reservations, car wash add-ons, and automated invoicing from a single terminal.

## Problem Statement
Traditional parking lots and small rental desks commonly run into four issues:
- Petrol and diesel vehicles blocking EV charging points ("ICE-ing")
- Large SUVs and luxury vehicles assigned to incompatible parking slots
- Drivers wasting time searching for open bays upon arrival
- Manual calculation errors for late return penalties and add-on services

This program solves all four in a single C application by combining fleet tracking, automated bay enforcement, 30-minute spot holds, and structured billing.

## Key Features
- **Admin Authentication:** Protects system access with a login check (3 attempts allowed before lockout) and input buffer clearing (`clearInputBuffer()`) to prevent invalid-input loops.
- **Fleet Management:** Stores up to 20 vehicles with registration numbers, models, categories (Compact, SUV, Luxury), fuel types (Petrol/Diesel, EV), daily rates, and availability status, including an EV-only filter.
- **Rule-Based Bay Allocation (10 Smart Bays):**
  - **Bays 1–3:** Electric Vehicles (EV) only (blocks petrol/diesel vehicles)
  - **Bays 4–6:** Luxury vehicles only
  - **Bays 7–8:** Full-size SUVs
  - **Bays 9–10:** Compact cars (blocks full-size SUVs)
- **"Hold My Spot" Advance Reservations:** Reserves spots 1–10 with unique booking IDs (starting from 101) for a 30-minute grace period, automatically releasing expired holds when simulated time exceeds 30 minutes.
- **Car Wash Add-Ons:** Supports scheduling an Eco Rinseless Wash or Full Interior Detailing slot alongside a rental or spot hold.
- **Automated Billing & Invoicing:** Uses C `struct` types (`Vehicle`, `Customer`, `BillingRecord`) to generate itemized console invoices covering base rent, percentage discounts, 1.5x daily late return fees, and 15% tax.

## Program Control Flow

[ START ]
    │
    ▼
[ Admin Login (Max 3 Attempts) ] ──(Fail)──► [ System Locked / END ]
    │ (Success)
    ▼
[ Master Menu (Options 0–13) ] ◄───────────────┐
    │                                          │
    ├──► [ Options 1–6 ]  Fleet & Bay Engine   │
    ├──► [ Options 7–12 ] Booking & Expiry     │
    └──► [ Option 13 ]    Billing & Invoice    │
                          │                    │
                 (Choice != 0) ────────────────┘
                          │ (Choice == 0)
                          ▼
              [ Logout and Exit / END ]


How to run:
Requires a standard C compiler (such as GCC) and uses only standard headers
gcc Project_Smart_Vehicle_Rental_and_Mobility_Hub.c -o smart_vehicle_hub
./smart_vehicle_hub

Demo login:
<img width="538" height="795" alt="image" src="https://github.com/user-attachments/assets/1c15f24b-08cb-4cd7-8fa7-6087d6d4f082" />

<img width="841" height="395" alt="image" src="https://github.com/user-attachments/assets/4392ae09-6d44-432f-a66a-48701c386633" />
Will loop again to the main menu

<img width="288" height="83" alt="image" src="https://github.com/user-attachments/assets/1b8a12f9-9ae5-4364-9c69-e7438eebdbd8" />

<img width="797" height="315" alt="image" src="https://github.com/user-attachments/assets/f3614e06-1ecb-40d8-a5b9-77c2b7c5287d" />
<img width="1222" height="110" alt="image" src="https://github.com/user-attachments/assets/2cab01cd-5ca3-4f3c-aac2-361ff3b27d3a" />



Similarly all functions work!!! (Except Billing and Invoicing - only an idea)
