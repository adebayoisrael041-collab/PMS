#ifndef PARKING_SYSTEM_H
#define PARKING_SYSTEM_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cmath>

using namespace std;

// Structure to represent a parked vehicle with timestamp
struct VehicleRecord {
    string plateNumber;
    string type; // "Car" or "Bike"
    int entryHour;
    int entryMinute;
    int exitHour;
    int exitMinute;
    double fee;
    bool isActive;
    string timestamp;
    
    VehicleRecord(string plate, string t, int eHour, int eMin) 
        : plateNumber(plate), type(t), entryHour(eHour), entryMinute(eMin),
          exitHour(-1), exitMinute(-1), fee(0.0), isActive(true) {
        createTimestamp();
    }
    
    void createTimestamp() {
        stringstream ss;
        ss << setfill('0') << setw(2) << entryHour << ":" << setw(2) << entryMinute;
        timestamp = ss.str();
    }
};

// Enhanced Parking Lot class
class ParkingLot {
private:
    string lotName;
    int totalSlots;
    int occupiedSlots;
    double totalEarnings;
    vector<VehicleRecord> parkedVehicles;
    vector<VehicleRecord> exitHistory; // Track all vehicles that have exited
    
public:
    ParkingLot(string name, int capacity) 
        : lotName(name), totalSlots(capacity), occupiedSlots(0), totalEarnings(0.0) {}
    
    string getLotName() { return lotName; }
    int getTotalSlots() { return totalSlots; }
    int getOccupiedSlots() { return occupiedSlots; }
    int getAvailableSlots() { return totalSlots - occupiedSlots; }
    double getTotalEarnings() { return totalEarnings; }
    vector<VehicleRecord>& getParkedVehicles() { return parkedVehicles; }
    vector<VehicleRecord>& getExitHistory() { return exitHistory; }
    
    bool isFull() { return occupiedSlots >= totalSlots; }
    
    bool parkVehicle(string plate, string type, int entryHour, int entryMinute) {
        if (isFull()) {
            cout << "  ❌ ERROR: " << lotName << " is at full capacity!\n";
            return false;
        }
        
        // Check if vehicle already parked
        for (auto& v : parkedVehicles) {
            if (v.plateNumber == plate) {
                cout << "  ❌ ERROR: Vehicle " << plate << " is already parked in this lot!\n";
                return false;
            }
        }
        
        parkedVehicles.push_back(VehicleRecord(plate, type, entryHour, entryMinute));
        occupiedSlots++;
        
        cout << "  ✅ " << type << " [" << plate << "] parked in " << lotName 
             << " at " << setfill('0') << setw(2) << entryHour << ":" 
             << setw(2) << entryMinute << "\n";
        return true;
    }
    
    void exitVehicle(string plate, int exitHour, int exitMinute) {
        for (size_t i = 0; i < parkedVehicles.size(); ++i) {
            if (parkedVehicles[i].plateNumber == plate) {
                VehicleRecord& v = parkedVehicles[i];
                v.exitHour = exitHour;
                v.exitMinute = exitMinute;
                
                // Calculate duration in minutes
                int totalMinutesStayed = (exitHour * 60 + exitMinute) - 
                                        (v.entryHour * 60 + v.entryMinute);
                
                if (totalMinutesStayed <= 0) {
                    totalMinutesStayed = 60; // Minimum 1 hour
                }
                
                // Calculate fee (fractional hours)
                double hoursStayed = totalMinutesStayed / 60.0;
                double rate = (v.type == "Car" || v.type == "car") ? 5.0 : 2.0;
                v.fee = ceil(hoursStayed * rate * 100.0) / 100.0; // Round up to 2 decimals
                
                totalEarnings += v.fee;
                v.isActive = false;
                occupiedSlots--;
                exitHistory.push_back(v);
                
                // Print receipt
                printReceipt(v, lotName, hoursStayed);
                
                // Remove from active vehicles
                parkedVehicles.erase(parkedVehicles.begin() + i);
                return;
            }
        }
        cout << "  ❌ ERROR: Vehicle " << plate << " not found in " << lotName << "!\n";
    }
    
    void findVehicle(string plate) {
        for (auto& v : parkedVehicles) {
            if (v.plateNumber == plate) {
                cout << "\n  🚗 Vehicle Found (Active):\n";
                cout << "  └─ Plate: " << v.plateNumber << "\n";
                cout << "  └─ Type: " << v.type << "\n";
                cout << "  └─ Entry Time: " << setfill('0') << setw(2) << v.entryHour 
                     << ":" << setw(2) << v.entryMinute << "\n";
                return;
            }
        }
        cout << "  ❌ Vehicle " << plate << " not currently parked here!\n";
    }
    
    void displayStatus() {
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║     " << lotName << setfill(' ') << setw(30 - lotName.length()) << "║\n";
        cout << "╠════════════════════════════════════════╣\n";
        cout << "║ Available Slots  : " << setfill(' ') << setw(16) << getAvailableSlots() 
             << " / " << setw(4) << totalSlots << " ║\n";
        cout << "║ Vehicles Parked  : " << setw(20) << occupiedSlots << "║\n";
        cout << "║ Lot Occupancy    : " << fixed << setprecision(1) 
             << setw(19) << (double(occupiedSlots) / totalSlots * 100) << "%║\n";
        cout << "║ Total Revenue    : $" << fixed << setprecision(2) 
             << setw(17) << totalEarnings << " ║\n";
        cout << "╚════════════════════════════════════════╝\n";
    }
    
    void printReceipt(const VehicleRecord& v, const string& lot, double hours) {
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║       PARKING RECEIPT GENERATED         ║\n";
        cout << "╠════════════════════════════════════════╣\n";
        cout << "║ Lot Name         : " << setfill(' ') << setw(18) << lot << "║\n";
        cout << "║ Vehicle Plate    : " << setw(18) << v.plateNumber << "║\n";
        cout << "║ Vehicle Type     : " << setw(18) << v.type << "║\n";
        cout << "║ Entry Time       : " << setfill('0') << setw(2) << v.entryHour 
             << ":" << setw(2) << v.entryMinute << setfill(' ') << setw(12) << "║\n";
        cout << "║ Exit Time        : " << setfill('0') << setw(2) << v.exitHour 
             << ":" << setw(2) << v.exitMinute << setfill(' ') << setw(12) << "║\n";
        cout << "║ Duration         : " << fixed << setprecision(2) << setw(17) << hours 
             << "h║\n";
        cout << "║ Rate             : $" << fixed << setprecision(2) 
             << setw(16) << ((v.type == "Car" || v.type == "car") ? 5.0 : 2.0) << "/h║\n";
        cout << "║ Total Fee        : $" << fixed << setprecision(2) << setw(16) << v.fee << " ║\n";
        cout << "╚════════════════════════════════════════╝\n";
    }
};

// Parking System (manages multiple lots)
class ParkingSystem {
private:
    map<string, ParkingLot*> parkingLots;
    
public:
    ~ParkingSystem() {
        for (auto& lot : parkingLots) {
            delete lot.second;
        }
    }
    
    bool createParkingLot(string name, int capacity) {
        if (parkingLots.find(name) != parkingLots.end()) {
            cout << "  ❌ Parking lot \"" << name << "\" already exists!\n";
            return false;
        }
        parkingLots[name] = new ParkingLot(name, capacity);
        cout << "  ✅ Parking lot \"" << name << "\" created with " << capacity << " slots.\n";
        return true;
    }
    
    bool deleteParkingLot(string name) {
        auto it = parkingLots.find(name);
        if (it != parkingLots.end()) {
            delete it->second;
            parkingLots.erase(it);
            return true;
        }
        return false;
    }
    
    ParkingLot* getParkingLot(string name) {
        auto it = parkingLots.find(name);
        return (it != parkingLots.end()) ? it->second : nullptr;
    }
    
    bool parkVehicle(string plate, string type, int entryHour, int entryMinute) {
        if (parkingLots.empty()) {
            cout << "  ❌ No parking lots available!\n";
            return false;
        }
        
        // Try to park in the first lot with available space
        for (auto& lot : parkingLots) {
            if (!lot.second->isFull()) {
                return lot.second->parkVehicle(plate, type, entryHour, entryMinute);
            }
        }
        
        cout << "  ❌ All parking lots are full!\n";
        return false;
    }
    
    void exitVehicle(string plate, int exitHour, int exitMinute) {
        // Find and remove vehicle from any lot
        for (auto& lot : parkingLots) {
            auto& vehicles = lot.second->getParkedVehicles();
            for (auto& v : vehicles) {
                if (v.plateNumber == plate) {
                    lot.second->exitVehicle(plate, exitHour, exitMinute);
                    return;
                }
            }
        }
        cout << "  ❌ Vehicle " << plate << " not found in any parking lot!\n";
    }
    
    void findVehicle(string plate) {
        for (auto& lot : parkingLots) {
            auto& vehicles = lot.second->getParkedVehicles();
            for (auto& v : vehicles) {
                if (v.plateNumber == plate) {
                    lot.second->findVehicle(plate);
                    return;
                }
            }
        }
        cout << "  ❌ Vehicle " << plate << " not found!\n";
    }
    
    void displayStatus() {
        if (parkingLots.empty()) {
            cout << "  ⚠️  No parking lots available!\n";
            return;
        }
        
        for (auto& lot : parkingLots) {
            lot.second->displayStatus();
        }
    }
    
    void viewAllParkingLots() {
        if (parkingLots.empty()) {
            cout << "  ⚠️  No parking lots exist!\n";
            return;
        }
        
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║       ALL PARKING LOTS SUMMARY          ║\n";
        cout << "╠════════════════════════════════════════╣\n";
        
        double totalRevenue = 0.0;
        int totalVehicles = 0;
        int totalCapacity = 0;
        
        for (auto& lot : parkingLots) {
            ParkingLot* pLot = lot.second;
            totalRevenue += pLot->getTotalEarnings();
            totalVehicles += pLot->getOccupiedSlots();
            totalCapacity += pLot->getTotalSlots();
            
            cout << "║ Lot: " << setfill(' ') << setw(32) << pLot->getLotName() << "║\n";
            cout << "║   Capacity: " << setw(26) << pLot->getTotalSlots() << " ║\n";
            cout << "║   Parked: " << setw(28) << pLot->getOccupiedSlots() << " ║\n";
            cout << "║   Revenue: $" << fixed << setprecision(2) << setw(24) 
                 << pLot->getTotalEarnings() << " ║\n";
        }
        
        cout << "╠════════════════════════════════════════╣\n";
        cout << "║ Total Capacity   : " << setw(19) << totalCapacity << " ║\n";
        cout << "║ Total Vehicles   : " << setw(19) << totalVehicles << " ║\n";
        cout << "║ Total Revenue    : $" << fixed << setprecision(2) 
             << setw(16) << totalRevenue << " ║\n";
        cout << "╚════════════════════════════════════════╝\n";
    }
    
    void generateRevenueReport() {
        if (parkingLots.empty()) {
            cout << "  ⚠️  No parking lots exist!\n";
            return;
        }
        
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║         REVENUE REPORT                 ║\n";
        cout << "╠════════════════════════════════════════╣\n";
        
        double totalRevenue = 0.0;
        int totalTransactions = 0;
        
        for (auto& lot : parkingLots) {
            ParkingLot* pLot = lot.second;
            double lotRevenue = pLot->getTotalEarnings();
            int transactions = pLot->getExitHistory().size();
            
            totalRevenue += lotRevenue;
            totalTransactions += transactions;
            
            cout << "║ " << setfill(' ') << setw(36) << pLot->getLotName() << " ║\n";
            cout << "║   Revenue: $" << fixed << setprecision(2) << setw(23) << lotRevenue << " ║\n";
            cout << "║   Transactions: " << setw(21) << transactions << " ║\n";
        }
        
        cout << "╠════════════════════════════════════════╣\n";
        cout << "║ TOTAL REVENUE    : $" << fixed << setprecision(2) << setw(16) 
             << totalRevenue << " ║\n";
        cout << "║ TOTAL TRANS.     : " << setw(19) << totalTransactions << " ║\n";
        cout << "║ AVG. PER TRANS.  : $" << fixed << setprecision(2) 
             << setw(16) << (totalTransactions > 0 ? totalRevenue / totalTransactions : 0) << " ║\n";
        cout << "╚════════════════════════════════════════╝\n";
    }
    
    void exportToJSON(string filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "  ❌ Failed to open file " << filename << "\n";
            return;
        }
        
        file << "{\n  \"parking_system\": {\n";
        file << "    \"parking_lots\": [\n";
        
        bool firstLot = true;
        for (auto& lot : parkingLots) {
            if (!firstLot) file << ",\n";
            firstLot = false;
            
            ParkingLot* pLot = lot.second;
            file << "      {\n";
            file << "        \"name\": \"" << pLot->getLotName() << "\",\n";
            file << "        \"total_slots\": " << pLot->getTotalSlots() << ",\n";
            file << "        \"occupied_slots\": " << pLot->getOccupiedSlots() << ",\n";
            file << "        \"total_earnings\": " << fixed << setprecision(2) 
                 << pLot->getTotalEarnings() << ",\n";
            file << "        \"parked_vehicles\": [\n";
            
            bool firstVehicle = true;
            for (auto& v : pLot->getParkedVehicles()) {
                if (!firstVehicle) file << ",\n";
                firstVehicle = false;
                
                file << "          {\n";
                file << "            \"plate\": \"" << v.plateNumber << "\",\n";
                file << "            \"type\": \"" << v.type << "\",\n";
                file << "            \"entry_time\": \"" << setfill('0') << setw(2) 
                     << v.entryHour << ":" << setw(2) << v.entryMinute << "\",\n";
                file << "            \"status\": \"active\"\n";
                file << "          }";
            }
            
            file << "\n        ]\n";
            file << "      }";
        }
        
        file << "\n    ]\n";
        file << "  }\n";
        file << "}\n";
        
        file.close();
        cout << "  ✅ Data exported to " << filename << " successfully!\n";
    }
};

#endif // PARKING_SYSTEM_H
