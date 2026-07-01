#ifndef AUTH_H
#define AUTH_H

#include <iostream>
#include <string>
#include <map>
#include <algorithm>
#include <ctime>
#include <random>

using namespace std;

// Simple hash function for passwords (NOT for production - use bcrypt in real apps)
string simpleHash(const string& password) {
    long long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return to_string(hash);
}

class AuthManager {
private:
    map<string, string> credentials; // username -> hashed password
    map<string, string> roles;       // username -> role
    map<string, int> loginAttempts;  // username -> failed attempts
    const int MAX_ATTEMPTS = 3;
    
public:
    AuthManager() {}
    
    void initializeDefaults() {
        // Add default admin user
        addUser("admin", "admin123", "admin");
        addUser("manager", "manager123", "manager");
    }
    
    void addUser(const string& username, const string& password, const string& role) {
        if (credentials.find(username) != credentials.end()) {
            cout << "  ⚠️  User \"" << username << "\" already exists!\n";
            return;
        }
        
        credentials[username] = simpleHash(password);
        roles[username] = role;
        loginAttempts[username] = 0;
    }
    
    bool authenticate(const string& username, const string& password) {
        // Check if account is locked
        if (loginAttempts[username] >= MAX_ATTEMPTS) {
            cout << "  ❌ Account locked due to too many failed attempts!\n";
            return false;
        }
        
        // Check if user exists
        if (credentials.find(username) == credentials.end()) {
            cout << "  ❌ User not found!\n";
            loginAttempts[username]++;
            return false;
        }
        
        // Verify password
        if (credentials[username] == simpleHash(password)) {
            loginAttempts[username] = 0; // Reset on success
            return true;
        } else {
            loginAttempts[username]++;
            cout << "  ⚠️  Incorrect password. Attempts remaining: " 
                 << (MAX_ATTEMPTS - loginAttempts[username]) << "\n";
            return false;
        }
    }
    
    string getRole(const string& username) {
        auto it = roles.find(username);
        return (it != roles.end()) ? it->second : "user";
    }
    
    bool isAdmin(const string& username) {
        return getRole(username) == "admin";
    }
};

#endif // AUTH_H
