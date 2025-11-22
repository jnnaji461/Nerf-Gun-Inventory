/*
Program Name:Nerf Gun Inventory Management System.cpp
Author: Judith Nnaji
Date: 11/19/2025
Purpose: Manage Nerf gun inventory with operator overloading and exception handling.
*/

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
using namespace std;

class nerfGun {
private:
    string model;
    int range;
    int capacity;
    int dartCount;

public:
    nerfGun(string m, int r, int c)
        : model(m), range(r), capacity(c), dartCount(c)
    {
        if (capacity > 144)
            throw invalid_argument("Capacity must be <= 144.");
    }

    string getModel() const { return model; }
    int getCapacity() const { return capacity; }
    int getDartCount() const { return dartCount; }

    void fire() {
        if (dartCount == 0)
            throw underflow_error("Cannot fire: No darts left!");
        dartCount--;
    }

    void reload(int qty) {
        if (dartCount + qty > capacity)
            throw overflow_error("Reload exceeds capacity!");
        dartCount += qty;
    }

    bool operator==(const nerfGun& other) const {
        return dartCount == other.dartCount;
    }

    bool operator<(const nerfGun& other) const {
        return dartCount < other.dartCount;
    }

    nerfGun& operator--() {
        fire();
        return *this;
    }

    nerfGun operator--(int) {
        nerfGun temp = *this;
        fire();
        return temp;
    }

    nerfGun& operator+=(int qty) {
        reload(qty);
        return *this;
    }

    friend ostream& operator<<(ostream& os, const nerfGun& g) {
        os << "Model: " << g.model
            << ", Range: " << g.range
            << ", Capacity: " << g.capacity
            << ", Ammo: " << g.dartCount;
        return os;
    }
};

int main() {
    vector<nerfGun> guns;

    // Create 4 to 7 different guns
    try {
        guns.emplace_back("Ultra Strike", 90, 60);
        guns.emplace_back("Rapid Elite", 80, 50);
        guns.emplace_back("Mega Blast", 100, 36);
        guns.emplace_back("Stealth Shot", 70, 20);
        guns.emplace_back("Thunder Bolt", 110, 40);
        guns.emplace_back("Phantom X", 85, 30);
    }
    catch (const invalid_argument& e) {
        cout << "Error creating gun: " << e.what() << endl;
    }

    // Display each gun's information
    cout << "=== Nerf Gun Inventory ===" << endl;
    for (const auto& g : guns) {
        cout << g << endl;
    }

    // CORRECTION: Demonstrate == operator between existing guns
    cout << "\n=== Testing == Operator ===" << endl;
    for (size_t i = 0; i < guns.size() - 1; i++) {
        bool areEqual = (guns[i] == guns[i + 1]);
        cout << guns[i].getModel() << " == " << guns[i + 1].getModel()
            << " : " << (areEqual ? "TRUE" : "FALSE") << endl;
    }

    // CORRECTION: Demonstrate < operator between existing guns
    cout << "\n=== Testing < Operator ===" << endl;
    for (size_t i = 0; i < guns.size() - 1; i++) {
        bool isLess = (guns[i] < guns[i + 1]);
        cout << guns[i].getModel() << " < " << guns[i + 1].getModel()
            << " : " << (isLess ? "TRUE" : "FALSE") << endl;
    }

    // Compare guns and display which has the most ammunition (using < operator)
    nerfGun* mostAmmo = &guns[0];
    for (auto& g : guns) {
        if (*mostAmmo < g) {
            mostAmmo = &g;
        }
    }
    cout << "\nGun with MOST ammunition: "
        << mostAmmo->getModel()
        << " (" << mostAmmo->getDartCount() << " darts)" << endl;

    // Use overloaded operators to fire and reload 
    cout << "\n=== Testing -- and += Operators ===" << endl;

    // CORRECTION: Use sequential operations instead of random
    const int NUM_OPERATIONS = 8;
    for (int i = 0; i < NUM_OPERATIONS; i++) {
        int gunIndex = i % guns.size(); // Cycle through guns sequentially
        int operation = i % 3; // Cycle through operations

        cout << "\nOperation " << (i + 1) << ": ";

        try {
            switch (operation) {
            case 0: // Prefix --
                cout << "Prefix -- on " << guns[gunIndex].getModel() << endl;
                cout << "Before: " << guns[gunIndex] << endl;
                --guns[gunIndex];
                cout << "After: " << guns[gunIndex] << endl;
                break;

            case 1: // Postfix --
                cout << "Postfix -- on " << guns[gunIndex].getModel() << endl;
                cout << "Before: " << guns[gunIndex] << endl;
                guns[gunIndex]--;
                cout << "After: " << guns[gunIndex] << endl;
                break;

            case 2: // +=
                int reloadQty = 5; // Fixed quantity for predictable results
                cout << guns[gunIndex].getModel() << " += " << reloadQty << endl;
                cout << "Before: " << guns[gunIndex] << endl;
                guns[gunIndex] += reloadQty;
                cout << "After: " << guns[gunIndex] << endl;
                break;
            }
        }
        catch (const underflow_error& e) {
            cout << "UNDERFLOW ERROR: " << e.what() << endl;
        }
        catch (const overflow_error& e) {
            cout << "OVERFLOW ERROR: " << e.what() << endl;
        }
    }

    // CORRECTION: Final comparison with == operator on modified guns
    cout << "\n=== Final Equality Check ===" << endl;
    for (size_t i = 0; i < guns.size() - 1; i++) {
        if (guns[i] == guns[i + 1]) {
            cout << guns[i].getModel() << " and " << guns[i + 1].getModel()
                << " have EQUAL ammunition!" << endl;
        }
    }

    // CORRECTION: Test edge cases to demonstrate exceptions
    cout << "\n=== Testing Edge Cases ===" << endl;

    // Test firing empty gun
    nerfGun testGun("Test Jolt", 30, 1);
    cout << "Created: " << testGun << endl;

    try {
        --testGun;  // Fire once
        cout << "After firing: " << testGun << endl;
        --testGun;  // Try to fire empty gun - should throw underflow_error
    }
    catch (const underflow_error& e) {
        cout << "EXPECTED UNDERFLOW ERROR: " << e.what() << endl;
    }

    // Test overloading during reload
    try {
        testGun += 10;  // Try to overload - should throw overflow_error
    }
    catch (const overflow_error& e) {
        cout << "EXPECTED OVERFLOW ERROR: " << e.what() << endl;
    }

    return 0;
}