#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ---------------- Ride (Base Class) ----------------
class Ride {
protected:
    int rideID;
    string pickupLocation;
    string dropoffLocation;
    double distance;

public:
    Ride(int id, string pick, string drop, double dist)
        : rideID(id), pickupLocation(pick), dropoffLocation(drop), distance(dist) {}

    virtual double fare() const {
        return distance * 2.0; // base rate
    }

    virtual void rideDetails() const {
        cout << "Ride ID: " << rideID
             << "\nPickup: " << pickupLocation
             << "\nDropoff: " << dropoffLocation
             << "\nDistance: " << distance
             << "\nFare: $" << fare() << "\n\n";
    }

    virtual ~Ride() {}
};

// ---------------- StandardRide ----------------
class StandardRide : public Ride {
public:
    StandardRide(int id, string pick, string drop, double dist)
        : Ride(id, pick, drop, dist) {}

    double fare() const override {
        return distance * 1.5;
    }
};

// ---------------- PremiumRide ----------------
class PremiumRide : public Ride {
public:
    PremiumRide(int id, string pick, string drop, double dist)
        : Ride(id, pick, drop, dist) {}

    double fare() const override {
        return distance * 3.0;
    }
};

// ---------------- Driver ----------------
class Driver {
private:
    int driverID;
    string name;
    double rating;
    vector<Ride*> assignedRides; // encapsulated

public:
    Driver(int id, string n, double r)
        : driverID(id), name(n), rating(r) {}

    void addRide(Ride* ride) {
        assignedRides.push_back(ride);
    }

    void getDriverInfo() const {
        cout << "Driver: " << name
             << "\nRating: " << rating
             << "\nCompleted Rides: " << assignedRides.size() << "\n\n";
    }
};

// ---------------- Rider ----------------
class Rider {
private:
    int riderID;
    string name;
    vector<Ride*> requestedRides;

public:
    Rider(int id, string n) : riderID(id), name(n) {}

    void requestRide(Ride* ride) {
        requestedRides.push_back(ride);
    }

    void viewRides() const {
        cout << "Rider: " << name << " Ride History:\n";
        for (auto r : requestedRides) {
            r->rideDetails();
        }
    }
};

// ---------------- Main ----------------
int main() {
    StandardRide r1(1, "Campus", "Mall", 10);
    PremiumRide r2(2, "Airport", "Hotel", 20);

    vector<Ride*> rides = {&r1, &r2};

    cout << "---- Polymorphism Demo ----\n";
    for (auto r : rides) {
        r->rideDetails();
    }

    Driver d1(101, "Ali", 4.8);
    d1.addRide(&r1);
    d1.addRide(&r2);
    d1.getDriverInfo();

    Rider rider1(201, "Sara");
    rider1.requestRide(&r1);
    rider1.requestRide(&r2);
    rider1.viewRides();

    return 0;
}
