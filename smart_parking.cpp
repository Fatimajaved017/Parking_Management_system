#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;

const int MAX = 200;                 // maximum records stored
const int TOTAL_SLOTS = 20;          // parking slots available
const int SECONDS_PER_HOUR = 3600;   // change to 60 for quick testing
const int FREE_LIMIT = 3;            // hours charged at normal rate
const string ADMIN_PASSWORD = "admin123";

// Arrays to store parking records
string ownerName[MAX];
string phone[MAX];
string vehicleNo[MAX];
string type[MAX];
time_t entryTime[MAX];
time_t exitTime[MAX];
int status[MAX];       // 0 = still parked, 1 = exited
float fee[MAX];        // fee paid
int total = 0;         // number of records

// ---------- File handling ----------
void saveToFile()
{
    ofstream file("parking.txt");
    for (int i = 0; i < total; i++)
    {
        file << ownerName[i] << " " << phone[i] << " "
             << vehicleNo[i] << " " << type[i] << " "
             << entryTime[i] << " " << exitTime[i] << " "
             << status[i] << " " << fee[i] << endl;
    }
    file.close();
}

void loadFromFile()
{
    ifstream file("parking.txt");
    if (!file)
        return;   // file does not exist yet

    while (file >> ownerName[total] >> phone[total]
                >> vehicleNo[total] >> type[total]
                >> entryTime[total] >> exitTime[total]
                >> status[total] >> fee[total])
    {
        total++;
    }
    file.close();
}

// ---------- Helper functions ----------
int getRate(string t)
{
    if (t == "Car")  return 20;    // per hour
    if (t == "Bike") return 10;
    return 50;                     // Truck
}

int countParked()
{
    int count = 0;
    for (int i = 0; i < total; i++)
    {
        if (status[i] == 0)
            count++;
    }
    return count;
}

int findParkedVehicle(string no)
{
    for (int i = 0; i < total; i++)
    {
        if (vehicleNo[i] == no && status[i] == 0)
            return i;
    }
    return -1;
}

void printTime(time_t t)
{
    tm *p = localtime(&t);
    cout << p->tm_mday << "/" << p->tm_mon + 1 << "/" << p->tm_year + 1900
         << " " << p->tm_hour << ":";
    if (p->tm_min < 10)
        cout << "0";
    cout << p->tm_min;
}

// checks if the given time belongs to today
bool isToday(time_t t)
{
    tm *p = localtime(&t);
    int day = p->tm_yday;
    int year = p->tm_year;

    time_t now = time(0);
    tm *q = localtime(&now);

    if (day == q->tm_yday && year == q->tm_year)
        return true;
    return false;
}

void showRecord(int i)
{
    cout << "Owner Name   : " << ownerName[i] << endl;
    cout << "Phone Number : " << phone[i] << endl;
    cout << "Vehicle No   : " << vehicleNo[i] << endl;
    cout << "Vehicle Type : " << type[i] << endl;
    cout << "Entry Time   : ";
    printTime(entryTime[i]);
    cout << endl;
    if (status[i] == 0)
    {
        cout << "Status       : Still Parked" << endl;
    }
    else
    {
        cout << "Exit Time    : ";
        printTime(exitTime[i]);
        cout << endl;
        cout << "Fee Paid     : Rs " << fee[i] << endl;
    }
    cout << "-----------------------------" << endl;
}

// ---------- User features ----------
void parkVehicle()
{
    if (total == MAX)
    {
        cout << "Record storage is full!" << endl;
        return;
    }
    if (countParked() >= TOTAL_SLOTS)
    {
        cout << "Sorry, parking is full. No empty slots!" << endl;
        return;
    }

    string name, number, no;
    int choice;

    cout << "Enter your name (no spaces): ";
    cin >> name;
    cout << "Enter your phone number: ";
    cin >> number;
    cout << "Enter vehicle number: ";
    cin >> no;

    if (findParkedVehicle(no) != -1)
    {
        cout << "This vehicle is already parked!" << endl;
        return;
    }

    cout << "Vehicle Type (1.Car  2.Bike  3.Truck): ";
    cin >> choice;
    if (choice == 1)
        type[total] = "Car";
    else if (choice == 2)
        type[total] = "Bike";
    else if (choice == 3)
        type[total] = "Truck";
    else
    {
        cout << "Invalid type!" << endl;
        return;
    }

    ownerName[total] = name;
    phone[total] = number;
    vehicleNo[total] = no;
    entryTime[total] = time(0);     // entry time recorded automatically
    exitTime[total] = 0;
    status[total] = 0;
    fee[total] = 0;

    cout << "\nVehicle parked successfully." << endl;
    cout << "Entry Time: ";
    printTime(entryTime[total]);
    cout << endl;

    total++;
    saveToFile();
}

void takeOutVehicle()
{
    string no;
    float paid;

    cout << "Enter vehicle number: ";
    cin >> no;

    int i = findParkedVehicle(no);
    if (i == -1)
    {
        cout << "No parked vehicle found with this number!" << endl;
        return;
    }

    exitTime[i] = time(0);          // exit time recorded automatically

    // calculate hours parked (extra minutes count as a full hour)
    long seconds = exitTime[i] - entryTime[i];
    int hours = seconds / SECONDS_PER_HOUR;
    if (seconds % SECONDS_PER_HOUR > 0)
        hours++;
    if (hours == 0)
        hours = 1;                  // minimum 1 hour

    // calculate fee
    int rate = getRate(type[i]);
    float bill;
    if (hours <= FREE_LIMIT)
    {
        bill = hours * rate;
    }
    else
    {
        int extraHours = hours - FREE_LIMIT;
        bill = FREE_LIMIT * rate + extraHours * rate * 2;   // extra hours cost double
    }

    cout << "\nEntry Time  : ";
    printTime(entryTime[i]);
    cout << endl;
    cout << "Exit Time   : ";
    printTime(exitTime[i]);
    cout << endl;
    cout << "Hours Parked: " << hours << endl;
    if (hours > FREE_LIMIT)
        cout << "Extra charges applied for " << hours - FREE_LIMIT
             << " hour(s) after " << FREE_LIMIT << " hours." << endl;
    cout << "Total Fee   : Rs " << bill << endl;

    // take payment
    do
    {
        cout << "Enter amount paid: Rs ";
        cin >> paid;
        if (paid < bill)
            cout << "Amount is less than the fee. Please pay full amount." << endl;
    } while (paid < bill);

    if (paid > bill)
        cout << "Return change: Rs " << paid - bill << endl;

    fee[i] = bill;
    status[i] = 1;
    saveToFile();

    cout << "Payment received. Thank you, drive safe!" << endl;
}

void findVehicle()
{
    string no;
    bool found = false;

    cout << "Enter vehicle number to search: ";
    cin >> no;

    for (int i = 0; i < total; i++)
    {
        if (vehicleNo[i] == no)
        {
            showRecord(i);
            found = true;
        }
    }

    if (!found)
        cout << "Vehicle not found!" << endl;
}

// ---------- Admin panel ----------
void viewAllRecords()
{
    if (total == 0)
    {
        cout << "No records found." << endl;
        return;
    }
    cout << "\n===== ALL RECORDS =====" << endl;
    for (int i = 0; i < total; i++)
        showRecord(i);
}

void todayTotal()
{
    float earnings = 0;
    int count = 0;

    for (int i = 0; i < total; i++)
    {
        if (status[i] == 1 && isToday(exitTime[i]))
        {
            earnings = earnings + fee[i];
            count++;
        }
    }

    cout << "\n===== TODAY'S SUMMARY =====" << endl;
    cout << "Vehicles exited today : " << count << endl;
    cout << "Total collection      : Rs " << earnings << endl;
}

void currentlyParked()
{
    int count = 0;

    cout << "\n===== CURRENTLY PARKED VEHICLES =====" << endl;
    for (int i = 0; i < total; i++)
    {
        if (status[i] == 0)
        {
            showRecord(i);
            count++;
        }
    }
    cout << "Total currently parked: " << count << endl;
}

void emptySlots()
{
    int parked = countParked();
    cout << "\nTotal Slots    : " << TOTAL_SLOTS << endl;
    cout << "Occupied Slots : " << parked << endl;
    cout << "Empty Slots    : " << TOTAL_SLOTS - parked << endl;
}

void adminPanel()
{
    string pass;
    int choice;

    cout << "Enter admin password: ";
    cin >> pass;

    if (pass != ADMIN_PASSWORD)
    {
        cout << "Wrong password! Access denied." << endl;
        return;
    }

    do
    {
        cout << "\n===== ADMIN PANEL =====" << endl;
        cout << "1. View All Records" << endl;
        cout << "2. Today's Total Collection" << endl;
        cout << "3. Currently Parked Vehicles" << endl;
        cout << "4. Check Empty Slots" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
            viewAllRecords();
        else if (choice == 2)
            todayTotal();
        else if (choice == 3)
            currentlyParked();
        else if (choice == 4)
            emptySlots();
        else if (choice == 5)
            cout << "Returning to main menu..." << endl;
        else
            cout << "Invalid choice! Try again." << endl;

    } while (choice != 5);
}

// ---------- Main ----------
int main()
{
    int choice;

    loadFromFile();

    do
    {
        cout << "\n===== SMART PARKING SYSTEM =====" << endl;
        cout << "1. Park a Vehicle" << endl;
        cout << "2. Take Out Vehicle (Pay Fee)" << endl;
        cout << "3. Find My Vehicle" << endl;
        cout << "4. Admin Panel" << endl;
        cout << "5. Close Program" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
            parkVehicle();
        else if (choice == 2)
            takeOutVehicle();
        else if (choice == 3)
            findVehicle();
        else if (choice == 4)
            adminPanel();
        else if (choice == 5)
            cout << "Goodbye!" << endl;
        else
            cout << "Invalid choice! Try again." << endl;

    } while (choice != 5);

    return 0;
}
