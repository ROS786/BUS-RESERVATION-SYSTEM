/*
 * ============================================================
 *          BUS RESERVATION SYSTEM - Minor Project
 * ============================================================
 *  Features:
 *    - Admin & Passenger login
 *    - Add / Remove / View buses (Admin)
 *    - Search buses by route
 *    - Book & Cancel tickets with seat selection
 *    - Visual seat map display
 *    - Booking history & status check
 *    - File-based data persistence
 *    - Color-coded console UI
 *
 *  Concepts Used:
 *    - Classes & Objects (OOP)
 *    - File Handling (fstream)
 *    - Vectors & STL
 *    - Encapsulation & Abstraction
 *    - Constructor / Destructor
 *    - String manipulation
 * ============================================================
 */

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h> // For colored console output on Windows

using namespace std;

// ──────────────────────────────────────────
//  Console Color Utilities
// ──────────────────────────────────────────
enum Color {
  BLACK = 0,
  DARK_BLUE = 1,
  DARK_GREEN = 2,
  DARK_CYAN = 3,
  DARK_RED = 4,
  DARK_MAGENTA = 5,
  DARK_YELLOW = 6,
  LIGHT_GRAY = 7,
  DARK_GRAY = 8,
  BLUE = 9,
  GREEN = 10,
  CYAN = 11,
  RED = 12,
  MAGENTA = 13,
  YELLOW = 14,
  WHITE = 15
};

void setColor(int textColor, int bgColor = 0) {
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}

void resetColor() { setColor(WHITE, BLACK); }

void clearScreen() {
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  if (hConsole == INVALID_HANDLE_VALUE)
    return;

  CONSOLE_SCREEN_BUFFER_INFO csbi;
  if (!GetConsoleScreenBufferInfo(hConsole, &csbi)) {
    system("cls");
    return;
  }

  DWORD cellCount = csbi.dwSize.X * csbi.dwSize.Y;
  DWORD count;
  COORD homeCoords = {0, 0};

  FillConsoleOutputCharacter(hConsole, ' ', cellCount, homeCoords, &count);
  FillConsoleOutputAttribute(hConsole, csbi.wAttributes, cellCount, homeCoords, &count);
  SetConsoleCursorPosition(hConsole, homeCoords);
}

void pause() {
  cout << "\n";
  setColor(DARK_GRAY);
  cout << "  Press Enter to continue...";
  resetColor();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cin.get();
}

void printLine(char ch = '=', int len = 60) {
  setColor(DARK_CYAN);
  cout << "  ";
  for (int i = 0; i < len; i++)
    cout << ch;
  cout << endl;
  resetColor();
}

void printHeader(const string &title) {
  clearScreen();
  cout << endl;
  printLine('=', 60);
  setColor(CYAN);
  int padding = (60 - title.length()) / 2;
  cout << "  ";
  for (int i = 0; i < padding; i++)
    cout << " ";
  cout << title << endl;
  printLine('=', 60);
  resetColor();
  cout << endl;
}

void printSuccess(const string &msg) {
  setColor(GREEN);
  cout << "  [SUCCESS] " << msg << endl;
  resetColor();
}

void printError(const string &msg) {
  setColor(RED);
  cout << "  [ERROR] " << msg << endl;
  resetColor();
}

void printWarning(const string &msg) {
  setColor(YELLOW);
  cout << "  [WARNING] " << msg << endl;
  resetColor();
}

void printInfo(const string &msg) {
  setColor(CYAN);
  cout << "  [INFO] " << msg << endl;
  resetColor();
}

// ──────────────────────────────────────────
//  Constants
// ──────────────────────────────────────────
const string BUSES_FILE = "buses.dat";
const string BOOKINGS_FILE = "bookings.dat";
const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";
const int MAX_SEATS = 40;

// ──────────────────────────────────────────
//  Passenger Class
// ──────────────────────────────────────────
class Passenger {
private:
  string name;
  int age;
  string gender;
  string phone;

public:
  Passenger() : age(0) {}

  Passenger(string n, int a, string g, string p)
      : name(n), age(a), gender(g), phone(p) {}

  // Getters
  string getName() const { return name; }
  int getAge() const { return age; }
  string getGender() const { return gender; }
  string getPhone() const { return phone; }

  // Setters
  void setName(const string &n) { name = n; }
  void setAge(int a) { age = a; }
  void setGender(const string &g) { gender = g; }
  void setPhone(const string &p) { phone = p; }

  // Input passenger details from user
  void inputDetails() {
    cout << "  ";
    setColor(WHITE);
    cout << "Enter Passenger Name   : ";
    setColor(YELLOW);
    getline(cin, name);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Age              : ";
    setColor(YELLOW);
    cin >> age;
    cin.ignore();

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Gender (M/F)     : ";
    setColor(YELLOW);
    getline(cin, gender);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Phone Number     : ";
    setColor(YELLOW);
    getline(cin, phone);
    resetColor();
  }

  // Display passenger details
  void display() const {
    setColor(WHITE);
    cout << "  Name   : ";
    setColor(YELLOW);
    cout << name << endl;
    setColor(WHITE);
    cout << "  Age    : ";
    setColor(YELLOW);
    cout << age << endl;
    setColor(WHITE);
    cout << "  Gender : ";
    setColor(YELLOW);
    cout << gender << endl;
    setColor(WHITE);
    cout << "  Phone  : ";
    setColor(YELLOW);
    cout << phone << endl;
    resetColor();
  }

  // Serialize to string for file storage
  string serialize() const {
    return name + "|" + to_string(age) + "|" + gender + "|" + phone;
  }

  // Deserialize from string
  static Passenger deserialize(const string &data) {
    Passenger p;
    stringstream ss(data);
    string token;
    getline(ss, token, '|');
    p.name = token;
    getline(ss, token, '|');
    p.age = stoi(token);
    getline(ss, token, '|');
    p.gender = token;
    getline(ss, token, '|');
    p.phone = token;
    return p;
  }
};

// ──────────────────────────────────────────
//  Bus Class
// ──────────────────────────────────────────
class Bus {
private:
  int busNumber;
  string busName;
  string source;
  string destination;
  string departureTime;
  string arrivalTime;
  float fare;
  int totalSeats;
  bool seats[MAX_SEATS]; // true = booked, false = available

public:
  Bus() : busNumber(0), fare(0), totalSeats(MAX_SEATS) {
    for (int i = 0; i < MAX_SEATS; i++)
      seats[i] = false;
  }

  Bus(int num, string name, string src, string dest, string depTime,
      string arrTime, float f, int total = MAX_SEATS)
      : busNumber(num), busName(name), source(src), destination(dest),
        departureTime(depTime), arrivalTime(arrTime), fare(f),
        totalSeats(total) {
    for (int i = 0; i < MAX_SEATS; i++)
      seats[i] = false;
  }

  // Getters
  int getBusNumber() const { return busNumber; }
  string getBusName() const { return busName; }
  string getSource() const { return source; }
  string getDestination() const { return destination; }
  string getDepartureTime() const { return departureTime; }
  string getArrivalTime() const { return arrivalTime; }
  float getFare() const { return fare; }
  int getTotalSeats() const { return totalSeats; }

  int getAvailableSeats() const {
    int count = 0;
    for (int i = 0; i < totalSeats; i++) {
      if (!seats[i])
        count++;
    }
    return count;
  }

  bool isSeatAvailable(int seatNum) const {
    if (seatNum < 1 || seatNum > totalSeats)
      return false;
    return !seats[seatNum - 1];
  }

  bool bookSeat(int seatNum) {
    if (seatNum < 1 || seatNum > totalSeats)
      return false;
    if (seats[seatNum - 1])
      return false;
    seats[seatNum - 1] = true;
    return true;
  }

  bool cancelSeat(int seatNum) {
    if (seatNum < 1 || seatNum > totalSeats)
      return false;
    if (!seats[seatNum - 1])
      return false;
    seats[seatNum - 1] = false;
    return true;
  }

  // Input bus details from admin
  void inputDetails() {
    cout << "  ";
    setColor(WHITE);
    cout << "Enter Bus Number       : ";
    setColor(YELLOW);
    cin >> busNumber;
    cin.ignore();

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Bus Name         : ";
    setColor(YELLOW);
    getline(cin, busName);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Source City       : ";
    setColor(YELLOW);
    getline(cin, source);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Destination City : ";
    setColor(YELLOW);
    getline(cin, destination);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Departure Time   : ";
    setColor(YELLOW);
    getline(cin, departureTime);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Arrival Time     : ";
    setColor(YELLOW);
    getline(cin, arrivalTime);

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Fare (INR)       : ";
    setColor(YELLOW);
    cin >> fare;

    cout << "  ";
    setColor(WHITE);
    cout << "Enter Total Seats      : ";
    setColor(YELLOW);
    cin >> totalSeats;
    cin.ignore();
    resetColor();

    if (totalSeats > MAX_SEATS) {
      totalSeats = MAX_SEATS;
      printWarning("Max seats capped at " + to_string(MAX_SEATS));
    }
  }

  // Display bus info in a compact row
  void displayRow() const {
    setColor(WHITE);
    cout << "  " << left << setw(8) << busNumber << setw(18) << busName
         << setw(14) << source << setw(14) << destination << setw(10)
         << departureTime << setw(10) << arrivalTime;
    setColor(GREEN);
    cout << setw(6) << getAvailableSeats();
    setColor(YELLOW);
    cout << "Rs." << setw(8) << fixed << setprecision(0) << fare;
    resetColor();
    cout << endl;
  }

  // Display detailed bus info
  void displayDetailed() const {
    printLine('-', 50);
    setColor(WHITE);
    cout << "  Bus Number      : ";
    setColor(CYAN);
    cout << busNumber << endl;
    setColor(WHITE);
    cout << "  Bus Name        : ";
    setColor(CYAN);
    cout << busName << endl;
    setColor(WHITE);
    cout << "  Route           : ";
    setColor(GREEN);
    cout << source << " --> " << destination << endl;
    setColor(WHITE);
    cout << "  Departure       : ";
    setColor(YELLOW);
    cout << departureTime << endl;
    setColor(WHITE);
    cout << "  Arrival         : ";
    setColor(YELLOW);
    cout << arrivalTime << endl;
    setColor(WHITE);
    cout << "  Fare            : ";
    setColor(GREEN);
    cout << "Rs. " << fixed << setprecision(2) << fare << endl;
    setColor(WHITE);
    cout << "  Available Seats : ";
    setColor(getAvailableSeats() > 0 ? GREEN : RED);
    cout << getAvailableSeats() << " / " << totalSeats << endl;
    resetColor();
  }

  // Display visual seat map
  void displaySeatMap() const {
    cout << endl;
    setColor(CYAN);
    cout << "  ╔══════════════════════════════════════╗" << endl;
    cout << "  ║         SEAT MAP - Bus " << setw(5) << left << busNumber
         << "          ║" << endl;
    cout << "  ╠══════════════════════════════════════╣" << endl;
    cout << "  ║  ";
    setColor(GREEN);
    cout << "[XX]";
    setColor(WHITE);
    cout << " = Available   ";
    setColor(RED);
    cout << "[XX]";
    setColor(WHITE);
    cout << " = Booked    ";
    setColor(CYAN);
    cout << "║" << endl;
    cout << "  ╠══════════════════════════════════════╣" << endl;

    // Display seats in rows of 4 (2+aisle+2 layout)
    cout << "  ║  ";
    setColor(DARK_GRAY);
    cout << " [D]                          ";
    setColor(CYAN);
    cout << "   ║" << endl;
    cout << "  ║                                      ║" << endl;

    int seatsPerRow = 4;
    int rows = (totalSeats + seatsPerRow - 1) / seatsPerRow;

    for (int r = 0; r < rows; r++) {
      setColor(CYAN);
      cout << "  ║  ";
      for (int c = 0; c < seatsPerRow; c++) {
        int seatIdx = r * seatsPerRow + c;
        if (seatIdx < totalSeats) {
          if (seats[seatIdx]) {
            setColor(RED);
          } else {
            setColor(GREEN);
          }
          cout << "[" << setw(2) << right << setfill('0') << (seatIdx + 1)
               << "]";
          setfill(' ');
          cout << setfill(' ');
        } else {
          cout << "    ";
        }
        if (c == 1) {
          setColor(DARK_GRAY);
          cout << "  |  "; // Aisle
        } else if (c < seatsPerRow - 1) {
          cout << " ";
        }
      }
      setColor(CYAN);
      // Pad to align the border
      int currentWidth = seatsPerRow * 4 + 5; // approx
      for (int p = currentWidth; p < 36; p++)
        cout << " ";
      cout << "║" << endl;
    }

    setColor(CYAN);
    cout << "  ╚══════════════════════════════════════╝" << endl;
    resetColor();
  }

  // Serialize bus data to file
  string serialize() const {
    stringstream ss;
    ss << busNumber << "|" << busName << "|" << source << "|" << destination
       << "|" << departureTime << "|" << arrivalTime << "|" << fare << "|"
       << totalSeats << "|";
    for (int i = 0; i < totalSeats; i++) {
      ss << (seats[i] ? "1" : "0");
    }
    return ss.str();
  }

  // Deserialize bus data from file
  static Bus deserialize(const string &data) {
    Bus b;
    stringstream ss(data);
    string token;
    getline(ss, token, '|');
    b.busNumber = stoi(token);
    getline(ss, token, '|');
    b.busName = token;
    getline(ss, token, '|');
    b.source = token;
    getline(ss, token, '|');
    b.destination = token;
    getline(ss, token, '|');
    b.departureTime = token;
    getline(ss, token, '|');
    b.arrivalTime = token;
    getline(ss, token, '|');
    b.fare = stof(token);
    getline(ss, token, '|');
    b.totalSeats = stoi(token);
    getline(ss, token, '|');
    for (int i = 0; i < b.totalSeats && i < (int)token.length(); i++) {
      b.seats[i] = (token[i] == '1');
    }
    return b;
  }
};

// ──────────────────────────────────────────
//  Booking Class
// ──────────────────────────────────────────
class Booking {
private:
  string bookingId;
  int busNumber;
  int seatNumber;
  Passenger passenger;
  string bookingDate;
  string status; // "CONFIRMED" or "CANCELLED"

public:
  Booking() : busNumber(0), seatNumber(0), status("CONFIRMED") {}

  Booking(string id, int busNum, int seat, Passenger p, string date)
      : bookingId(id), busNumber(busNum), seatNumber(seat), passenger(p),
        bookingDate(date), status("CONFIRMED") {}

  // Getters
  string getBookingId() const { return bookingId; }
  int getBusNumber() const { return busNumber; }
  int getSeatNumber() const { return seatNumber; }
  Passenger getPassenger() const { return passenger; }
  string getBookingDate() const { return bookingDate; }
  string getStatus() const { return status; }

  void setStatus(const string &s) { status = s; }

  // Generate unique booking ID
  static string generateId() {
    srand(time(0));
    string id = "BK";
    for (int i = 0; i < 6; i++) {
      id += to_string(rand() % 10);
    }
    return id;
  }

  // Display booking details (ticket style)
  void displayTicket() const {
    cout << endl;
    setColor(CYAN);
    cout << "  ╔══════════════════════════════════════════════╗" << endl;
    cout << "  ║            ";
    setColor(YELLOW);
    cout << "BUS RESERVATION TICKET";
    setColor(CYAN);
    cout << "            ║" << endl;
    cout << "  ╠══════════════════════════════════════════════╣" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Booking ID  : ";
    setColor(GREEN);
    cout << left << setw(28) << bookingId;
    setColor(CYAN);
    cout << " ║" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Bus Number  : ";
    setColor(YELLOW);
    cout << left << setw(28) << busNumber;
    setColor(CYAN);
    cout << " ║" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Seat Number : ";
    setColor(YELLOW);
    cout << left << setw(28) << seatNumber;
    setColor(CYAN);
    cout << " ║" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Passenger   : ";
    setColor(YELLOW);
    cout << left << setw(28) << passenger.getName();
    setColor(CYAN);
    cout << " ║" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Phone       : ";
    setColor(YELLOW);
    cout << left << setw(28) << passenger.getPhone();
    setColor(CYAN);
    cout << " ║" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Date        : ";
    setColor(YELLOW);
    cout << left << setw(28) << bookingDate;
    setColor(CYAN);
    cout << " ║" << endl;

    setColor(CYAN);
    cout << "  ║ ";
    setColor(WHITE);
    cout << " Status      : ";
    if (status == "CONFIRMED")
      setColor(GREEN);
    else
      setColor(RED);
    cout << left << setw(28) << status;
    setColor(CYAN);
    cout << " ║" << endl;

    cout << "  ╚══════════════════════════════════════════════╝" << endl;
    resetColor();
  }

  // Serialize booking to string
  string serialize() const {
    return bookingId + "|" + to_string(busNumber) + "|" +
           to_string(seatNumber) + "|" + passenger.serialize() + "|" +
           bookingDate + "|" + status;
  }

  // Deserialize booking from string
  static Booking deserialize(const string &data) {
    Booking b;
    stringstream ss(data);
    string token;
    getline(ss, token, '|');
    b.bookingId = token;
    getline(ss, token, '|');
    b.busNumber = stoi(token);
    getline(ss, token, '|');
    b.seatNumber = stoi(token);

    // Parse passenger data (4 pipe-separated fields)
    string passengerData;
    string pName, pAge, pGender, pPhone;
    getline(ss, pName, '|');
    getline(ss, pAge, '|');
    getline(ss, pGender, '|');
    getline(ss, pPhone, '|');
    passengerData = pName + "|" + pAge + "|" + pGender + "|" + pPhone;
    b.passenger = Passenger::deserialize(passengerData);

    getline(ss, token, '|');
    b.bookingDate = token;
    getline(ss, token, '|');
    b.status = token;
    return b;
  }
};

// ──────────────────────────────────────────
//  BusReservationSystem Class (Main System)
// ──────────────────────────────────────────
class BusReservationSystem {
private:
  vector<Bus> buses;
  vector<Booking> bookings;

  // ── File Operations ──

  void loadBuses() {
    buses.clear();
    ifstream file(BUSES_FILE);
    if (!file.is_open())
      return;
    string line;
    while (getline(file, line)) {
      if (!line.empty()) {
        buses.push_back(Bus::deserialize(line));
      }
    }
    file.close();
  }

  void saveBuses() {
    ofstream file(BUSES_FILE);
    for (const auto &bus : buses) {
      file << bus.serialize() << endl;
    }
    file.close();
  }

  void loadBookings() {
    bookings.clear();
    ifstream file(BOOKINGS_FILE);
    if (!file.is_open())
      return;
    string line;
    while (getline(file, line)) {
      if (!line.empty()) {
        bookings.push_back(Booking::deserialize(line));
      }
    }
    file.close();
  }

  void saveBookings() {
    ofstream file(BOOKINGS_FILE);
    for (const auto &booking : bookings) {
      file << booking.serialize() << endl;
    }
    file.close();
  }

  // ── Helper ──

  Bus *findBus(int busNumber) {
    for (auto &bus : buses) {
      if (bus.getBusNumber() == busNumber)
        return &bus;
    }
    return nullptr;
  }

  string getCurrentDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buf[20];
    sprintf(buf, "%02d-%02d-%04d", ltm->tm_mday, ltm->tm_mon + 1,
            1900 + ltm->tm_year);
    return string(buf);
  }

  // ── Admin Functions ──

  void adminAddBus() {
    printHeader("ADD NEW BUS");
    Bus newBus;
    newBus.inputDetails();

    // Check for duplicate bus number
    if (findBus(newBus.getBusNumber())) {
      printError("Bus with number " + to_string(newBus.getBusNumber()) +
                 " already exists!");
      pause();
      return;
    }

    buses.push_back(newBus);
    saveBuses();
    cout << endl;
    printSuccess("Bus added successfully!");
    newBus.displayDetailed();
    pause();
  }

  void adminRemoveBus() {
    printHeader("REMOVE BUS");

    if (buses.empty()) {
      printWarning("No buses in the system.");
      pause();
      return;
    }

    adminViewBuses();

    int busNum;
    cout << endl;
    setColor(WHITE);
    cout << "  Enter Bus Number to remove: ";
    setColor(YELLOW);
    cin >> busNum;
    resetColor();

    auto it = remove_if(buses.begin(), buses.end(), [busNum](const Bus &b) {
      return b.getBusNumber() == busNum;
    });

    if (it != buses.end()) {
      buses.erase(it, buses.end());
      saveBuses();

      // Also remove related bookings
      auto bit = remove_if(
          bookings.begin(), bookings.end(),
          [busNum](const Booking &b) { return b.getBusNumber() == busNum; });
      bookings.erase(bit, bookings.end());
      saveBookings();

      printSuccess("Bus " + to_string(busNum) + " removed successfully!");
    } else {
      printError("Bus not found!");
    }
    pause();
  }

  void adminViewBuses() {
    if (buses.empty()) {
      printWarning("No buses available in the system.");
      return;
    }

    setColor(CYAN);
    cout << "  " << left << setw(8) << "BUS#" << setw(18) << "BUS NAME"
         << setw(14) << "FROM" << setw(14) << "TO" << setw(10) << "DEPART"
         << setw(10) << "ARRIVE" << setw(6) << "SEATS"
         << "FARE" << endl;
    resetColor();
    printLine('-', 90);

    for (const auto &bus : buses) {
      bus.displayRow();
    }
    printLine('-', 90);
  }

  void adminViewAllBookings() {
    printHeader("ALL BOOKINGS");

    if (bookings.empty()) {
      printWarning("No bookings found.");
      pause();
      return;
    }

    setColor(CYAN);
    cout << "  " << left << setw(12) << "BOOKING ID" << setw(8) << "BUS#"
         << setw(6) << "SEAT" << setw(20) << "PASSENGER" << setw(14) << "PHONE"
         << setw(12) << "DATE"
         << "STATUS" << endl;
    resetColor();
    printLine('-', 80);

    for (const auto &b : bookings) {
      setColor(WHITE);
      cout << "  " << left << setw(12) << b.getBookingId() << setw(8)
           << b.getBusNumber() << setw(6) << b.getSeatNumber() << setw(20)
           << b.getPassenger().getName() << setw(14)
           << b.getPassenger().getPhone() << setw(12) << b.getBookingDate();
      if (b.getStatus() == "CONFIRMED")
        setColor(GREEN);
      else
        setColor(RED);
      cout << b.getStatus() << endl;
      resetColor();
    }
    printLine('-', 80);

    // Summary
    int confirmed = 0, cancelled = 0;
    for (const auto &b : bookings) {
      if (b.getStatus() == "CONFIRMED")
        confirmed++;
      else
        cancelled++;
    }
    cout << endl;
    setColor(GREEN);
    cout << "  Confirmed: " << confirmed;
    setColor(RED);
    cout << "   Cancelled: " << cancelled;
    setColor(WHITE);
    cout << "   Total: " << bookings.size() << endl;
    resetColor();

    pause();
  }

  // ── Admin Menu ──

  void adminMenu() {
    while (true) {
      printHeader("ADMIN PANEL");

      setColor(WHITE);
      cout << "  [1] Add New Bus" << endl;
      cout << "  [2] Remove Bus" << endl;
      cout << "  [3] View All Buses" << endl;
      cout << "  [4] View All Bookings" << endl;
      cout << "  [5] Back to Main Menu" << endl;
      cout << endl;
      printLine('-', 40);
      cout << "  ";
      setColor(CYAN);
      cout << "Enter your choice: ";
      setColor(YELLOW);

      int choice;
      cin >> choice;
      resetColor();

      switch (choice) {
      case 1:
        adminAddBus();
        break;
      case 2:
        adminRemoveBus();
        break;
      case 3:
        printHeader("ALL BUSES");
        adminViewBuses();
        pause();
        break;
      case 4:
        adminViewAllBookings();
        break;
      case 5:
        return;
      default:
        printError("Invalid choice! Try again.");
        pause();
      }
    }
  }

  bool adminLogin() {
    printHeader("ADMIN LOGIN");

    string user, pass;
    cout << "  ";
    setColor(WHITE);
    cout << "Username : ";
    setColor(YELLOW);
    cin >> user;
    cout << "  ";
    setColor(WHITE);
    cout << "Password : ";
    setColor(YELLOW);
    cin >> pass;
    resetColor();

    if (user == ADMIN_USER && pass == ADMIN_PASS) {
      printSuccess("Login successful! Welcome, Admin.");
      Sleep(1000);
      return true;
    }
    printError("Invalid credentials!");
    pause();
    return false;
  }

  // ── Passenger Functions ──

  void passengerSearchBuses() {
    printHeader("SEARCH BUSES");

    string src, dest;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "  ";
    setColor(WHITE);
    cout << "Enter Source City      : ";
    setColor(YELLOW);
    getline(cin, src);
    cout << "  ";
    setColor(WHITE);
    cout << "Enter Destination City : ";
    setColor(YELLOW);
    getline(cin, dest);
    resetColor();

    // Convert to lowercase for matching
    string srcLower = src, destLower = dest;
    transform(srcLower.begin(), srcLower.end(), srcLower.begin(), ::tolower);
    transform(destLower.begin(), destLower.end(), destLower.begin(), ::tolower);

    cout << endl;
    printInfo("Searching for buses from " + src + " to " + dest + "...");
    cout << endl;

    vector<Bus *> results;
    for (auto &bus : buses) {
      string busSrc = bus.getSource(), busDest = bus.getDestination();
      transform(busSrc.begin(), busSrc.end(), busSrc.begin(), ::tolower);
      transform(busDest.begin(), busDest.end(), busDest.begin(), ::tolower);

      if (busSrc == srcLower && busDest == destLower) {
        results.push_back(&bus);
      }
    }

    if (results.empty()) {
      printWarning("No buses found for this route.");
    } else {
      setColor(GREEN);
      cout << "  Found " << results.size() << " bus(es):" << endl;
      resetColor();
      cout << endl;

      setColor(CYAN);
      cout << "  " << left << setw(8) << "BUS#" << setw(18) << "BUS NAME"
           << setw(14) << "FROM" << setw(14) << "TO" << setw(10) << "DEPART"
           << setw(10) << "ARRIVE" << setw(6) << "SEATS"
           << "FARE" << endl;
      resetColor();
      printLine('-', 90);

      for (const auto &bus : results) {
        bus->displayRow();
      }
      printLine('-', 90);
    }
    pause();
  }

  void passengerBookTicket() {
    printHeader("BOOK TICKET");

    if (buses.empty()) {
      printWarning("No buses available for booking.");
      pause();
      return;
    }

    // Show available buses
    adminViewBuses();

    int busNum;
    cout << endl;
    setColor(WHITE);
    cout << "  Enter Bus Number to book: ";
    setColor(YELLOW);
    cin >> busNum;
    resetColor();

    Bus *bus = findBus(busNum);
    if (!bus) {
      printError("Bus not found!");
      pause();
      return;
    }

    if (bus->getAvailableSeats() == 0) {
      printError("Sorry! No seats available on this bus.");
      pause();
      return;
    }

    // Show seat map
    bus->displaySeatMap();

    int seatNum;
    cout << endl;
    setColor(WHITE);
    cout << "  Enter Seat Number to book: ";
    setColor(YELLOW);
    cin >> seatNum;
    cin.ignore();
    resetColor();

    if (!bus->isSeatAvailable(seatNum)) {
      printError("Seat " + to_string(seatNum) + " is not available!");
      pause();
      return;
    }

    // Get passenger details
    cout << endl;
    printLine('-', 40);
    setColor(CYAN);
    cout << "  PASSENGER DETAILS" << endl;
    printLine('-', 40);

    Passenger passenger;
    passenger.inputDetails();

    // Confirm booking
    cout << endl;
    printLine('-', 50);
    setColor(WHITE);
    cout << "  BOOKING SUMMARY:" << endl;
    setColor(WHITE);
    cout << "  Bus   : ";
    setColor(CYAN);
    cout << bus->getBusName() << " (" << bus->getBusNumber() << ")" << endl;
    setColor(WHITE);
    cout << "  Route : ";
    setColor(GREEN);
    cout << bus->getSource() << " --> " << bus->getDestination() << endl;
    setColor(WHITE);
    cout << "  Seat  : ";
    setColor(YELLOW);
    cout << seatNum << endl;
    setColor(WHITE);
    cout << "  Fare  : ";
    setColor(GREEN);
    cout << "Rs. " << fixed << setprecision(2) << bus->getFare() << endl;
    resetColor();
    printLine('-', 50);

    char confirm;
    setColor(WHITE);
    cout << "\n  Confirm booking? (Y/N): ";
    setColor(YELLOW);
    cin >> confirm;
    cin.ignore();
    resetColor();

    if (toupper(confirm) == 'Y') {
      bus->bookSeat(seatNum);
      string bookingId = Booking::generateId();
      Booking newBooking(bookingId, busNum, seatNum, passenger,
                         getCurrentDate());
      bookings.push_back(newBooking);

      saveBuses();
      saveBookings();

      printSuccess("Ticket booked successfully!");
      newBooking.displayTicket();
    } else {
      printInfo("Booking cancelled by user.");
    }
    pause();
  }

  void passengerCancelTicket() {
    printHeader("CANCEL TICKET");

    string bookingId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    setColor(WHITE);
    cout << "  Enter Booking ID: ";
    setColor(YELLOW);
    getline(cin, bookingId);
    resetColor();

    // Find booking
    Booking *found = nullptr;
    for (auto &b : bookings) {
      if (b.getBookingId() == bookingId && b.getStatus() == "CONFIRMED") {
        found = &b;
        break;
      }
    }

    if (!found) {
      printError("Booking not found or already cancelled!");
      pause();
      return;
    }

    // Show booking details
    found->displayTicket();

    char confirm;
    setColor(WHITE);
    cout << "\n  Are you sure you want to cancel? (Y/N): ";
    setColor(YELLOW);
    cin >> confirm;
    cin.ignore();
    resetColor();

    if (toupper(confirm) == 'Y') {
      // Free the seat on the bus
      Bus *bus = findBus(found->getBusNumber());
      if (bus) {
        bus->cancelSeat(found->getSeatNumber());
      }

      found->setStatus("CANCELLED");

      saveBuses();
      saveBookings();

      printSuccess("Booking " + bookingId + " has been cancelled.");
      printInfo("Refund will be processed within 5-7 business days.");
    } else {
      printInfo("Cancellation aborted.");
    }
    pause();
  }

  void passengerCheckStatus() {
    printHeader("CHECK BOOKING STATUS");

    string bookingId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    setColor(WHITE);
    cout << "  Enter Booking ID: ";
    setColor(YELLOW);
    getline(cin, bookingId);
    resetColor();

    for (const auto &b : bookings) {
      if (b.getBookingId() == bookingId) {
        Bus *bus = findBus(b.getBusNumber());
        if (bus) {
          bus->displayDetailed();
        }
        b.displayTicket();
        pause();
        return;
      }
    }

    printError("Booking ID not found!");
    pause();
  }

  void passengerViewBuses() {
    printHeader("AVAILABLE BUSES");
    if (buses.empty()) {
      printWarning("No buses are currently available.");
    } else {
      setColor(CYAN);
      cout << "  " << left << setw(8) << "BUS#" << setw(18) << "BUS NAME"
           << setw(14) << "FROM" << setw(14) << "TO" << setw(10) << "DEPART"
           << setw(10) << "ARRIVE" << setw(6) << "SEATS"
           << "FARE" << endl;
      resetColor();
      printLine('-', 90);

      for (const auto &bus : buses) {
        bus.displayRow();
      }
      printLine('-', 90);
    }
    pause();
  }

  // ── Passenger Menu ──

  void passengerMenu() {
    while (true) {
      printHeader("PASSENGER PANEL");

      setColor(WHITE);
      cout << "  [1] View Available Buses" << endl;
      cout << "  [2] Search Buses by Route" << endl;
      cout << "  [3] Book a Ticket" << endl;
      cout << "  [4] Cancel a Ticket" << endl;
      cout << "  [5] Check Booking Status" << endl;
      cout << "  [6] Back to Main Menu" << endl;
      cout << endl;
      printLine('-', 40);
      cout << "  ";
      setColor(CYAN);
      cout << "Enter your choice: ";
      setColor(YELLOW);

      int choice;
      cin >> choice;
      resetColor();

      switch (choice) {
      case 1:
        passengerViewBuses();
        break;
      case 2:
        passengerSearchBuses();
        break;
      case 3:
        passengerBookTicket();
        break;
      case 4:
        passengerCancelTicket();
        break;
      case 5:
        passengerCheckStatus();
        break;
      case 6:
        return;
      default:
        printError("Invalid choice! Try again.");
        pause();
      }
    }
  }

  // ── About Section ──

  void showAbout() {
    printHeader("ABOUT THIS PROJECT");

    setColor(CYAN);
    cout << "  ╔══════════════════════════════════════════════╗" << endl;
    cout << "  ║                                              ║" << endl;
    cout << "  ║       BUS RESERVATION SYSTEM v1.0            ║" << endl;
    cout << "  ║       Minor Project - C++                    ║" << endl;
    cout << "  ║                                              ║" << endl;
    cout << "  ╠══════════════════════════════════════════════╣" << endl;
    cout << "  ║                                              ║" << endl;
    setColor(WHITE);
    cout << "  ║  Features:                                   ║" << endl;
    cout << "  ║  * Admin & Passenger login system            ║" << endl;
    cout << "  ║  * Add, remove and manage buses              ║" << endl;
    cout << "  ║  * Book tickets with visual seat map         ║" << endl;
    cout << "  ║  * Cancel tickets with refund info           ║" << endl;
    cout << "  ║  * Search buses by route                     ║" << endl;
    cout << "  ║  * Booking status tracking                   ║" << endl;
    cout << "  ║  * File-based data persistence               ║" << endl;
    setColor(CYAN);
    cout << "  ║                                              ║" << endl;
    cout << "  ╠══════════════════════════════════════════════╣" << endl;
    setColor(WHITE);
    cout << "  ║  Concepts Used:                              ║" << endl;
    cout << "  ║  * Object-Oriented Programming               ║" << endl;
    cout << "  ║  * File Handling (fstream)                   ║" << endl;
    cout << "  ║  * Vectors & STL Algorithms                  ║" << endl;
    cout << "  ║  * Encapsulation & Abstraction               ║" << endl;
    cout << "  ║  * Serialization / Deserialization            ║" << endl;
    setColor(CYAN);
    cout << "  ║                                              ║" << endl;
    cout << "  ╚══════════════════════════════════════════════╝" << endl;
    resetColor();

    pause();
  }

public:
  BusReservationSystem() {
    loadBuses();
    loadBookings();

    // Add some sample buses if system is empty (first run)
    if (buses.empty()) {
      buses.push_back(Bus(101, "Rajdhani Express", "Delhi", "Mumbai", "06:00",
                          "22:00", 1500, 40));
      buses.push_back(Bus(102, "Shatabdi Deluxe", "Delhi", "Jaipur", "08:00",
                          "14:00", 800, 36));
      buses.push_back(Bus(103, "Volvo AC Sleeper", "Mumbai", "Pune", "10:00",
                          "14:30", 600, 30));
      buses.push_back(Bus(104, "Super Fast", "Bangalore", "Chennai", "07:00",
                          "13:00", 700, 40));
      buses.push_back(Bus(105, "Night Rider", "Hyderabad", "Bangalore", "21:00",
                          "06:00", 1200, 36));
      buses.push_back(Bus(106, "City Connect", "Jaipur", "Udaipur", "09:00",
                          "15:00", 550, 32));
      saveBuses();
      printInfo("Sample buses loaded for first run.");
    }
  }

  // ── Main Menu ──

  void run() {
    while (true) {
      printHeader("BUS RESERVATION SYSTEM");

      setColor(DARK_CYAN);
      cout << "     ";
      for (int i = 0; i < 50; i++)
        cout << "_";
      cout << endl;
      setColor(CYAN);
      cout << "    |                                                  |"
           << endl;
      cout << "    |       ____  _    _ ____    ____  ______  ____    |"
           << endl;
      cout << "    |      |  _ \\| |  | / ___|  |  _ \\| ____|/ ___|   |"
           << endl;
      cout << "    |      | |_) | |  | \\___ \\  | |_) |  _|  \\___ \\   |"
           << endl;
      cout << "    |      |  _ <| |__| |___) | |  _ <| |___  ___) |  |" << endl;
      cout << "    |      |_| \\_\\\\____/|____/  |_| \\_\\_____|/____/   |"
           << endl;
      cout << "    |                                                  |"
           << endl;
      setColor(YELLOW);
      cout << "    |         RESERVATION  &  BOOKING  SYSTEM          |"
           << endl;
      setColor(DARK_CYAN);
      cout << "    |__________________________________________________|"
           << endl;
      resetColor();

      cout << endl;
      setColor(WHITE);
      cout << "         [1]  Admin Login" << endl;
      cout << "         [2]  Passenger Portal" << endl;
      cout << "         [3]  About" << endl;
      cout << "         [4]  Exit" << endl;
      cout << endl;
      printLine('-', 40);
      cout << "  ";
      setColor(CYAN);
      cout << "Enter your choice: ";
      setColor(YELLOW);

      int choice;
      cin >> choice;
      resetColor();

      switch (choice) {
      case 1:
        if (adminLogin())
          adminMenu();
        break;
      case 2:
        passengerMenu();
        break;
      case 3:
        showAbout();
        break;
      case 4:
        printHeader("GOODBYE!");
        setColor(GREEN);
        cout << "  Thank you for using Bus Reservation System!" << endl;
        cout << "  Have a safe journey! " << endl;
        resetColor();
        cout << endl;
        exit(0);
      default:
        printError("Invalid choice! Please try again.");
        pause();
      }
    }
  }
};

// ──────────────────────────────────────────
//  Main Function
// ──────────────────────────────────────────
int main() {
  // Set console title
  SetConsoleTitle("Bus Reservation System - Minor Project");

  // Enable UTF-8 output
  SetConsoleOutputCP(65001);

  BusReservationSystem system;
  system.run();

  return 0;
}
