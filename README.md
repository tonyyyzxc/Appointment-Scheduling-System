# Appointment Scheduling System

A console-based appointment scheduling system written in C. Users can register, log in, and request appointments for document processing (e.g. BIR, Business Permit, Cedula, Barangay Clearance). Admins can manage available time slots and approve, decline, or set custom fees for appointments.

## Features

### User
- Register an account (username, password, full name, occupation, ID type, ID number)
- Log in with saved credentials
- Request an appointment by choosing an available time slot and document type
- View their own appointments and statuses
- Edit or cancel a pending appointment

### Admin
- Log in with a fixed admin account
- Set available appointment slots (date/time)
- View all appointments across users
- Approve or decline pending appointments
- Set a custom fee for non-predefined ("Other") document requests

### Documents & Pricing
Predefined documents with fixed prices:
| Document | Price |
|---|---|
| BIR | 100 |
| Business Permit | 500 |
| Cedula | 50 |
| Barangay Clearance | 150 |

Custom documents can also be requested; the admin sets the fee upon approval, and it's remembered for future requests of the same document.

### Appointment Status
| Status | Meaning |
|---|---|
| Pending | Waiting for admin review |
| Accepted | Approved by admin |
| Declined | Rejected by admin |
| Pending Custom Fee | Waiting for admin to set a fee for a custom document |
| Canceled | Canceled by the user |

## Data Persistence
- `UserINFO.txt` — logs registered user details
- `appointments_history.txt` — logs approved/declined appointment records

Note: appointments, slots, and login sessions are stored in memory only (arrays), so they reset each time the program restarts. Only the two files above persist across runs.

## Admin Credentials
```
Username: admin
Password: adminpass
```

## Requirements
- A C compiler (e.g. GCC via MinGW-w64/MSYS2 on Windows)
- Windows OS (uses `system("cls")` for screen clearing)

## How to Build & Run

**In a terminal (e.g. VSCode terminal):**
```
gcc Appointment_scheduling_System.c -o appointment.exe
.\appointment.exe
```

## Main Menu
```
1. Register User
2. Log In User
3. Log In Admin
4. Exit
```

## Project Limits
| Constant | Value |
|---|---|
| MAX_USERS | 10 |
| MAX_APPOINTMENTS | 10 |
| MAX_SLOT_SIZE | 10 |
| MAX_CUSTOM_DOCS | 10 |

These are fixed-size arrays, so the system currently supports up to 10 users, 10 appointments, 10 slots, and 10 custom documents at a time.

## Project Members/Developers:
- Alag, Anthony Albert
- Jalacdon, Sinead Alriz
- Gomez, Dhizzy

## Disclaimer
This project was developed for academic purposes as part of a school requirement. It is not intended for production or commercial use.