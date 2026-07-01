# Smart Parking Management System v2.0

An enhanced console-based parking lot management system with multi-lot support, authentication, and comprehensive data management.

## 🚀 Features

### ✨ Enhanced Features (v2.0)
- **Multi-Parking Lot Management**: Create and manage multiple parking lots with different capacities
- **Admin Authentication**: Secure login with username/password and account locking
- **Input Validation**: Comprehensive validation for all user inputs
- **System Clock**: Simulated 24-hour clock with manual adjustment and auto-advance
- **Data Persistence**: Export parking data to JSON format
- **Revenue Reporting**: Detailed revenue analytics and statistics
- **Vehicle Tracking**: Track active and historical vehicle records
- **Enhanced Error Handling**: Graceful error management with user-friendly messages

### Core Features
- 🅿️  **Park Vehicles**: Enter vehicle details with validation
- 🚪 **Exit Vehicles**: Generate detailed billing receipts
- 📊 **Status Display**: Real-time parking lot status
- 💰 **Automatic Billing**: Rate calculation ($5/hour cars, $2/hour bikes)
- 🔍 **Vehicle Search**: Find vehicles by plate number
- 📈 **Revenue Tracking**: Track earnings per lot and system-wide

## 🛠️ Building the Project

### Prerequisites
- C++11 compatible compiler (g++, clang)
- Make (optional, for using Makefile)

### Compilation

**Using Makefile:**
```bash
make all          # Build the project
make run          # Build and run
make clean        # Clean build artifacts
make rebuild      # Clean and rebuild
```

**Using g++ directly:**
```bash
g++ -std=c++11 -Wall -Wextra -O2 -o parking_system src/main.cpp
```

## 📖 Usage Guide

### Starting the Application
```bash
./parking_system
```

### Main Menu Options

#### 1. User Operations
- **Park a Vehicle**: Enter plate number, vehicle type (Car/Bike), and entry time
- **Exit Vehicle**: Calculate bill and generate receipt
- **View Status**: See occupancy and revenue for all lots
- **Find Vehicle**: Search for a vehicle by plate number

#### 2. Admin Login
Default credentials:
- **Username**: `admin` | **Password**: `admin123`
- **Username**: `manager` | **Password**: `manager123`

#### Admin Features
- ➕ Create new parking lots
- 🗑️  Delete parking lots
- 👁️  View all parking lots summary
- 📈 Generate revenue reports
- ⏰ Update system time
- ⏩ Advance time (30-minute increments)
- 🔄 Export data to JSON

### Input Validation Examples

**Valid Plate Numbers**: `ABC123`, `car001`, `BIKE-01` (alphanumeric, 3-10 chars)

**Valid Vehicle Types**: `Car`, `car`, `Bike`, `bike`

**Valid Time Format**: 24-hour format (0-23 hours, 0-59 minutes)

## 📊 Data Export

When you export data, a `parking_data.json` file is created with the structure:

```json
{
  "parking_system": {
    "parking_lots": [
      {
        "name": "Main Lot",
        "total_slots": 20,
        "occupied_slots": 5,
        "total_earnings": 125.50,
        "parked_vehicles": [
          {
            "plate": "ABC123",
            "type": "Car",
            "entry_time": "09:30",
            "status": "active"
          }
        ]
      }
    ]
  }
}
```

## 💻 File Structure

```
PMS/
├── src/
│   ├── main.cpp              # Main application and UI logic
│   ├── parking_system.h      # Core parking system classes
│   └── auth.h                # Authentication manager
├── Makefile                  # Build configuration
└── README.md                 # This file
```

## 🔐 Security Notes

- Default credentials should be changed in production
- Current password hashing is basic; use bcrypt/Argon2 for production
- Maximum 3 failed login attempts before account lockout
- Input validation prevents common injection attacks

## 📈 Billing Rates

| Vehicle Type | Rate |
|--------------|------|
| Car          | $5/hour |
| Bike         | $2/hour |
| Minimum      | 1 hour |

## 🐛 Error Handling

The system handles:
- Invalid input types and formats
- Empty input validation
- Duplicate vehicle entries
- Overflow in parking lots
- File I/O errors
- Account lockout after failed attempts

## 📝 Sample Workflow

1. Start application
2. Select "User Operations"
3. Park a car with plate "ABC123" at 09:00
4. Later, exit vehicle at 11:30
5. Receive receipt showing $10 charge (2.5 hours × $5)
6. Login as admin to view revenue report
7. Export data to JSON

## 🔄 Future Enhancements

- Database integration (SQLite/MySQL)
- Web-based dashboard
- Mobile app
- Payment gateway integration
- Real-time SMS/Email notifications
- Reserved parking spaces
- Membership programs
- Advanced analytics

## 📄 License

Open source - Free to use and modify

## 👥 Contributing

Contributions are welcome! Please ensure:
- Code follows existing style
- All inputs are validated
- Error messages are user-friendly
- Features are documented

## ❓ Troubleshooting

**"Parking lot is full"**
- Too many vehicles in a lot
- Create additional parking lots or remove vehicles

**"Invalid credentials"**
- Check username and password (case-sensitive)
- Account may be locked after 3 failed attempts

**"Vehicle not found"**
- Verify the plate number is correct
- Vehicle may have already exited

## 📧 Support

For issues or questions, check the code comments and documentation.
