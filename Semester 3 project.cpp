#include <iostream>
#include <string>
using namespace std;

class Date {
    int d, m, y;
public:
    Date(int dd = 1, int mm = 1, int yy = 2026) : d(dd), m(mm), y(yy) {}
    string str() const {
        return to_string(d) + "/" + to_string(m) + "/" + to_string(y);
    }
};

class ContactInfo {
    string phone;
    string email;

public:
    void input() {
        while (true) {
            cout << "Enter Phone (digits only): ";
            cin >> phone;

            bool ok = (phone.length() > 0);
            for (int i = 0; i < (int)phone.length(); i++) {
                if (phone[i] < '0' || phone[i] > '9') { ok = false; break; }
            }

            if (ok) break;
            cout << "Invalid phone. Only digits are allowed.\n";
        }
        cout << "Enter Email: ";
        cin >> email;
    }

    void display() const {
        cout << "Phone: " << phone << " | Email: " << email;
    }
};

class Person {
protected:
    string id;
    string name;
    ContactInfo contact;

    bool validId(const string& s) {
        if (s.length() == 0) return false;
        for (int i = 0; i < (int)s.length(); i++) {
            char c = s[i];
            bool alnum =
                (c >= '0' && c <= '9') ||
                (c >= 'A' && c <= 'Z') ||
                (c >= 'a' && c <= 'z');
            if (!(alnum || c == '-')) return false;
        }
        return true;
    }

    void eatNewline() {
        char ch;
        while (cin.get(ch)) {
            if (ch == '\n') break;
        }
    }

public:
    virtual ~Person() {}
    virtual void input() = 0;

    string getId() const { return id; }
    string getName() const { return name; }
};

class Customer : public Person {
    string history[50];
    int historyCount;

public:
    Customer() : historyCount(0) {}

    void input() override {
        while (true) {
            cout << "Enter Customer ID: ";
            cin >> id;
            if (validId(id)) break;
            cout << "Invalid ID. Use letters/numbers/- only.\n";
        }

        cout << "Enter Customer Name: ";
        eatNewline();
        getline(cin, name);

        contact.input();
    }

    void addHistory(const string& rentalId) {
        if (historyCount < 50) history[historyCount++] = rentalId;
    }

    void display() const {
        cout << "Customer ID: " << id << " | Name: " << name << " | ";
        contact.display();
        cout << "\n";
    }
};

class Admin : public Person {
public:
    void input() override {
        while (true) {
            cout << "Enter Admin ID: ";
            cin >> id;
            if (validId(id)) break;
            cout << "Invalid ID. Use letters/numbers/- only.\n";
        }

        cout << "Enter Admin Name: ";
        eatNewline();
        getline(cin, name);

        contact.input();
    }
};

class Vehicle {
private:
    string vehicleId;
    string model;
    double rentPerDay;
    bool available;

    bool validId(const string& s) {
        if (s.length() == 0) return false;
        for (int i = 0; i < (int)s.length(); i++) {
            char c = s[i];
            bool alnum =
                (c >= '0' && c <= '9') ||
                (c >= 'A' && c <= 'Z') ||
                (c >= 'a' && c <= 'z');
            if (!(alnum || c == '-')) return false;
        }
        return true;
    }

public:
    Vehicle() : rentPerDay(0), available(true) {}
    virtual ~Vehicle() {}

    void inputBase() {
        while (true) {
            cout << "Enter Vehicle ID: ";
            cin >> vehicleId;
            if (validId(vehicleId)) break;
            cout << "Invalid ID. Use letters/numbers/- only.\n";
        }

        cout << "Enter Model: ";
        cin >> model;

        while (true) {
            cout << "Enter Rent Per Day: ";
            cin >> rentPerDay;

            if (!cin.fail() && rentPerDay > 0) break;

            cin.clear();
            char ch;
            while (cin.get(ch)) { if (ch == '\n') break; }
            cout << "Invalid rent. Enter a positive number.\n";
        }
    }

    virtual double calculateRent(int days) const = 0;
    virtual string type() const = 0;

    string getId() const { return vehicleId; }
    string getModel() const { return model; }
    double getRentPerDay() const { return rentPerDay; }
    bool isAvailable() const { return available; }

    void rentOut() { available = false; }
    void returnBack() { available = true; }

    virtual void display() const {
        cout << "[" << type() << "] "
            << "ID: " << vehicleId
            << " | Model: " << model
            << " | Rent/Day: " << rentPerDay
            << " | Status: " << (available ? "Available" : "Rented");
    }
};

class Car : public Vehicle {
private:
    string brand;
    string fuelType;

public:
    void inputCar() {
        inputBase();

        while (true) {
            cout << "Enter Brand (alphabets only): ";
            cin >> brand;

            bool ok = (brand.length() > 0);
            for (int i = 0; i < (int)brand.length(); i++) {
                char c = brand[i];
                bool alpha = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
                if (!alpha) { ok = false; break; }
            }

            if (ok) break;
            cout << "Invalid brand. Only alphabets are allowed.\n";
        }

        while (true) {
            cout << "Enter Fuel Type (Petrol/Diesel/Hybrid): ";
            cin >> fuelType;

            bool ok = (fuelType.length() > 0);
            for (int i = 0; i < (int)fuelType.length(); i++) {
                char c = fuelType[i];
                bool alpha = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
                if (!alpha) { ok = false; break; }
            }

            if (ok) break;
            cout << "Invalid fuel type. Only alphabets are allowed.\n";
        }
    }

    void display() const override {
        Vehicle::display();
        cout << " | Brand: " << brand << " | Fuel: " << fuelType;
    }
};

class Sedan : public Car {
public:
    string type() const override { return "Sedan"; }
    double calculateRent(int days) const override {
        return getRentPerDay() * days;
    }
};

class SUV : public Car {
public:
    string type() const override { return "SUV"; }
    double calculateRent(int days) const override {
        return (getRentPerDay() * days) + 1000;
    }
};

class Truck : public Car {
public:
    string type() const override { return "Truck"; }
    double calculateRent(int days) const override {
        return (getRentPerDay() * days) + 2000;
    }
};


class FinePolicy {
    double perDay;
public:
    FinePolicy(double p = 500) : perDay(p) {}
    double fine(int lateDays) const {
        if (lateDays <= 0) return 0;
        return lateDays * perDay;
    }
};


class Payment {
protected:
    double amount;
    bool paid;
public:
    Payment(double amt = 0) : amount(amt), paid(false) {}
    virtual ~Payment() {}
    virtual void pay() = 0;

    bool isPaid() const { return paid; }
    double getAmount() const { return amount; }
};


class CashPayment : public Payment {
public:
    CashPayment(double amt = 0) : Payment(amt) {}
    void pay() override {
        cout << "Payment Method: Cash\n";
        cout << "Amount Paid: " << amount << "\n";
        paid = true;
    }
};


class CardPayment : public Payment {
    string cardNo;
public:
    CardPayment(double amt = 0) : Payment(amt) {}
    void pay() override {
        cout << "Payment Method: Card\n";
        cout << "Enter Card Number: ";
        cin >> cardNo;
        cout << "Amount Charged: " << amount << "\n";
        paid = true;
    }
};


class Invoice {
    string invoiceId;
    Date date;
    double baseRent;
    double lateFine;
    double total;
public:
    Invoice(const string& id, const Date& dt, double base, double fine)
        : invoiceId(id), date(dt), baseRent(base), lateFine(fine), total(base + fine) {
    }

    double getTotal() const { return total; }

    void print() const {
        cout << "\n========= INVOICE =========\n";
        cout << "Invoice ID: " << invoiceId << "\n";
        cout << "Date: " << date.str() << "\n";
        cout << "Base Rent: " << baseRent << "\n";
        cout << "Late Fine: " << lateFine << "\n";
        cout << "TOTAL: " << total << "\n";
        cout << "===========================\n\n";
    }
};

class Rental {
    string rentalId;
    Customer customer;
    Vehicle* vehicle;
    int days;
    bool active;

    FinePolicy finePolicy;

public:
    Rental() : vehicle(NULL), days(0), active(false) {}

    bool isActive() const { return active; }
    Vehicle* getVehicle() const { return vehicle; }
    string getRentalId() const { return rentalId; }

    void create(const string& rId, const Customer& c, Vehicle* v, int d) {
        rentalId = rId;
        customer = c;
        vehicle = v;
        days = d;
        if (vehicle) vehicle->rentOut();
        active = true;
    }

    double baseRentAmount() const {
        if (!vehicle) return 0;
        return vehicle->calculateRent(days);
    }

    void close(int lateDays, int paymentChoice) {
        if (!vehicle) return;

        double base = baseRentAmount();
        double fine = finePolicy.fine(lateDays);
        Invoice inv("INV-" + rentalId, Date(13, 1, 2026), base, fine);

        Payment* p = NULL;
        if (paymentChoice == 1) p = new CashPayment(inv.getTotal());
        else p = new CardPayment(inv.getTotal());

        p->pay();
        inv.print();
        delete p;

        vehicle->returnBack();
        active = false;
    }

    void brief() const {
        cout << "RentalID: " << rentalId
            << " | Customer: " << customer.getName()
            << " | VehicleID: " << (vehicle ? vehicle->getId() : "None")
            << " | Days: " << days
            << " | Status: " << (active ? "Active" : "Closed") << "\n";
    }
};


class Inventory {
    Vehicle* vehicles[100];
    int count;

public:
    Inventory() : count(0) {}
    ~Inventory() {
        for (int i = 0; i < count; i++) delete vehicles[i];
    }

    void addVehicle(Vehicle* v) {
        if (count < 100) {
            vehicles[count++] = v;
            cout << "Vehicle added successfully.\n";
        }
        else {
            cout << "Inventory is full.\n";
            delete v;
        }
    }

    Vehicle* findById(const string& id) const {
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->getId() == id) return vehicles[i];
        }
        return NULL;
    }

    void showAll() const {
        if (count == 0) { cout << "No vehicles.\n"; return; }
        for (int i = 0; i < count; i++) {
            vehicles[i]->display();
            cout << "\n";
        }
    }

    void showAvailable() const {
        bool any = false;
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->isAvailable()) {
                vehicles[i]->display();
                cout << "\n";
                any = true;
            }
        }
        if (!any) cout << "No available vehicles.\n";
    }
};


class RentalService {
    Inventory inventory;
    Rental rentals[100];
    int rentalCount;
    int rentalCounter;

    int readMenuChoice(const string& msg, int minV, int maxV) {
        int x;
        while (true) {
            cout << msg;
            cin >> x;

            if (!cin.fail() && x >= minV && x <= maxV) return x;

            cin.clear();
            char ch;
            while (cin.get(ch)) { if (ch == '\n') break; }
            cout << "Invalid choice. Try again.\n";
        }
    }

public:
    RentalService() : rentalCount(0), rentalCounter(1) {}

    Inventory& getInventory() { return inventory; }

    void listAll() const { inventory.showAll(); }
    void listAvailable() const { inventory.showAvailable(); }

    void rentVehicle() {
        string vid;
        cout << "Enter Vehicle ID to rent: ";
        cin >> vid;

        Vehicle* v = inventory.findById(vid);
        if (!v || !v->isAvailable()) {
            cout << "Vehicle not available.\n";
            return;
        }

        Customer c;
        c.input();

        int days;
        while (true) {
            cout << "Enter Rental Days: ";
            cin >> days;
            if (!cin.fail() && days > 0 && days <= 365) break;

            cin.clear();
            char ch;
            while (cin.get(ch)) { if (ch == '\n') break; }
            cout << "Invalid days. Enter 1 to 365.\n";
        }

        string rid = "R" + to_string(rentalCounter++);
        rentals[rentalCount++].create(rid, c, v, days);

        cout << "Car rented successfully. Rental ID: " << rid << "\n";
    }

    void returnVehicle() {
        string vid;
        cout << "Enter Vehicle ID to return: ";
        cin >> vid;

        for (int i = 0; i < rentalCount; i++) {
            if (rentals[i].isActive() && rentals[i].getVehicle() &&
                rentals[i].getVehicle()->getId() == vid) {

                int lateDays;
                while (true) {
                    cout << "Enter Late Days: ";
                    cin >> lateDays;
                    if (!cin.fail() && lateDays >= 0 && lateDays <= 365) break;

                    cin.clear();
                    char ch;
                    while (cin.get(ch)) { if (ch == '\n') break; }
                    cout << "Invalid late days. Enter 0 to 365.\n";
                }

                int payChoice = readMenuChoice("Payment Method (1 Cash, 2 Card): ", 1, 2);
                rentals[i].close(lateDays, payChoice);

                cout << "Car returned successfully.\n";
                return;
            }
        }

        cout << "Active rental not found for this vehicle.\n";
    }

    void showRentals() const {
        if (rentalCount == 0) { cout << "No rentals.\n"; return; }
        for (int i = 0; i < rentalCount; i++) rentals[i].brief();
    }

    void adminMenu() {
        int ch;
        do {
            cout << "\n--- ADMIN MENU ---\n";
            cout << "1 Add Sedan\n2 Add SUV\n3 Add Truck\n4 View All Vehicles\n0 Back\n";
            ch = readMenuChoice("Choice: ", 0, 4);

            if (ch == 1) {
                Sedan* s = new Sedan();
                s->inputCar();
                inventory.addVehicle(s);
            }
            else if (ch == 2) {
                SUV* s = new SUV();
                s->inputCar();
                inventory.addVehicle(s);
            }
            else if (ch == 3) {
                Truck* t = new Truck();
                t->inputCar();
                inventory.addVehicle(t);
            }
            else if (ch == 4) {
                inventory.showAll();
            }
        } while (ch != 0);
    }

    void userMenu() {
        int ch;
        do {
            cout << "\n--- USER MENU ---\n";
            cout << "1 View All Vehicles\n2 View Available Vehicles\n3 Rent Vehicle\n4 Return Vehicle\n5 View Rentals\n0 Back\n";
            ch = readMenuChoice("Choice: ", 0, 5);

            if (ch == 1) inventory.showAll();
            else if (ch == 2) inventory.showAvailable();
            else if (ch == 3) rentVehicle();
            else if (ch == 4) returnVehicle();
            else if (ch == 5) showRentals();

        } while (ch != 0);
    }
};

int main() {
    RentalService system;

    while (true) {
        cout << "\n==== CAR RENTAL SYSTEM ====\n";
        cout << "1 Admin\n2 User\n0 Exit\n";

        int role;
        cout << "Choice: ";
        cin >> role;

        if (cin.fail()) {
            cin.clear();
            char ch;
            while (cin.get(ch)) { if (ch == '\n') break; }
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        if (role == 0) break;
        if (role == 1) system.adminMenu();
        else if (role == 2) system.userMenu();
        else cout << "Invalid role. Try again.\n";
    }

    cout << "System Closed\n";
    return 0;
}