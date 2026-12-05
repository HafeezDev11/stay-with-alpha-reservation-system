<p align="center">
  <img src="./Stay%20With%20Alpha%20Reservation%20Banner.png" alt="Stay With Alpha" width="100%">
</p>

# Stay With Alpha – Reservation Management System

![Language](https://img.shields.io/badge/Language-C++-00599C?logo=cplusplus)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)
![Project](https://img.shields.io/badge/Project-Academic-orange)

## Project Overview

Stay With Alpha is a console-based reservation management system developed using C++. The system allows customers to manage staycation reservations and enables staff to monitor bookings and generate sales reports.

This project was developed as a group assignment for CSC404 at Universiti Teknologi MARA (UiTM), Tapah Campus.

## Key Features

### Customer Module
- Make new reservations
- Search reservations using Booking ID
- Update existing reservations
- Cancel reservations
- Automatic Booking ID generation
- Automatic payment, discount and tax calculation

### Staff Module
- View all reservations
- Search customer reservations
- Generate sales reports
- Analyse accommodation popularity
- Analyse state booking performance

### Data Management
- File-based data storage
- Automatic reservation data loading
- Persistent reservation records

## Accommodation Types

- Hotel
- Resort
- Chalet
- Homestay
- Glamping

## Programming Concepts Applied

- Structures
- Arrays
- Functions
- Pointers
- Pass by reference
- Conditional statements
- Loops
- File handling
- Basic input validation

## Technologies Used

| Technology | Purpose |
|------------|---------|
| C++ | Programming language |
| Visual Studio Code | Development environment |
| GCC / MinGW-w64 | Compiler |
| Text Files | Data storage |

## How to Run

Make sure a C++ compiler is installed on your computer.

Compile the program:

```bash
g++ Stay_With_Alpha.cpp -o StayWithAlpha.exe
```

Run the program on Windows:

```powershell
.\StayWithAlpha.exe
```

## Project Structure

```text
StayWithAlpha/
├── Stay_With_Alpha.cpp
├── README.md
└── .gitignore
```

Reservation data files are generated automatically during program execution and are excluded from this repository for privacy purposes.

## Testing

The following core functionalities have been tested:

- [x] Make Reservation
- [x] Search Reservation
- [x] Update Reservation
- [x] Cancel Reservation
- [x] Payment Calculation
- [x] Report Generation
- [x] Data Persistence

## Future Improvements

- Graphical user interface (GUI)
- Database integration
- Improved input validation
- Staff authentication
- Improved data security
- Enhanced reporting system

## Academic Information

- Course: CSC404
- Programme: Bachelor of Computer Science (Hons.)
- University: Universiti Teknologi MARA (UiTM)
- Campus: Tapah, Perak
- Project Type: Group Assignment

## My Role & Contributions

**Role: Lead Developer**

As the developer responsible for the system implementation, my contributions included:

- Designing the overall program structure and system workflow.
- Developing the customer and staff modules.
- Implementing reservation management functionalities (CRUD).
- Developing automated payment, discount and tax calculations.
- Implementing file handling and persistent data storage.
- Developing sales reports and booking performance analysis.
- Integrating, debugging and testing the system.
- Preparing project documentation and GitHub repository.

This project was completed as a group assignment, with my primary responsibility focused on software development and system implementation.

## Acknowledgements

Special thanks to all group members and our course lecturer for their contributions and guidance throughout the development of this project.

---

Developed as part of an academic project to demonstrate fundamental C++ programming and problem-solving skills.
