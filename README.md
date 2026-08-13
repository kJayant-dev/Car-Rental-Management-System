
A light-weight, console-based Vehicle Rental Management System written in C++. This application allows rental agencies to manage their fleet, track vehicle availability, calculate rental bills, and persist data using local file storage.
🌟 Key Features

    ➕ Fleet Management: Add new vehicles to the inventory with details such as ID, model, plate number, category, and daily rental rate.

    📋 View Fleet: Display all registered vehicles in a clean, tabular format along with their current rental status (Available or Rented).

    🧾 Rental Booking & Invoicing: Rent out available vehicles for a specified number of days and instantly generate a total rental invoice.

    🔄 Vehicle Returns: Process returns for rented cars, automatically updating their status back to available.

    💾 Data Persistence: Automatically saves and loads fleet inventory data from a text file (rental_database.txt), preserving data between application runs.

📂 Project Structure
Plaintext

├── main.cpp                 # Source code containing Vehicle and RentalSystem classes
├── rental_database.txt      # Text-based database created automatically upon running
└── README.md                # Project documentation

🛠️ Data Model & Persistence

The system stores information using two primary C++ classes:

    Vehicle: Encapsulates properties such as ID, model, license plate, category, daily rent rate, and rental status.

    RentalSystem: Manages the collection of vehicles, handles file input/output (rental_database.txt), and processes business logic (renting, returning, billing).

The database uses tab-separated values (\t) for efficient reading and writing without requiring external third-party database dependencies.
🚀 Getting Started
Prerequisites

You need a C++ compiler installed on your system:

    GCC/G++ (Linux/MinGW for Windows)

    Clang (macOS)

     (Visual Studio)

 

 

🖥️ Usage Walkthrough

Upon launching the program, an interactive menu will prompt you for an action:
Plaintext

+---------------------------------------+
|        CAR RENTAL MANAGEMENT SYSTEM   |
+---------------------------------------+
1. Add Vehicle to Fleet
2. View All Vehicles
3. Rent a Car (Generate Invoice)
4. Return a Car
5. Exit System
Enter your choice:

Sample Workflow

    Add a Vehicle: Select 1 and enter details (e.g., ID: CAR001, Model: Toyota Camry, Plate: ABC-1234, Category: Sedan, Rate: 2500).

    View Fleet: Select 2 to display all cars and their availability status.

    Rent a Car: Select 3, enter CAR001, specify the number of days, and view the generated total bill.

    Return a Car: Select 4 and enter CAR001 to make it available for future rentals.

 
