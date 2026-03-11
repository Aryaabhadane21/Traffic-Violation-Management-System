
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <sstream>

using namespace std;

//Constants

const string DATA_FILE = "violations.txt";
struct OfficerAccount {
    string id, password, name, badge;
};

const vector<OfficerAccount> OFFICERS = {
    {"officer1", "pass123",  "Rajesh Kumar",  "MH-001"},
    {"officer2", "pass456",  "Priya Sharma",  "MH-002"},
    {"admin",    "admin123", "Admin Officer", "ADMIN"},
};

struct ViolationType {
    int    code;
    string description;
    int    fine;
};

const vector<ViolationType> VIOLATION_CATALOGUE = {
    {1,  "Over Speeding",          1000},
    {2,  "No Helmet",               500},
    {3,  "Signal Jump",            1000},
    {4,  "No Driving License",     2000},
    {5,  "Wrong Lane / Side",       500},
    {6,  "Drunk Driving",          5000},
    {7,  "No Seatbelt",             500},
    {8,  "Using Mobile While Driving", 1500},
    {9,  "No Insurance",           2000},
    {10, "Overloading",            1000},
};

//  Data Structures

struct Violation {
    int    code;
    string description;
    int    fine;
};

struct Challan {
    string challanId;
    string dateTime;
    string location;
    
    string officerName;
    string officerBadge;
    
    string vehicleNumber;
    string vehicleType;
    string ownerName;
    string licenseNumber;
    
    vector<Violation> violations;
    int    totalFine;
    string paymentStatus;   
};

//Utility Functions

string getCurrentDateTime() {
    time_t now = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", localtime(&now));
    return string(buf);
}

string generateChallanId() {
    time_t now = time(nullptr);
    ostringstream oss;
    oss << "CH" << now;
    return oss.str();
}

void toUpper(string &s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char c = '-', int len = 60) {
    cout << string(len, c) << "\n";
}

void printHeader(const string &title) {
    cout << setw(40) << title << "\n";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// File I/O Functions

void saveChallanToFile(const Challan &c) {
    ofstream f(DATA_FILE, ios::app);
    if (!f) { cout << "Error opening file!\n"; return; }

    f << "---BEGIN_CHALLAN---\n";
    f << c.challanId      << "\n";
    f << c.dateTime       << "\n";
    f << c.location       << "\n";
    f << c.officerName    << "\n";
    f << c.officerBadge   << "\n";
    f << c.vehicleNumber  << "\n";
    f << c.vehicleType    << "\n";
    f << c.ownerName      << "\n";
    f << c.licenseNumber  << "\n";
    f << c.violations.size() << "\n";
    for (auto &v : c.violations)
        f << v.code << "|" << v.description << "|" << v.fine << "\n";
    f << c.totalFine      << "\n";
    f << c.paymentStatus  << "\n";
    f << "---END_CHALLAN---\n";
    f.close();
}

vector<Challan> loadAllChallans() {
    vector<Challan> list;
    ifstream f(DATA_FILE);
    if (!f) return list;

    string line;
    while (getline(f, line)) {
        if (line != "---BEGIN_CHALLAN---") continue;
        Challan c;
        getline(f, c.challanId);
        getline(f, c.dateTime);
        getline(f, c.location);
        getline(f, c.officerName);
        getline(f, c.officerBadge);
        getline(f, c.vehicleNumber);
        getline(f, c.vehicleType);
        getline(f, c.ownerName);
        getline(f, c.licenseNumber);
        int vCount; f >> vCount; f.ignore();
        for (int i = 0; i < vCount; i++) {
            getline(f, line);
            istringstream ss(line);
            Violation v;
            string tmp;
            getline(ss, tmp, '|'); v.code = stoi(tmp);
            getline(ss, v.description, '|');
            getline(ss, tmp);       v.fine = stoi(tmp);
            c.violations.push_back(v);
        }
        f >> c.totalFine; f.ignore();
        getline(f, c.paymentStatus);
        list.push_back(c);
    }
    f.close();
    return list;
}

void updatePaymentInFile(const string &challanId) {
    vector<Challan> all = loadAllChallans();
    bool found = false;
    for (auto &c : all)
        if (c.challanId == challanId) { c.paymentStatus = "Paid"; found = true; }

    if (!found) { cout << "Challan ID not found!\n"; return; }

    ofstream f(DATA_FILE, ios::trunc);
    f.close();
    for (auto &c : all) saveChallanToFile(c);
    cout << "Payment status updated to PAID.\n";
}

//  Printing Functions

void printChallan(const Challan &c) {
    printLine('*');
    cout << "        TRAFFIC VIOLATION CHALLAN\n";
    cout << "        ITM Skills University - MH Traffic\n";
    printLine('*');
    cout << left;
    cout << setw(20) << "Challan ID"     << ": " << c.challanId     << "\n";
    cout << setw(20) << "Date & Time"    << ": " << c.dateTime      << "\n";
    cout << setw(20) << "Location"       << ": " << c.location      << "\n";
    printLine();
    cout << setw(20) << "Officer Name"   << ": " << c.officerName   << "\n";
    cout << setw(20) << "Badge No."      << ": " << c.officerBadge  << "\n";
    printLine();
    cout << setw(20) << "Vehicle Number" << ": " << c.vehicleNumber << "\n";
    cout << setw(20) << "Vehicle Type"   << ": " << c.vehicleType   << "\n";
    cout << setw(20) << "Owner Name"     << ": " << c.ownerName     << "\n";
    cout << setw(20) << "License No."    << ": " << c.licenseNumber << "\n";
    printLine();
    cout << "\n  VIOLATIONS:\n";
    cout << "  " << left << setw(35) << "Description" << setw(10) << "Fine (Rs.)" << "\n";
    cout << "  " << string(45, '-') << "\n";
    for (auto &v : c.violations)
        cout << "  " << setw(35) << v.description << setw(10) << v.fine << "\n";
    printLine();
    cout << right << setw(47) << "TOTAL FINE : Rs. " << c.totalFine << "\n";
    cout << left  << setw(20) << "Payment Status"    << ": " << c.paymentStatus << "\n";
    printLine('*');
}

//  Save Challan to txt file

void saveChallanReceipt(const Challan &c) {
    string filename = c.challanId + "_receipt.txt";
    ofstream f(filename);
    if (!f) { cout << "Could not save receipt file.\n"; return; }

    f << "        TRAFFIC VIOLATION CHALLAN\n";
    f << "        MH Traffic\n";
    f << string(60,'*') << "\n";
    f << left;
    f << setw(20) << "Challan ID"     << ": " << c.challanId     << "\n";
    f << setw(20) << "Date & Time"    << ": " << c.dateTime      << "\n";
    f << setw(20) << "Location"       << ": " << c.location      << "\n";
    f << string(60,'-') << "\n";
    f << setw(20) << "Officer Name"   << ": " << c.officerName   << "\n";
    f << setw(20) << "Badge No."      << ": " << c.officerBadge  << "\n";
    f << string(60,'-') << "\n";
    f << setw(20) << "Vehicle Number" << ": " << c.vehicleNumber << "\n";
    f << setw(20) << "Vehicle Type"   << ": " << c.vehicleType   << "\n";
    f << setw(20) << "Owner Name"     << ": " << c.ownerName     << "\n";
    f << setw(20) << "License No."    << ": " << c.licenseNumber << "\n";
    f << string(60,'-') << "\n";
    f << "\n  VIOLATIONS:\n";
    f << "  " << left << setw(35) << "Description" << setw(10) << "Fine (Rs.)" << "\n";
    f << "  " << string(45,'-') << "\n";
    for (auto &v : c.violations)
        f << "  " << setw(35) << v.description << setw(10) << v.fine << "\n";
    f << string(60,'-') << "\n";
    f << right << setw(47) << "TOTAL FINE : Rs. " << c.totalFine << "\n";
    f << left  << setw(20) << "Payment Status"    << ": " << c.paymentStatus << "\n";
    f << string(60,'*') << "\n";
    f.close();
    cout << "\nReceipt saved as: " << filename << "\n";
}

//  Step 1: Issuing new challan

void issueNewChallan(const OfficerAccount &officer, const string &location) {
    clearScreen();
    printHeader("  ISSUE NEW CHALLAN");

    Challan c;
    c.challanId    = generateChallanId();
    c.dateTime     = getCurrentDateTime();
    c.location     = location;
    c.officerName  = officer.name;
    c.officerBadge = officer.badge;
    c.paymentStatus = "Pending";

    cout << "\n--- Vehicle & Owner Details ---\n";
    cout << "Vehicle Number Plate : "; cin >> c.vehicleNumber; toUpper(c.vehicleNumber);

    cout << "Vehicle Type\n";
    cout << "  1. Bike\n  2. Car\n  3. Truck\n  4. Auto\n  5. Other\n";
    cout << "Choice : ";
    int vt; cin >> vt; cin.ignore();
    string types[] = {"Bike","Car","Truck","Auto","Other"};
    c.vehicleType = (vt >= 1 && vt <= 5) ? types[vt-1] : "Other";

    cout << "Owner Name           : "; getline(cin, c.ownerName);
    cout << "License Number       : "; cin >> c.licenseNumber; toUpper(c.licenseNumber);

     
    cout << "\n--- Select Violations ---\n";
    cout << left << setw(5) << "Code" << setw(35) << "Violation" << "Fine (Rs.)\n";
    printLine();
    for (auto &v : VIOLATION_CATALOGUE)
        cout << setw(5) << v.code << setw(35) << v.description << v.fine << "\n";
    printLine();

    cout << "Enter violation codes one by one (0 to finish):\n";
    int totalFine = 0;
    while (true) {
        int code;
        cout << "Code : "; cin >> code;
        if (code == 0) break;
        bool found = false;
        for (auto &v : VIOLATION_CATALOGUE) {
            if (v.code == code) {
                
                bool dup = false;
                for (auto &cv : c.violations)
                    if (cv.code == code) { dup = true; break; }
                if (dup) { cout << "Already added!\n"; }
                else {
                    c.violations.push_back({v.code, v.description, v.fine});
                    totalFine += v.fine;
                    cout << "Added: " << v.description << " | Rs. " << v.fine << "\n";
                }
                found = true; break;
            }
        }
        if (!found) cout << "Invalid code.\n";
    }

    if (c.violations.empty()) {
        cout << "No violations selected. Challan cancelled.\n";
        pauseScreen(); return;
    }
    c.totalFine = totalFine;

    cout << "\n";
    printChallan(c);
    saveChallanToFile(c);
    saveChallanReceipt(c);
    cout << "\nChallan issued successfully!\n";
    pauseScreen();
}

//  Step 2: Searching challan by vehicle number

void searchChallan() {
    clearScreen();
    printHeader("  SEARCH BY VEHICLE NUMBER");

    string vnum;
    cout << "Enter Vehicle Number : "; cin >> vnum; toUpper(vnum);

    vector<Challan> all = loadAllChallans();
    bool found = false;
    for (auto &c : all) {
        if (c.vehicleNumber == vnum) {
            printChallan(c);
            found = true;
        }
    }
    if (!found) cout << "No challans found for vehicle: " << vnum << "\n";
    pauseScreen();
}

//  Step 3: View all challans

void viewAllChallans() {
    clearScreen();
    printHeader("  ALL CHALLANS");

    vector<Challan> all = loadAllChallans();
    if (all.empty()) { cout << "No challans on record.\n"; pauseScreen(); return; }

    cout << left
         << setw(18) << "Challan ID"
         << setw(20) << "Date"
         << setw(15) << "Vehicle"
         << setw(20) << "Owner"
         << setw(10) << "Fine"
         << setw(10) << "Status" << "\n";
    printLine();
    for (auto &c : all) {
        cout << setw(18) << c.challanId
             << setw(20) << c.dateTime.substr(0,10)
             << setw(15) << c.vehicleNumber
             << setw(20) << c.ownerName
             << setw(10) << c.totalFine
             << setw(10) << c.paymentStatus << "\n";
    }
    printLine();
    cout << "Total Challans: " << all.size() << "\n";
    pauseScreen();
}

//  Step 4: Marking challan as paid

void markAsPaid() {
    clearScreen();
    printHeader("  MARK CHALLAN AS PAID");

    string id;
    cout << "Enter Challan ID : "; cin >> id;
    updatePaymentInFile(id);
    pauseScreen();
}

//  Step 5: Today's summary

void todaySummary() {
    clearScreen();
    printHeader("  TODAY'S SUMMARY");

    time_t now = time(nullptr);
    char buf[12];
    strftime(buf, sizeof(buf), "%d-%m-%Y", localtime(&now));
    string today(buf);

    vector<Challan> all = loadAllChallans();
    int count = 0, totalFine = 0, paid = 0, pending = 0;
    for (auto &c : all) {
        if (c.dateTime.substr(0,10) == today) {
            count++;
            totalFine += c.totalFine;
            if (c.paymentStatus == "Paid") paid++;
            else pending++;
        }
    }

    cout << "\nDate             : " << today         << "\n";
    cout << "Challans Issued  : " << count          << "\n";
    cout << "Total Fine       : Rs. " << totalFine  << "\n";
    cout << "Paid             : " << paid           << "\n";
    cout << "Pending          : " << pending        << "\n";
    pauseScreen();
}

//  Login Function

bool login(OfficerAccount &loggedIn) {
    clearScreen();
    cout << "    Traffic Violation Management System\n";
    cout << "\n         --- OFFICER LOGIN ---\n\n";

    string id, pass;
    cout << "Officer ID : "; cin >> id;
    cout << "Password   : "; cin >> pass;

    for (auto &o : OFFICERS) {
        if (o.id == id && o.password == pass) {
            loggedIn = o;
            return true;
        }
    }
    return false;
}

//  Main Menu

void mainMenu(const OfficerAccount &officer, const string &location) {
    int choice;
    do {
        clearScreen();
        cout << "  Traffic Violation Management System\n";
        cout << "  Officer : " << officer.name
             << "  |  Badge : " << officer.badge
             << "  |  Location : " << location << "\n";
        cout << "\n  1. Issue New Challan\n";
        cout << "  2. Search Challan by Vehicle Number\n";
        cout << "  3. View All Challans\n";
        cout << "  4. Mark Challan as Paid\n";
        cout << "  5. Today's Summary\n";
        cout << "  0. Logout\n\n";
        cout << "  Enter choice : ";
        cin >> choice;

        switch (choice) {
            case 1: issueNewChallan(officer, location); break;
            case 2: searchChallan();  break;
            case 3: viewAllChallans(); break;
            case 4: markAsPaid();     break;
            case 5: todaySummary();   break;
            case 0: cout << "\nLogged out. Goodbye, " << officer.name << "!\n"; break;
            default: cout << "Invalid choice!\n"; pauseScreen();
        }
    } while (choice != 0);
}

// Entry Point

int main() {
    OfficerAccount loggedIn;
    int attempts = 0;

    while (attempts < 3) {
        if (login(loggedIn)) {
            cin.ignore();
        
            clearScreen();
            printHeader("  DUTY LOCATION");
            string location;
            cout << "\nEnter your current duty location : ";
            getline(cin, location);
            cout << "\nWelcome, " << loggedIn.name
                 << "! Logged in at: " << location << "\n";
            pauseScreen();
            mainMenu(loggedIn, location);
            return 0;
        } else {
            attempts++;
            cout << "\nInvalid ID or Password! Attempt " << attempts << "/3\n";
            pauseScreen();
        }
    }

    cout << "\nToo many failed attempts. System locked.\n";
    return 1;
}
