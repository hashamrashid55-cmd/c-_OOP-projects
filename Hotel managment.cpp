#include <iostream>
#include <iomanip>
#include <string>
#include <map>

using namespace std;

const int MAX_ROOMS = 100;   // Maximum number of rooms
const int MAX_GUESTS = 100;  // Maximum number of guests

// Room Class: Represents a room in the hotel
class Room {
private:
   int roomNumber;        // Unique room number
   string roomType;       // Type of the room (e.g., Single, Double)
   double price;          // Price of the room
   bool isBooked;         // Booking status of the room

public:
   // Constructor to initialize room details
   Room(int number = 0, string type = "", double price = 0.0)
       : roomNumber(number), roomType(type), price(price), isBooked(false) {}

   // Getters
   int getRoomNumber() const { return roomNumber; }
   string getRoomType() const { return roomType; }
   double getPrice() const { return price; }
   bool getBookingStatus() const { return isBooked; }

   // Methods to book and free the room
   void bookRoom() { isBooked = true; }
   void freeRoom() { isBooked = false; }

   // Display room details
   void displayRoom() const {
       cout << setw(10) << roomNumber << setw(15) << roomType
           << setw(10) << price << setw(15)
           << (isBooked ? "Booked" : "Available") << endl;
   }
};

// Guest Class: Represents a hotel guest
class Guest {
private:
   string name;           // Guest name
   string contactNumber;  // Guest contact number

public:
   // Constructor to initialize guest details
   Guest(string name = "", string contact = "") : name(name), contactNumber(contact) {}

   // Getters
   string getName() const { return name; }
   string getContactNumber() const { return contactNumber; }

   // Display guest details
   void displayGuest() const {
       cout << setw(15) << name << setw(15) << contactNumber << endl;
   }
};

// Booking Class: Represents a room booking
class Booking {
private:
   int roomNumber;                // Room number being booked
   string guestName;              // Name of the guest
   double totalBill;              // Total bill amount

public:
   // Constructor to initialize booking details
   Booking(int roomNum = 0, string guest = "", double bill = 0.0)
       : roomNumber(roomNum), guestName(guest), totalBill(bill) {}

   // Add a service to the booking
   void addService(double cost) {
       totalBill += cost;
   }

   // Display booking details
   void displayBooking() const {
       cout << "Room Number: " << roomNumber << "\nGuest Name: " << guestName
           << "\nTotal Bill: $" << totalBill << endl;
   }
};

// Hotel Class: Manages the hotel operations
class Hotel {
private:
   Room rooms[MAX_ROOMS];           // Array of rooms
   Guest guests[MAX_GUESTS];        // Array of guests
   map<int, Booking> bookings;      // Map of room number to bookings
   int roomCount;                   // Current number of rooms
   int guestCount;                  // Current number of guests

public:
   // Constructor
   Hotel() : roomCount(0), guestCount(0) {}

   // Add a new room
   void addRoom(int number, string type, double price) {
       if (roomCount < MAX_ROOMS) {
           rooms[roomCount++] = Room(number, type, price);
           cout << "Room added successfully!\n";
       }
       else {
           cout << "Cannot add more rooms. Maximum limit reached.\n";
       }
   }

   // Display all rooms
   void displayRooms() {
       cout << setw(10) << "Room No" << setw(15) << "Type"
           << setw(10) << "Price" << setw(15) << "Status" << endl;
       for (int i = 0; i < roomCount; ++i) {
           rooms[i].displayRoom();      
       }
   }

   // Add a new guest
   void addGuest(string name, string contact) {
       if (guestCount < MAX_GUESTS) {
           guests[guestCount++] = Guest(name, contact);
           cout << "Guest added successfully!\n";
       }
       else {
           cout << "Cannot add more guests. Maximum limit reached.\n";
       }
   }

   // Display all guests
   void displayGuests() {
       cout << setw(15) << "Name" << setw(15) << "Contact" << endl;
       for (int i = 0; i < guestCount; ++i) {
           guests[i].displayGuest();
       }
   }

   // Book a room for a guest
   void bookRoom(int roomNumber, string guestName) {
       for (int i = 0; i < roomCount; ++i) {
           if (rooms[i].getRoomNumber() == roomNumber) {
               if (rooms[i].getBookingStatus()) {
                   cout << "Room is already booked!\n";
                   return;
               }
               rooms[i].bookRoom();
               bookings[roomNumber] = Booking(roomNumber, guestName, rooms[i].getPrice());
               cout << "Room booked successfully!\n";
               return;
           }
       }
       cout << "Room not found!\n";
   }

   // Cancel a booking
   void cancelBooking(int roomNumber) {
       if (bookings.find(roomNumber) != bookings.end()) {
           for (int i = 0; i < roomCount; ++i) {
               if (rooms[i].getRoomNumber() == roomNumber) {
                   rooms[i].freeRoom();
                   break;
               }
           }
           bookings.erase(roomNumber);
           cout << "Booking cancelled successfully!\n";
       }
       else {
           cout << "No booking found for this room!\n";
       }
   }

   // Add a service to a booking
   void addServiceToBooking(int roomNumber, double cost) {
       if (bookings.find(roomNumber) != bookings.end()) {
           bookings[roomNumber].addService(cost);
           cout << "Service added successfully!\n";
       }
       else {
           cout << "No booking found for this room!\n";
       }
   }

   // Generate an invoice for a booking
   void generateInvoice(int roomNumber) {
       if (bookings.find(roomNumber) != bookings.end()) {
           cout << "\n===== Invoice =====\n";
           bookings[roomNumber].displayBooking();
           cout << "===================\n";
       }
       else {
           cout << "No booking found for this room!\n";
       }
   }
};

// Main function: Handles user input and menu
int main() {
   Hotel hotel;   // Create a Hotel object
   int choice;

   do {
       // Display menu
       cout << "\n========= Hotel Management System =========\n";
       cout << "1. Add Room\n";
       cout << "2. Display All Rooms\n";
       cout << "3. Add Guest\n";
       cout << "4. Display All Guests\n";
       cout << "5. Book a Room\n";
       cout << "6. Cancel Booking\n";
       cout << "7. Add Service to Booking\n";
       cout << "8. Generate Invoice\n";
       cout << "9. Exit\n";
       cout << "Enter your choice: ";
       cin >> choice;

       switch (choice) {
       case 1: {
           int roomNumber;
           string roomType;
           double price;
           cout << "Enter Room Number: ";
           cin >> roomNumber;
           cout << "Enter Room Type: ";
           cin >> roomType;
           cout << "Enter Room Price: ";
           cin >> price;
           hotel.addRoom(roomNumber, roomType, price);
           break;
       }
       case 2:
           hotel.displayRooms();
           break;
       case 3: {
           string name, contact;
           cout << "Enter Guest Name: ";
           cin.ignore();
           getline(cin, name);
           cout << "Enter Contact Number: ";
           getline(cin, contact);
           hotel.addGuest(name, contact);
           break;
       }
       case 4:
           hotel.displayGuests();
           break;
       case 5: {
           int roomNumber;
           string guestName;
           cout << "Enter Room Number: ";
           cin >> roomNumber;
           cout << "Enter Guest Name: ";
           cin.ignore();
           getline(cin, guestName);
           hotel.bookRoom(roomNumber, guestName);
           break;
       }
       case 6: {
           int roomNumber;
           cout << "Enter Room Number to Cancel Booking: ";
           cin >> roomNumber;
           hotel.cancelBooking(roomNumber);
           break;
       }
       case 7: {
           int roomNumber;
           double cost;
           cout << "Enter Room Number: ";
           cin >> roomNumber;
           cout << "Enter Service Cost: ";
           cin >> cost;
           hotel.addServiceToBooking(roomNumber, cost);
           break;
       }
       case 8: {
           int roomNumber;
           cout << "Enter Room Number for Invoice: ";
           cin >> roomNumber;
           hotel.generateInvoice(roomNumber);
           break;
       }
       case 9:
           cout << "Exiting...\n";
           break;
       default:
           cout << "Invalid choice! Try again.\n";
       }
   } while (choice != 9);

   return 0;
}
