#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;

    Vehicle(int id = 0, string manu = "", string mod = "", int yr = 0)
        : vehicleID(id), manufacturer(manu), model(mod), year(yr) {
        totalVehicles++;
    }

    virtual ~Vehicle() {}

    int getID() const { return vehicleID; }

    virtual void display() const {
        cout << "ID: " << vehicleID
             << ", Manufacturer: " << manufacturer
             << ", Model: " << model
             << ", Year: " << year;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle {
protected:
    string fuelType;

public:
    Car(int id, string manu, string mod, int yr, string fuel)
        : Vehicle(id, manu, mod, yr), fuelType(fuel) {}

    void display() const override {
        Vehicle::display();
        cout << ", Fuel Type: " << fuelType;
    }
};

class ElectricCar : public Car {
protected:
    int batteryCapacity;

public:
    ElectricCar(int id, string manu, string mod, int yr, int battery)
        : Car(id, manu, mod, yr, "Electric"), batteryCapacity(battery) {}

    void display() const override {
        Car::display();
        cout << ", Battery: " << batteryCapacity << " kWh";
    }
};

class SportsCar : public ElectricCar {
    int topSpeed;

public:
    SportsCar(int id, string manu, string mod, int yr, int battery, int speed)
        : ElectricCar(id, manu, mod, yr, battery), topSpeed(speed) {}

    void display() const override {
        ElectricCar::display();
        cout << ", Top Speed: " << topSpeed << " km/h";
    }
};

class Sedan : public Car {
public:
    Sedan(int id, string manu, string mod, int yr, string fuel)
        : Car(id, manu, mod, yr, fuel) {}

    void display() const override {
        cout << "[Sedan] ";
        Car::display();
    }
};

class SUV : public Car {
public:
    SUV(int id, string manu, string mod, int yr, string fuel)
        : Car(id, manu, mod, yr, fuel) {}

    void display() const override {
        cout << "[SUV] ";
        Car::display();
    }
};

class Aircraft {
protected:
    int flightRange;

public:
    Aircraft(int range = 0) : flightRange(range) {}

    void showAircraftInfo() const {
        cout << ", Flight Range: " << flightRange << " km";
    }
};

class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(int id, string manu, string mod, int yr, string fuel, int range)
        : Car(id, manu, mod, yr, fuel), Aircraft(range) {}

    void display() const override {
        cout << "[Flying Car] ";
        Car::display();
        showAircraftInfo();
    }
};

class VehicleRegistry {
    Vehicle* vehicles[50];
    int count = 0;

public:
    void addVehicle(Vehicle* v) {
        vehicles[count++] = v;
    }

    void displayAll() const {
        for (int i = 0; i < count; i++) {
            vehicles[i]->display();
            cout << endl;
        }
    }

    void searchByID(int id) const {
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->getID() == id) {
                vehicles[i]->display();
                cout << endl;
                return;
            }
        }
        cout << "Vehicle not found!\n";
    }
};

int main() {
    VehicleRegistry registry;
    int choice;

    do {
        cout << "\n--- Vehicle Registry Menu ---\n";
        cout << "1. Add Sedan\n";
        cout << "2. Add SUV\n";
        cout << "3. Add Sports Electric Car\n";
        cout << "4. Add Flying Car\n";
        cout << "5. View All Vehicles\n";
        cout << "6. Search by ID\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        int id, year, battery, speed, range;
        string manu, model, fuel;

        switch (choice) {
        case 1:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new Sedan(id, manu, model, year, fuel));
            break;

        case 2:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new SUV(id, manu, model, year, fuel));
            break;

        case 3:
            cout << "Enter ID, Manufacturer, Model, Year, Battery, Speed: ";
            cin >> id >> manu >> model >> year >> battery >> speed;
            registry.addVehicle(new SportsCar(id, manu, model, year, battery, speed));
            break;

        case 4:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel, Flight Range: ";
            cin >> id >> manu >> model >> year >> fuel >> range;
            registry.addVehicle(new FlyingCar(id, manu, model, year, fuel, range));
            break;

        case 5:
            registry.displayAll();
            break;

        case 6:
            cout << "Enter Vehicle ID: ";
            cin >> id;
            registry.searchByID(id);
            break;

        case 7:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
