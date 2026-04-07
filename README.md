# 🚌 Bus Reservation System — Minor Project (C++)

A console-based **Bus Reservation System** built using C++ with Object-Oriented Programming, file handling, and a color-coded interactive UI.

---

## 📋 Features

### 🔐 Admin Panel
| Feature | Description |
|---------|-------------|
| Add Bus | Register new buses with route, timings, and fare |
| Remove Bus | Delete buses and associated bookings |
| View All Buses | Tabular display of entire fleet |
| View All Bookings | Complete booking history with status |

### 🧑‍💼 Passenger Portal
| Feature | Description |
|---------|-------------|
| View Available Buses | Browse all buses with availability |
| Search by Route | Find buses between specific cities |
| Book Ticket | Visual seat map, select seat, get ticket |
| Cancel Ticket | Cancel with booking ID, auto seat release |
| Check Status | View booking details and bus info |

### 🎨 UI Features
- Color-coded console output (Green = success, Red = error, etc.)
- ASCII art banner on the main menu
- Visual seat map with aisle layout (`[XX]` style)
- Formatted ticket display with box-drawing characters

---

## 🛠️ Concepts Used

- **Object-Oriented Programming** — Classes: `Bus`, `Passenger`, `Booking`, `BusReservationSystem`
- **Encapsulation** — Private data members with public getters/setters
- **File Handling** — `fstream` for persistent data storage (`buses.dat`, `bookings.dat`)
- **STL** — `vector`, `string`, `algorithm`, `stringstream`
- **Serialization** — Custom serialize/deserialize for file I/O
- **Windows API** — `windows.h` for colored console output

---

## 🚀 How to Compile & Run

### Prerequisites
- Windows OS
- g++ compiler (MinGW) or any C++ compiler supporting C++17

### Compile
```bash
g++ -o bus_system.exe main.cpp -std=c++17
```

### Run
```bash
./bus_system.exe
```

---

## 🔑 Default Admin Credentials

| Field    | Value      |
|----------|------------|
| Username | `admin`    |
| Password | `admin123` |

---

## 📁 File Structure

```
bus reservation system/
├── main.cpp          # Complete source code
├── README.md         # Project documentation
├── bus_system.exe    # Compiled executable
├── buses.dat         # Bus data (auto-generated)
└── bookings.dat      # Booking data (auto-generated)
```

---

## 📸 Sample Workflow

1. **Launch** → Main menu with ASCII banner
2. **Passenger Portal** → View buses → Select bus → See seat map
3. **Book Ticket** → Enter passenger details → Confirm → Get ticket with Booking ID
4. **Cancel Ticket** → Enter Booking ID → Confirm → Seat released
5. **Admin Login** → Add/remove buses, view all bookings

---

## 📌 Notes

- 6 sample buses are pre-loaded on first run
- Data persists across sessions via `.dat` files
- Maximum 40 seats per bus
- Booking IDs are auto-generated (format: `BKxxxxxx`)
