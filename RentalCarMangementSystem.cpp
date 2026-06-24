#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class Vehicle {
private:
    string id;
    string model;
    string plateNumber;
    string category; 
    double rentPerDay;
    int isRented;   

public:
    
    Vehicle() {
    rentPerDay = 0.0;
    isRented = 0;
    }

    Vehicle(string i, string m, string p, string c, double r, int status) {
        id = i; 
        model = m; 
        plateNumber = p; 
        category = c; 
        rentPerDay = r; 
        isRented = status;
    }

    void inputVehicleDetails() {
        cout << "\n--- Enter Vehicle Details ---\n";
        cout << "Vehicle ID (e.g., CAR001): ";
        cin >> id;

        cin.ignore();
        
        cout << "Model/Name (e.g., Toyota Camry): ";
        getline(cin, model);
        
        cout << "License Plate Number: ";
        getline(cin, plateNumber);
        
        cout << "Category (Sedan/SUV/Luxury): ";
        getline(cin, category);
        
        cout << "Rental Price Per Day (Rs.): ";
        cin >> rentPerDay;
        
        isRented = 0; 
    }

    void displayVehicle() const {
    
    string statusStr;
    
    if (isRented == 1) {
        statusStr = "Rented";
    } 
    else {
        statusStr = "Available";
    }

    
    cout << left << setw(10) << id 
         << setw(20) << model 
         << setw(15) << plateNumber 
         << setw(12) << category 
         << setw(12) << rentPerDay 
         << setw(10) << statusStr << endl;
}

    
    string getId() const { 
        return id; 
    }
    string getModel() const { 
        return model; 
    }
    double getRentPerDay() const { 
        return rentPerDay;
     }
    int getStatus() const { 
        return isRented; 
    }
    
    void setStatus(int status) {
         isRented = status; 
         return ;
    }
    void setRentPrice(double newPrice) { 
        rentPerDay = newPrice;
        return ;
     }
    
    
    string getFileString() const {
        return id + "\t" + model + "\t" + plateNumber + "\t" + category + "\t" + 
               to_string(rentPerDay) + "\t" + to_string(isRented) + "\n";
    }
};

class RentalSystem {
private:
    string dbFile = "rental_database.txt";
    vector<Vehicle> inventory;

    
    void loadData() {
        inventory.clear();
        ifstream file(dbFile);
        if (!file.is_open()) {
            cout<<"file not found ";
            return ;
        }

        string id, model, plate, cat, rStr, statusStr;
        
        while (getline(file, id, '\t')) {
            if (id.empty() || id == "\n") {
                continue;
            }

            getline(file, model, '\t');
            getline(file, plate, '\t');
            getline(file, cat, '\t');
            getline(file, rStr, '\t');
            getline(file, statusStr, '\n'); 

            if (rStr.empty() || statusStr.empty()) {
                continue;
            }

            
            Vehicle v(id, model, plate, cat, stod(rStr), stoi(statusStr));
                inventory.push_back(v);
        }
        file.close();
    }

    void saveData() {
        ofstream file(dbFile, ios::trunc);
        for (const auto& vehicle : inventory) {
            file << vehicle.getFileString();
        }
        file.close();
    }

public:
    RentalSystem() {
        loadData();
    }

    void addVehicle() {
        Vehicle v;
        v.inputVehicleDetails();
        inventory.push_back(v);
        saveData();
        cout << "\n Vehicle registered to inventory database.\n";
    }

    void viewFleet() {
        if (inventory.empty()) {
            cout << "\n No vehicles registered in the inventory.\n";
            return;
        }

        cout << "\n====================================================================================\n";
        cout << left << setw(10) << "ID" << setw(20) << "Model" << setw(15) << "Plate No" 
             << setw(12) << "Category" << setw(12) << "Price/Day" << setw(10) << "Status" << endl;
        cout << "====================================================================================\n";
        
        for (const auto& v : inventory) {
            v.displayVehicle();
        }
        cout << "====================================================================================\n";
    }

    void processRental() {
        string searchId;
        int days;
        bool found = false;

        cout << "\n--- Book a Rental Car ---\n";
        cout << "Enter Vehicle ID: ";
        cin >> searchId;

        for (auto& v : inventory) {
            if (v.getId() == searchId) {
                found = true;
                if (v.getStatus() == 1) {
                    cout << "\n Sorry, this car is currently already out on rent.\n";
                    return;
                }

                cout << "Vehicle Match: " << v.getModel() << " | Rate: Rs. " << v.getRentPerDay() << "/day\n";
                cout << "Enter Number of Rental Days: ";
                cin >> days;

                double totalBill = days * v.getRentPerDay();
                v.setStatus(1); 
                saveData();     

                cout << "\n--------- RENTAL INVOICE ---------\n";
                cout << "Vehicle:    " << v.getModel() << "\n";
                cout << "Duration:   " << days << " days\n";
                cout << "----------------------------------\n";
                cout << "TOTAL BILL: Rs. " << totalBill << "\n";
                cout << "----------------------------------\n";
                break;
            }
        }
        if (!found) {
            cout << "\n Vehicle ID not found.\n";
        }
    }

    void processReturn() {
        string searchId;
        bool found = false;

        cout << "\n--- Return Rented Car ---\n";
        cout << "Enter Vehicle ID: ";
        cin >> searchId;

        for (auto& v : inventory) {
            if (v.getId() == searchId) {
                found = true;
                if (v.getStatus() == 0) {
                    cout << "\n This vehicle is already parked in the garage.\n";
                    return;
                }

                v.setStatus(0); 
                saveData();
                cout << "\n " << v.getModel() << " has been returned and marked available.\n";
                break;
            }
        }
        if (!found) cout << "\n Vehicle ID not found.\n";
    }
};


int main() {
    RentalSystem agency;
    int choice;

    do {
        
        cout << "\n\n+---------------------------------------+\n";
        cout << "|       CAR RENTAL MANAGEMENT SYSTEM     |\n";
        cout << "+---------------------------------------+\n";
        cout << "1. Add Vehicle to Fleet\n";
        cout << "2. View All Vehicles\n";
        cout << "3. Rent a Car (Generate Invoice)\n";
        cout << "4. Return a Car\n";
        cout << "5. Exit System\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: agency.addVehicle(); break;
            case 2: agency.viewFleet(); break;
            case 3: agency.processRental(); break;
            case 4: agency.processReturn(); break;
            case 5: cout << "\nThank You Visting Again\n"; break;
            default: cout << "\n Invalid option. Please select again.\n";
        }
    } while (choice != 5);

    return 0;
}