# Traffic Violation Management System

A console-based C++ application for traffic police officers to digitally issue, manage, and track traffic violation challans.

## Problem Statement

Traffic violation records require centralized management. This system allows officers to record violations, calculate fines, and track payment status — all from a terminal interface with persistent file storage.

## Objectives

- To manage traffic violations digitally
- To eliminate paper-based challan processes
- To maintain a centralized record of all violations and payments

## Features

| Feature | Description |
|---|---|
| Officer Login | Secure login with ID & password (3 attempts max) |
| Duty Location | Officer sets their location right after login |
| Issue Challan | Record vehicle, owner, license & violations |
| Violation Catalogue | 10 preset violations with fixed fine amounts |
| Bill / Receipt | Auto-printed challan saved as `.txt` file |
| Search | Find all challans by vehicle number |
| View All | Table view of every challan on record |
| Mark as Paid | Update payment status of any challan |
| Today's Summary | Daily count, total fine, paid vs pending |

---

## Project Structure

traffic_violation_system.cpp   ← Main source file (single file project)
violations.txt                 ← Auto-created database file (all challans)
CH<id>_receipt.txt             ← Auto-generated receipt per challan
README.md                      ← This file


## How to Compile & Run

### Requirements
- C++17 or later
- g++ compiler (GCC)

### Steps

# Step 1: Compile
g++ traffic_violation_system.cpp -o traffic -std=c++17

# Step 2: Run
./traffic          # Linux / Mac
traffic.exe        # Windows


## Login Credentials (Hardcoded)

| Officer ID | Password | Name | Badge |
|---|---|---|---|
| officer1 | pass123 | Rajesh Kumar | MH-001 |
| officer2 | pass456 | Priya Sharma | MH-002 |
| admin | admin123 | Admin Officer | ADMIN |

> After 3 failed login attempts, the system locks automatically.

## Violation Catalogue & Fines

| Code | Violation | Fine (Rs.) |
|---|---|---|
| 1 | Over Speeding | 1000 |
| 2 | No Helmet | 500 |
| 3 | Signal Jump | 1000 |
| 4 | No Driving License | 2000 |
| 5 | Wrong Lane / Side | 500 |
| 6 | Drunk Driving | 5000 |
| 7 | No Seatbelt | 500 |
| 8 | Using Mobile While Driving | 1500 |
| 9 | No Insurance | 2000 |
| 10 | Overloading | 1000 |

## Data Storage Format

All challans are stored in `violations.txt` using a custom delimiter format:

---BEGIN_CHALLAN---
CH1741510423
09-03-2026 14:32:03
Andheri Signal, Mumbai
Rajesh Kumar
MH-001
MH12AB1234
Car
Amit Patil
MH1220230045
2
3|Signal Jump|1000
8|Using Mobile While Driving|1500
2500
Pending
---END_CHALLAN---



## C++ Concepts Used

| # | Concept | Where Used |
|---|---|---|
| 1 | `struct` | Challan, Violation, OfficerAccount |
| 2 | `vector<>` | Storing challans, violations list |
| 3 | File Handling (`fstream`) | Read/write violations.txt |
| 4 | Functions | Each feature is a separate function |
| 5 | Loops (`while`, `for`) | Menu, violation input, file reading |
| 6 | Conditionals (`if`, `switch`) | Menu navigation, validation |
| 7 | String Manipulation | `getline`, `toUpper`, `substr` |
| 8 | `iomanip` | Receipt formatting with `setw` |
| 9 | `ctime` | Auto date & time capture |
| 10 | `const` | Fixed officer accounts & violation catalogue |
| 11 | Pass by Reference (`&`) | Modifying structs inside functions |
| 12 | Nested Structs | `vector<Violation>` inside `Challan` |
| 13 | `istringstream` | Parsing file lines by delimiter |
| 14 | System Calls | `clear` / `cls` for screen clearing |

## Sample Challan Output

```
************************************************************
        TRAFFIC VIOLATION CHALLAN
        ITM Skills University - MH Traffic
************************************************************
Challan ID          : CH1741510423
Date & Time         : 09-03-2026 14:32:03
Location            : Andheri Signal, Mumbai
------------------------------------------------------------
Officer Name        : Rajesh Kumar
Badge No.           : MH-001
------------------------------------------------------------
Vehicle Number      : MH12AB1234
Vehicle Type        : Car
Owner Name          : Amit Patil
License No.         : MH1220230045
------------------------------------------------------------

  VIOLATIONS:
  Description                        Fine (Rs.)
  ---------------------------------------------
  Signal Jump                        1000
  Using Mobile While Driving         1500
------------------------------------------------------------
                          TOTAL FINE : Rs. 2500
Payment Status      : Pending

