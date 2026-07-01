#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>
#include "parking_system.h"
#include "auth.h"

using namespace std;

// Global system variables
ParkingSystem* globalSystem = nullptr;
int systemHour = 9; // Simulated system clock (24-hour format)
int systemMinute = 0;
bool isAdminLoggedIn = false;
string currentAdminUser = "";

// Forward declarations
void displayMainMenu();
void displayAdminMenu();
void handleUserOperations(ParkingSystem* system);
void handleAdminOperations(ParkingSystem* system);
void updateSystemTime();
void displaySystemTime();
string getValidatedInput(string prompt, string type);

// Utility: Get current simulated time
string getCurrentTime() {
    stringstream ss;
    ss << setfill('0') << setw(2) << systemHour << ":" << setw(2) << systemMinute;
    return ss.str();
}

// Utility: Validate plate number format
bool isValidPlateNumber(const string& plate) {
    if (plate.length() < 3 || plate.length() > 10) return false;
    for (char c : plate) {
        if (!isalnum(c)) return false;
    }
    return true;
}

// Utility: Validate vehicle type
bool isValidVehicleType(const string& type) {
    return (type == "Car" || type == "car" || type == "Bike" || type == "bike");
}

// Utility: Validate hour input
bool isValidHour(int hour) {
    return (hour >= 0 && hour <= 23);
}

// Utility: Validate minute input
bool isValidMinute(int minute) {
    return (minute >= 0 && minute <= 59);
}

// Get validated input from user
string getValidatedInput(string prompt, string type) {
    string input;
    bool valid = false;
    
    while (!valid) {
        cout << prompt;
        getline(cin, input);
        
        // Trim whitespace
        input.erase(0, input.find_first_not_of(" \t\n\r"));
        input.erase(input.find_last_not_of(" \t\n\r") + 1);
        
        if (input.empty()) {
            cout << "  ⚠️  Input cannot be empty. Please try again.\n";
            continue;
        }
        
        if (type == "plate") {
            if (isValidPlateNumber(input)) {
                valid = true;
            } else {
                cout << "  ⚠️  Invalid plate format! Use alphanumeric characters (3-10 chars).\n";
            }
        } else if (type == "type") {
            if (isValidVehicleType(input)) {
                valid = true;
            } else {
                cout << "  ⚠️  Invalid type! Enter 'Car' or 'Bike'.\n";
            }
        } else if (type == "password") {
            if (input.length() >= 4) {
                valid = true;
            } else {
                cout << "  ⚠️  Password must be at least 4 characters.\n";
            }
        } else {
            valid = true;
        }
    }
    
    return input;
}

// Get validated numeric input
int getValidatedNumber(string prompt, int min, int max) {
    string input;
    int number;
    bool valid = false;
    
    while (!valid) {
        cout << prompt;
        getline(cin, input);
        
        try {
            number = stoi(input);
            if (number >= min && number <= max) {
                valid = true;
            } else {
                cout << "  ⚠️  Please enter a number between " << min << " and " << max << ".\n";
            }
        } catch (...) {
            cout << "  ⚠️  Invalid input! Please enter a valid number.\n";
        }
    }
    
    return number;
}

void updateSystemTime() {
    cout << "\n  Enter new time in 24-hour format\n";
    int hour = getValidatedNumber("  Hour (0-23): ", 0, 23);
    int minute = getValidatedNumber("  Minute (0-59): ", 0, 59);
    systemHour = hour;
    systemMinute = minute;
    cout << "\n  ✅ System time updated to " << getCurrentTime() << "\n";
}

void displaySystemTime() {
    cout << "\n  📅 Current System Time: " << getCurrentTime() << " (24-hour format)\n";
}

void advanceSystemTime() {
    systemMinute += 30; // Advance by 30 minutes
    if (systemMinute >= 60) {
        systemMinute -= 60;
        systemHour++;
    }
    if (systemHour > 23) {
        systemHour = 0;
    }
    cout << "\n  ✅ System time advanced to " << getCurrentTime() << "\n";
}

void handleUserOperations(ParkingSystem* system) {
    while (true) {
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║    USER OPERATIONS - " << getCurrentTime() << "             ║\n";
        cout << "╚════════════════════════════════════════╝\n";
        cout << "  1. 🅿️  Park a Vehicle\n";
        cout << "  2. 🚪 Exit Vehicle (Generate Bill)\n";
        cout << "  3. 📊 View Parking Lot Status\n";
        cout << "  4. 🔍 Find Vehicle\n";
        cout << "  5. 🏠 Return to Main Menu\n";
        cout << "  Enter choice (1-5): ";
        
        string choice_str;
        getline(cin, choice_str);
        int choice;
        
        try {
            choice = stoi(choice_str);
        } catch (...) {
            cout << "  ⚠️  Invalid input! Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1: {
                cout << "\n  --- Park a Vehicle ---\n";
                string plate = getValidatedInput("  Enter Plate Number: ", "plate");
                string type = getValidatedInput("  Enter Type (Car/Bike): ", "type");
                
                if (system->parkVehicle(plate, type, systemHour, systemMinute)) {
                    cout << "  ✅ Vehicle parked successfully at " << getCurrentTime() << "\n";
                } else {
                    cout << "  ❌ Failed to park vehicle!\n";
                }
                break;
            }
            
            case 2: {
                cout << "\n  --- Exit Vehicle ---\n";
                string plate = getValidatedInput("  Enter Plate Number: ", "plate");
                int exitHour = getValidatedNumber("  Enter Exit Hour (0-23): ", 0, 23);
                int exitMinute = getValidatedNumber("  Enter Exit Minute (0-59): ", 0, 59);
                
                system->exitVehicle(plate, exitHour, exitMinute);
                break;
            }
            
            case 3:
                system->displayStatus();
                break;
            
            case 4: {
                cout << "\n  --- Find Vehicle ---\n";
                string plate = getValidatedInput("  Enter Plate Number: ", "plate");
                system->findVehicle(plate);
                break;
            }
            
            case 5:
                return;
            
            default:
                cout << "  ⚠️  Invalid choice! Please select options 1 to 5.\n";
        }
    }
}

void handleAdminOperations(ParkingSystem* system) {
    while (isAdminLoggedIn) {
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║  ADMIN PANEL - User: " << currentAdminUser << setfill(' ') << setw(18 - currentAdminUser.length()) << "║\n";
        cout << "╚════════════════════════════════════════╝\n";
        cout << "  1. ➕ Create New Parking Lot\n";
        cout << "  2. 🗑️  Delete Parking Lot\n";
        cout << "  3. 👁️  View All Parking Lots\n";
        cout << "  4. 📈 View Revenue Report\n";
        cout << "  5. ⏰ Update System Time\n";
        cout << "  6. ⏩ Advance Time (30 mins)\n";
        cout << "  7. 🔄 Export Data to JSON\n";
        cout << "  8. 🚪 Logout\n";
        cout << "  Enter choice (1-8): ";
        
        string choice_str;
        getline(cin, choice_str);
        int choice;
        
        try {
            choice = stoi(choice_str);
        } catch (...) {
            cout << "  ⚠️  Invalid input! Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1: {
                cout << "\n  --- Create Parking Lot ---\n";
                string name = getValidatedInput("  Enter Lot Name: ", "text");
                int capacity = getValidatedNumber("  Enter Capacity: ", 1, 10000);
                
                if (system->createParkingLot(name, capacity)) {
                    cout << "  ✅ Parking lot created successfully!\n";
                } else {
                    cout << "  ❌ Failed to create parking lot (may already exist).\n";
                }
                break;
            }
            
            case 2: {
                cout << "\n  --- Delete Parking Lot ---\n";
                string name = getValidatedInput("  Enter Lot Name to Delete: ", "text");
                if (system->deleteParkingLot(name)) {
                    cout << "  ✅ Parking lot deleted successfully!\n";
                } else {
                    cout << "  ❌ Parking lot not found!\n";
                }
                break;
            }
            
            case 3:
                system->viewAllParkingLots();
                break;
            
            case 4:
                system->generateRevenueReport();
                break;
            
            case 5:
                updateSystemTime();
                break;
            
            case 6:
                advanceSystemTime();
                break;
            
            case 7:
                system->exportToJSON("parking_data.json");
                break;
            
            case 8:
                isAdminLoggedIn = false;
                currentAdminUser = "";
                cout << "\n  ✅ Logged out successfully!\n";
                return;
            
            default:
                cout << "  ⚠️  Invalid choice! Please select options 1 to 8.\n";
        }
    }
}

void displayMainMenu() {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║  SMART PARKING MANAGEMENT SYSTEM v2.0  ║\n";
    cout << "║         Current Time: " << getCurrentTime() << "          ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << "  1. 👤 User Operations\n";
    cout << "  2. 🔐 Admin Login\n";
    cout << "  3. ℹ️  System Info\n";
    cout << "  4. 🚪 Exit\n";
    cout << "  Enter choice (1-4): ";
}

int main() {
    // Initialize system
    globalSystem = new ParkingSystem();
    
    // Create default parking lot
    globalSystem->createParkingLot("Main Lot", 20);
    globalSystem->createParkingLot("North Wing", 15);
    
    // Initialize authentication
    AuthManager authManager;
    authManager.initializeDefaults();
    
    int choice;
    bool running = true;
    
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║   Welcome to Smart Parking System v2   ║\n";
    cout << "║          Enhanced Edition              ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    
    while (running) {
        displayMainMenu();
        
        string choice_str;
        getline(cin, choice_str);
        
        try {
            choice = stoi(choice_str);
        } catch (...) {
            cout << "  ⚠️  Invalid input! Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                handleUserOperations(globalSystem);
                break;
            
            case 2: {
                cout << "\n  --- Admin Login ---\n";
                string username = getValidatedInput("  Username: ", "text");
                string password = getValidatedInput("  Password: ", "password");
                
                if (authManager.authenticate(username, password)) {
                    isAdminLoggedIn = true;
                    currentAdminUser = username;
                    cout << "\n  ✅ Login successful!\n";
                    handleAdminOperations(globalSystem);
                } else {
                    cout << "\n  ❌ Invalid credentials!\n";
                }
                break;
            }
            
            case 3:
                cout << "\n╔════════════════════════════════════════╗\n";
                cout << "║         SYSTEM INFORMATION            ║\n";
                cout << "╠════════════════════════════════════════╣\n";
                cout << "║ Version: 2.0 (Enhanced)               ║\n";
                cout << "║ Features:                              ║\n";
                cout << "║ ✓ Multi-lot Management                 ║\n";
                cout << "║ ✓ Input Validation                     ║\n";
                cout << "║ ✓ Admin Authentication                 ║\n";
                cout << "║ ✓ System Clock (24-hour)               ║\n";
                cout << "║ ✓ JSON Data Export                     ║\n";
                cout << "║ ✓ Revenue Reporting                    ║\n";
                cout << "║ ✓ Enhanced Error Handling              ║\n";
                cout << "╚════════════════════════════════════════╝\n";
                displaySystemTime();
                break;
            
            case 4:
                globalSystem->exportToJSON("parking_data.json");
                cout << "\n  ✅ Data saved to parking_data.json\n";
                cout << "  👋 Thank you for using Smart Parking System!\n\n";
                running = false;
                break;
            
            default:
                cout << "  ⚠️  Invalid choice! Please select options 1 to 4.\n";
        }
    }
    
    delete globalSystem;
    return 0;
}
