#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
using namespace std;

// Structures
struct Car {
    char company[30];
    char carNo[15];
    int rent;
};

struct Service {
    char serviceName[30];
    int price;
};

struct ReservedCar {
    Car car;
    int days;
};

struct ReservedService {
    char serviceName[30];
    int price;
    int hours; // for WiFi service
};

// Global arrays
Car availableCars[10];
Service availableServices[10];
ReservedCar reservedCars[10];
ReservedService reservedServices[10];

int carCount = 0, serviceCount = 0;
int reservedCarCount = 0, reservedServiceCount = 0;

// Function prototypes
void loadCars();
void loadServices();
void mainMenu();
void availableCarsMenu();
void reservedCarsMenu();
void carDetailMenu(int carIndex, bool isReserved);
void serviceMenu();
void exitMenu();
void printReceipt();
int calculateWiFiPrice(int price_per_hour, int hours);

// Load cars from file
void loadCars() {
    ifstream fin("car.txt");
    carCount = 0;
    while (fin >> availableCars[carCount].company
               >> availableCars[carCount].carNo
               >> availableCars[carCount].rent) {
        carCount++;
    }
    fin.close();
}

// Load services from file
void loadServices() {
    ifstream fin("services.txt");
    serviceCount = 0;
    while (fin >> availableServices[serviceCount].serviceName
               >> availableServices[serviceCount].price) {
        serviceCount++;
    }
    fin.close();
}

// Main menu
void mainMenu() {
    int choice;
    do {
        cout << "\n--- Car Hiring System ---\n";
        cout << "1. Available Cars\n";
        cout << "2. Reserved Cars\n";
        cout << "3. Receipt\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: availableCarsMenu(); break;
            case 2: reservedCarsMenu(); break;
            case 3: printReceipt(); break;
            case 4: exitMenu(); break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}

// Available cars menu
void availableCarsMenu() {
    int choice;
    do {
        cout << "\n--- Available Cars ---\n";
        for (int i = 0; i < carCount; i++) {
            cout << i+1 << ". " << availableCars[i].company
                 << " | Car No: " << availableCars[i].carNo
                 << " | Rent/day: " << availableCars[i].rent << endl;
        }
        cout << carCount+1 << ". Return to Main Menu\n";

        cout << "Select a car: ";
        cin >> choice;

        if (choice >= 1 && choice <= carCount) {
            carDetailMenu(choice-1, false);
        } else if (choice == carCount+1) {
            break;
        } else {
            cout << "Invalid choice!\n";
            break;
        }
    } while (choice != carCount+1);
}

// Reserved cars menu
void reservedCarsMenu() {
    if (reservedCarCount == 0) {
        cout << "\n--- Reserved Cars ---\n";
        cout << "No cars reserved yet!\n";
        return;
    }

    int choice;
    do {
        cout << "\n--- Reserved Cars ---\n";
        for (int i = 0; i < reservedCarCount; i++) {
            cout << i+1 << ". " << reservedCars[i].car.company
                 << " | Car No: " << reservedCars[i].car.carNo
                 << " | Days: " << reservedCars[i].days << endl;
        }
        cout << reservedCarCount+1 << ". Return to Main Menu\n";

        cout << "Select a car: ";
        cin >> choice;

        if (choice >= 1 && choice <= reservedCarCount) {
            carDetailMenu(choice-1, true);
        } else if (choice == reservedCarCount+1) {
            break;
        } else {
            cout << "Invalid choice!\n";
            break;
        }
    } while (choice != reservedCarCount+1);
}

// Car detail menu
void carDetailMenu(int carIndex, bool isReserved) {
    int choice;

    if (isReserved) {
        cout << "\n--- Car Details ---\n";
        cout << "Company: " << reservedCars[carIndex].car.company << endl;
        cout << "Car No: " << reservedCars[carIndex].car.carNo << endl;
        cout << "Rent/day: " << reservedCars[carIndex].car.rent << endl;
        cout << "Reserved Days: " << reservedCars[carIndex].days << endl;
        cout << "\n1. Return to Car Menu\n";
        cout << "2. Return to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 2) {
            return; // Return to main menu (exit this function)
        }
    } else {
        cout << "\n--- Car Details ---\n";
        cout << "Company: " << availableCars[carIndex].company << endl;
        cout << "Car No: " << availableCars[carIndex].carNo << endl;
        cout << "Rent/day: " << availableCars[carIndex].rent << endl;
        cout << "\n1. Select this Car\n";
        cout << "2. Return to Car Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int days;
            cout << "Enter number of days to rent: ";
            cin >> days;

            reservedCars[reservedCarCount].car = availableCars[carIndex];
            reservedCars[reservedCarCount].days = days;
            reservedCarCount++;

            cout << "Car reserved successfully!\n";
            serviceMenu();
        }
    }
}

// Service menu
void serviceMenu() {
    int choice;
    do {
        cout << "\n--- Available Services ---\n";
        for (int i = 0; i < serviceCount; i++) {
            cout << i+1 << ". " << availableServices[i].serviceName
                 << " | Price: " << availableServices[i].price << endl;
        }
        cout << serviceCount+1 << ". Return to Car Menu\n";

        cout << "Select a service: ";
        cin >> choice;

        if (choice >= 1 && choice <= serviceCount) {
            // Check if it's WiFi service
            if (strcmp(availableServices[choice-1].serviceName, "WiFi") == 0) {
                int hours;
                cout << "Enter number of hours for WiFi: ";
                cin >> hours;

                strcpy(reservedServices[reservedServiceCount].serviceName, availableServices[choice-1].serviceName);
                reservedServices[reservedServiceCount].price = availableServices[choice-1].price;
                reservedServices[reservedServiceCount].hours = hours;
                reservedServiceCount++;
                cout << "WiFi service added for " << hours << " hours!\n";
            } else {
                ReservedService temp;
                strcpy(temp.serviceName, availableServices[choice-1].serviceName);
                temp.price = availableServices[choice-1].price;
                temp.hours = 0;

                reservedServices[reservedServiceCount] = temp;
                reservedServiceCount++;
                cout << "Service added successfully!\n";
            }
        } else if (choice == serviceCount+1) {
            break;
        } else {
            cout << "Invalid choice!\n";
        }
    } while (choice != serviceCount+1);
}

// Calculate WiFi price
int calculateWiFiPrice(int price_per_hour, int hours) {
    return price_per_hour * hours;
}

// Exit menu
void exitMenu() {
    cout << "\nThank you for using Car Hiring System!\n";
}

// Print receipt
void printReceipt() {
    cout << "\n--- Final Receipt ---\n";
    int total = 0;

    cout << "\nCars Reserved:\n";
    for (int i = 0; i < reservedCarCount; i++) {
        int bill = reservedCars[i].car.rent * reservedCars[i].days;
        cout << reservedCars[i].car.company << " | Car No: " << reservedCars[i].car.carNo
             << " | Days: " << reservedCars[i].days
             << " | Rent/day: " << reservedCars[i].car.rent
             << " | Total: " << bill << endl;
        total += bill;
    }

    cout << "\nServices Added:\n";
    for (int i = 0; i < reservedServiceCount; i++) {
        if (strcmp(reservedServices[i].serviceName, "WiFi") == 0) {
            int wifiTotal = calculateWiFiPrice(reservedServices[i].price, reservedServices[i].hours);
            cout << reservedServices[i].serviceName
                 << " | Hours: " << reservedServices[i].hours
                 << " | Price/hour: " << reservedServices[i].price
                 << " | Total: " << wifiTotal << endl;
            total += wifiTotal;
        } else {
            cout << reservedServices[i].serviceName
                 << " | Price: " << reservedServices[i].price << endl;
            total += reservedServices[i].price;
        }
    }

    cout << "\nGrand Total: " << total << endl;
}

int main() {
    loadCars();
    loadServices();
    mainMenu();
    return 0;
}
