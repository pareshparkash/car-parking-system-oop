#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <ctime>
#include <cmath>
#include <exception>
#include <stdexcept>

using namespace std;

const int MAX_PARK = 50;

class Vehicle {
protected:
    string number;
    int entryHour, entryMinute;

public:
    Vehicle(string n, int h, int m) {
        number = n;
        entryHour = h;
        entryMinute = m;
    }

    virtual int getRate() = 0;     
    virtual string getType() = 0;

    string getNumber() {
        return number;
    }

    int getEntryTime() {
        return entryHour * 60 + entryMinute;
    }

    virtual ~Vehicle() {}
};


class Car : public Vehicle {
public:
    Car(string n, int h, int m) : Vehicle(n, h, m) {}
    int getRate() { return 40; }
    string getType() { return "Car"; }
};

class Bus : public Vehicle {
public:
    Bus(string n, int h, int m) : Vehicle(n, h, m) {}
    int getRate() { return 60; }
    string getType() { return "Bus"; }
};

class Rickshaw : public Vehicle {
public:
    Rickshaw(string n, int h, int m) : Vehicle(n, h, m) {}
    int getRate() { return 20; }
    string getType() { return "Rickshaw"; }
};


class ParkingFloor {
private:
    Vehicle* vehicles[MAX_PARK];
    int count;
    string floorName;

public:
    ParkingFloor(string name) {
        floorName = name;
        count = 0;
    }

    void parkVehicle(Vehicle* v) {
        if (count >= MAX_PARK)
            throw runtime_error("Parking Full!");

        vehicles[count++] = v;

        ofstream fout("parking_log.txt", ios::app);
        fout << v->getNumber() << " " << v->getType()
             << " PARKED on " << floorName << endl;
        fout.close();
    }

    bool exitVehicle(string number, int exitH, int exitM) {
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->getNumber() == number) {

                int duration = (exitH * 60 + exitM) -
                               vehicles[i]->getEntryTime();
                if (duration < 1) duration = 1;

                float hours = duration / 60.0;
                int fee = ceil(hours * vehicles[i]->getRate());

                cout << vehicles[i]->getType()
                     << " exited from " << floorName
                     << ". Fee: Rs " << fee << endl;

                ofstream fout("parking_log.txt", ios::app);
                fout << number << " EXIT Fee: " << fee << endl;
                fout.close();

                delete vehicles[i];
                
                for (int j = i; j < count - 1; j++)
                    vehicles[j] = vehicles[j + 1];
                count--;
                return true;
            }
        }
        return false;
    }

    void showStatus() {
        cout << "\n-- " << floorName << " --\n";
        if(count == 0) cout << "No Vehicles\n";
        for (int i = 0; i < count; i++)
            cout << vehicles[i]->getNumber()
                 << " (" << vehicles[i]->getType() << ")\n";
    }

    ~ParkingFloor() {
        for (int i = 0; i < count; i++)
            delete vehicles[i];
    }
};

class ParkingSystem {
private:
    ParkingFloor ground;
    ParkingFloor first;
    ParkingFloor second;

    string toLower(string s) {
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

public:
    ParkingSystem()
        : ground("Ground Floor (Bus)"),
          first("First Floor (Rickshaw)"),
          second("Second Floor (Car)") {}

    void checkIn() {
        try {
            string number, type;
            int h, m;
            string ampm;
            char colon;

            cout << "Enter Vehicle Number: ";
            cin >> number;

            cout << "Enter Type (Car/Bus/Rickshaw): ";
            cin >> type;
            type = toLower(type);

            cout << "Enter Entry Time (HH:MM AM/PM): ";
            cin >> h >> colon >> m >> ampm;

            if(colon != ':' || h < 1 || h > 12 || m < 0 || m > 59)
                throw invalid_argument("Invalid Time Format!");

   
            if(ampm == "PM" || ampm == "pm") {
                if(h != 12) h += 12;
            } else if(ampm == "AM" || ampm == "am") {
                if(h == 12) h = 0;
            }

            Vehicle* v;
            if(type == "car") v = new Car(number, h, m);
            else if(type == "bus") v = new Bus(number, h, m);
            else if(type == "rickshaw") v = new Rickshaw(number, h, m);
            else throw invalid_argument("Invalid Vehicle Type!");

            if(type == "bus") ground.parkVehicle(v);
            else if(type == "rickshaw") first.parkVehicle(v);
            else second.parkVehicle(v);

            cout << "Vehicle Parked Successfully.\n";
        }
        catch(exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    void checkOut() {
        string number;
        int h, m;
        string ampm;
        char colon;

        cout << "Enter Vehicle Number to Exit: ";
        cin >> number;

        cout << "Enter Exit Time (HH:MM AM/PM): ";
        cin >> h >> colon >> m >> ampm;

        if(colon != ':' || h < 1 || h > 12 || m < 0 || m > 59) {
            cout << "Error: Invalid Time Format!\n";
            return;
        }

        if(ampm == "PM" || ampm == "pm") {
            if(h != 12) h += 12;
        } else if(ampm == "AM" || ampm == "am") {
            if(h == 12) h = 0;
        }

        if(!(ground.exitVehicle(number, h, m) ||
             first.exitVehicle(number, h, m) ||
             second.exitVehicle(number, h, m)))
            cout << "Vehicle Not Found!\n";
    }

    void showStatus() {
        ground.showStatus();
        first.showStatus();
        second.showStatus();
    }
};

int main() {
    ParkingSystem system;
    int choice;

    do {
        cout << "\n===== OOP Car Parking System =====\n";
        cout << "1. Park Vehicle\n";
        cout << "2. Exit Vehicle\n";
        cout << "3. Show Parking Status\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: system.checkIn(); break;
            case 2: system.checkOut(); break;
            case 3: system.showStatus(); break;
            case 4: cout << "Thank You!\n"; return 0;
            default: cout << "Invalid Choice!\n";
        }
    } while(true);
}

