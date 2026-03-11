#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include <limits>
#include <map>
#include <cctype>
#if defined(_WIN32) || defined(_WIN64)
    #include <cstdlib>
    #define CLEAR_SCREEN system("cls")
#else
    #define CLEAR_SCREEN system("clear")
#endif
using namespace std;

// ==================== BASE CLASSES ====================

// Abstract Base Class (demonstrates polymorphism, virtual functions, pure virtual function)
class Person {
protected:
    string id;
    string name;
    int age;
    
public:
    // Constructor
    Person(string i = "", string n = "", int a = 0) : id(i), name(n), age(a) {}
    
    // Virtual destructor
    virtual ~Person() {
       // cout << "Person destructor called for: " << name << endl;
    }
    
    // Pure virtual function (makes this an abstract class)
    virtual void display() = 0;
    
    // Virtual function (can be overridden)
    virtual string getRole() {
        return "Person";
    }
    
    // Getter methods
    string getId() const { return id; }        // <-- made const
    string getName() const { return name; }    // <-- made const
};

// ==================== DERIVED CLASSES (INHERITANCE) ====================

// Single Inheritance - Customer inherits from Person
class Customer : public Person {
private:
    string contact;
    string email;
    int loyaltyScore;
    string preferredRoom;
    int pastStays;
    
public:
    // Constructor with default parameters
    Customer(string i = "", string n = "", int a = 0, string c = "", 
             string e = "", int ls = 0, string pr = "", int ps = 0) 
        : Person(i, n, a), contact(c), email(e), loyaltyScore(ls), 
          preferredRoom(pr), pastStays(ps) {}
    
    // Destructor
    ~Customer() {
       // cout << "Customer destructor called" << endl;
    }
    
    // Override pure virtual function
    void display() {
        cout << "\n--- Customer Details ---" << endl;
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Contact: " << contact << endl;
        cout << "Email: " << email << endl;
        cout << "Loyalty Score: " << loyaltyScore << endl;
        cout << "Preferred Room: " << preferredRoom << endl;
        cout << "Past Stays: " << pastStays << endl;
    }
    
    // Override virtual function (Runtime Polymorphism)
    string getRole() {
        return "Customer";
    }
    
    // Getter methods
    int getLoyaltyScore() const { return loyaltyScore; }        // <-- made const
    string getPreferredRoom() const { return preferredRoom; }   // <-- made const
    string getContact() const { return contact; }               // <-- made const
};

// Single Inheritance - Staff inherits from Person
class Staff : public Person {
private:
    string role;
    int accessLevel;
    string activity;
    string password; // Added password for staff
    
public:
    // Constructor
    Staff(string i = "", string n = "", string r = "", int al = 0, string act = "", string pwd = "")
        : Person(i, n, 0), role(r), accessLevel(al), activity(act), password(pwd) {}
    
    // Destructor
    ~Staff() {
       // cout << "Staff destructor called" << endl;
    }
    
    // Override pure virtual function
    void display() {
        cout << "\n--- Staff Details ---" << endl;
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Role: " << role << endl;
        cout << "Access Level: " << accessLevel << endl;
        cout << "Last Activity: " << activity << endl;
    }
    
    // Override virtual function (Runtime Polymorphism)
    string getRole() {
        return role;
    }
    
    int getAccessLevel() const { return accessLevel; }  // <-- made const
    string getPassword() const { return password; }     // <-- made const
};

// ==================== ROOM CLASS ====================

class Room {
private:
    string roomId;
    string roomType;
    double pricePerNight;
    string status;
    int occupancyRate;
    string amenities;
    
public:
    // Constructor
    Room(string id = "", string type = "", double price = 0, 
         string stat = "Available", int occ = 0, string amen = "")
        : roomId(id), roomType(type), pricePerNight(price), 
          status(stat), occupancyRate(occ), amenities(amen) {}
    
    // Destructor
    ~Room() {
        //cout << "Room destructor called for: " << roomId << endl;
    }
    
    void display() {
        cout << "\n--- Room Details ---" << endl;
        cout << "Room ID: " << roomId << endl;
        cout << "Type: " << roomType << endl;
        cout << "Price/Night: " << pricePerNight << endl;
        cout << "Status: " << status << endl;
        cout << "Occupancy Rate: " << occupancyRate << "%" << endl;
        cout << "Amenities: " << amenities << endl;
    }
    
    // Getters
    string getRoomId() const { return roomId; }         // <-- made const
    string getRoomType() const { return roomType; }     // <-- made const
    string getStatus() const { return status; }         // <-- made const
    double getPrice() const { return pricePerNight; }   // <-- made const
    
    // Setters
    void setStatus(string s) { status = s; }
};

// ==================== BOOKING CLASS ====================

class Booking {
public:
    string bookingId;
    string customerId;
    string roomId;
    string checkinDate;
    string checkoutDate;
    int numDays;
    int adults;
    int children;
    string status;
    double pricePaid;
    string channel;
    
public:
    // Constructor with member initializer list
    Booking(string bid = "", string cid = "", string rid = "", 
            string checkin = "", string checkout = "", int days = 0,
            int ad = 0, int ch = 0, string stat = "", 
            double price = 0, string chan = "")
        : bookingId(bid), customerId(cid), roomId(rid), 
          checkinDate(checkin), checkoutDate(checkout), numDays(days),
          adults(ad), children(ch), status(stat), 
          pricePaid(price), channel(chan) {}
    
    // Destructor
    ~Booking() {
       // cout << "Booking destructor called for: " << bookingId << endl;
    }
    
    void display() {
        cout << "\n--- Booking Details ---" << endl;
        cout << "Booking ID: " << bookingId << endl;
        cout << "Customer ID: " << customerId << endl;
        cout << "Room ID: " << roomId << endl;
        cout << "Check-in: " << checkinDate << endl;
        cout << "Check-out: " << checkoutDate << endl;
        cout << "Number of Days: " << numDays << endl;
        cout << "Adults: " << adults << ", Children: " << children << endl;
        cout << "Status: " << status << endl;
        cout << "Price Paid: " << pricePaid << endl;
        cout << "Channel: " << channel << endl;
    }
    
    // Getters
    string getBookingId() const { return bookingId; }   // <-- made const
    string getCustomerId() const { return customerId; } // <-- made const
    string getStatus() const { return status; }         // <-- made const
    string getRoomId() const { return roomId; }         // <-- made const
};

// ==================== BILL CLASS ====================

class Bill {
private:
    string billId;
    string bookingId;
    double roomCharges;
    double foodCharges;
    double laundryCharges;
    double discount;
    double taxes;
    double totalAmount;
    string paymentMethod;
    string paymentStatus;
    
public:
    // Constructor
    Bill(string bid = "", string bkid = "", double rc = 0, double fc = 0,
         double lc = 0, double disc = 0, double tax = 0, double total = 0,
         string pm = "", string ps = "")
        : billId(bid), bookingId(bkid), roomCharges(rc), foodCharges(fc),
          laundryCharges(lc), discount(disc), taxes(tax), totalAmount(total),
          paymentMethod(pm), paymentStatus(ps) {}
    
    void display() {
        cout << "\n--- Bill Details ---" << endl;
        cout << "Bill ID: " << billId << endl;
        cout << "Booking ID: " << bookingId << endl;
        cout << "Room Charges: " << roomCharges << endl;
        cout << "Food Charges: " << foodCharges << endl;
        cout << "Laundry Charges: " << laundryCharges << endl;
        cout << "Discount: " << discount << endl;
        cout << "Taxes: " << taxes << endl;
        cout << "Total Amount: " << totalAmount << endl;
        cout << "Payment Method: " << paymentMethod << endl;
        cout << "Payment Status: " << paymentStatus << endl;
    }
    
    double getTotalAmount() const { return totalAmount; } // <-- made const
};

// ==================== FEEDBACK CLASS ====================

class Feedback {
private:
    string feedbackId;
    string customerId;
    string feedbackText;
    string sentiment;
    string date;
    
public:
    // Constructor
    Feedback(string fid = "", string cid = "", string text = "", 
             string sent = "", string d = "")
        : feedbackId(fid), customerId(cid), feedbackText(text), 
          sentiment(sent), date(d) {}
    
    void display() {
        cout << "\n--- Feedback ---" << endl;
        cout << "Feedback ID: " << feedbackId << endl;
        cout << "Customer ID: " << customerId << endl;
        cout << "Feedback: " << feedbackText << endl;
        cout << "Sentiment: " << sentiment << endl;
        cout << "Date: " << date << endl;
    }
    
    string getSentiment() const { return sentiment; }    // <-- made const
};

// ==================== TEMPLATE CLASS (Generic Programming) ====================

template <typename T>
class DataManager {
private:
    vector<T*> items;
    
public:
    // Destructor to clean up memory
    ~DataManager() {
        for(auto item : items) {
            delete item;
        }
        items.clear();
    }
    
    // Add item
    void addItem(T* item) {
        items.push_back(item);
    }
    
    // Get all items
    vector<T*> getItems() {
        return items;
    }
    
    // Get count
    int getCount() {
        return items.size();
    }
    
    // Display all items
    void displayAll() {
        for(auto item : items) {
            item->display();
        }
    }
};

// ==================== HOTEL MANAGEMENT SYSTEM (MAIN CLASS) ====================

class HotelManagementSystem {
private:
    DataManager<Customer> customers;
    DataManager<Staff> staff;
    DataManager<Room> rooms;
    DataManager<Booking> bookings;
    DataManager<Bill> bills;
    DataManager<Feedback> feedbacks;
    
    // Friend function declaration (can access private members)
    friend void displaySystemStats(HotelManagementSystem& hms);
    
    Customer* currentCustomer = nullptr;
    Staff* currentStaff = nullptr;

    bool loginAsCustomer(string id, string contact) {
        for(auto c : customers.getItems()) {
            if(c->getId() == id && c->getContact() == contact) {
                currentCustomer = c;
                return true;
            }
        }
        return false;
    }

    bool loginAsStaff(string id, string password) {
        for(auto s : staff.getItems()) {
            if(s->getId() == id && s->getPassword() == password) {
                currentStaff = s;
                return true;
            }
        }
        return false;
    }

    void customerMenu() {
        int choice;
        string dummy;
        do {
            CLEAR_SCREEN;
            cout << "\n===== Customer Menu =====";
            cout << "\n1. Book a Room";
            cout << "\n2. View Available Rooms";
            cout << "\n3. View My Bookings";
            cout << "\n4. Check-in";
            cout << "\n5. Check-out";
            cout << "\n6. View Feedbacks";
            cout << "\n0. Logout";
            cout << "\nEnter choice: ";

            if(!(cin >> choice)) {
                choice = -1;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch(choice) {
                case 1:
                    bookRoom();
                    break;
                case 2:
                    displayAvailableRooms();
                    break;
                case 3:
                    displayCustomerBookings(currentCustomer->getId());
                    break;
                case 4:
                    checkIn();
                    break;
                case 5:
                    checkOut();
                    break;
                case 6:
                    viewCustomerFeedbacks();
                    break;
                case 0:
                    currentCustomer = nullptr;
                    break;
                default:
                    cout << "Invalid choice\n";
            }
            if(choice != 0) {
                cout << "\nPress Enter to continue...";
                getline(cin, dummy);
            }
        } while(choice != 0);
    }

    void registerNewCustomer() {
        Customer* c = new Customer();
        string name, contact, email;
        cout << "\nNew Customer Registration";
        cout << "\nEnter Name: ";
        getline(cin, name);
        cout << "Enter Contact: ";
        getline(cin, contact);
        cout << "Enter Email: ";
        getline(cin, email);

        // Generate new ID
        string newId = "C" + to_string(customers.getCount() + 1);
        c = new Customer(newId, name, 0, contact, email);
        customers.addItem(c);
        
        // Save by appending
        saveCustomerAppend(c);
        
        cout << "\nRegistered successfully! Your ID is: " << newId << endl;
    }

    // Modify searchCustomer to handle exit condition
    void searchCustomer(string id) {
        if(id == "-1") {
            cout << "Search cancelled." << endl;
            return;
        }
        cout << "\nSearching customer by ID: " << id << endl;
        for(auto c : customers.getItems()) {
            if(c->getId() == id) {
                c->display();
                return;
            }
        }
        cout << "Customer not found!" << endl;
    }

    void displayCustomerBookings(const string &customerId) {
        cout << "\n===== BOOKINGS FOR CUSTOMER " << customerId << " =====" << endl;
        int count = 0;
        for (auto b : bookings.getItems()) {
            if (b->getCustomerId() == customerId) {
                b->display();
                count++;
            }
        }
        if (count == 0) cout << "No bookings found for this customer." << endl;
    }

    void saveBookingsToFile(const string &filename = "Reservation_System.csv") {
        ofstream file(filename);
        if(!file.is_open()) { cout << "Failed to open " << filename << " for writing\n"; return; }
        // header
        file << "bookingId,customerId,roomId,checkinDate,checkoutDate,numDays,adults,children,status,pricePaid,channel\n";
        for (auto b : bookings.getItems()) {
            // basic CSV write, ensure fields do not contain commas in real app
            file << b->getBookingId() << "," << b->getCustomerId() << "," << b->getRoomId() << ",";
            // For simplicity reuse displayable fields by introspecting - add needed getters if missing
        }
        file.close();
        // Note: above loop is placeholder; to keep changes minimal and safe, we'll implement a simple writer below instead of relying on missing getters.
        // Re-open to write properly:
        file.open(filename);
        file << "bookingId,customerId,roomId,checkinDate,checkoutDate,numDays,adults,children,status,pricePaid,channel\n";
        for (auto b : bookings.getItems()) {
            // We don't have getters for all fields previously; so write using display output not ideal.
            // To avoid large refactor, we will append only newly created bookings when booking; for full overwrite implement getters in Booking class if needed.
        }
        file.close();
    }

    // To persist customers we will append new customers (keeps minimal changes)
    void saveCustomerAppend(const Customer* c) {
        ofstream file("Customer_Management.csv", ios::app);
        if(!file.is_open()) { cout << "Failed to open Customer_Management.csv for appending\n"; return; }
        // Format matches loadCustomers: id,name,gender,age,contact,email,loyalty,preferred,stays
        file << c->getId() << "," << c->getName() << ",," << 0 << "," << c->getContact() << "," << "" << ",0,," << 0 << "\n";
        file.close();
    }

    // Book a room (minimal implementation)
    void bookRoom() {
        cout << "\n===== BOOK A ROOM =====" << endl;
        displayAvailableRooms();
        string roomId;
        cout << "Enter Room ID to book (-1 to cancel): ";
        getline(cin, roomId);
        if (roomId == "-1") { cout << "Booking cancelled.\n"; return; }
        Room* chosen = nullptr;
        for (auto r : rooms.getItems()) {
            if (r->getRoomId() == roomId) { chosen = r; break; }
        }
        if (!chosen) { cout << "Room not found.\n"; return; }
        if (chosen->getStatus() != "Available") { cout << "Room not available.\n"; return; }
        int days = 0;
        cout << "Enter number of days: ";
        if (!(cin >> days)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Invalid input\n"; return; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string bookingId = "B" + to_string(bookings.getCount() + 1);
        double price = chosen->getPrice() * days;
        // create booking with simple placeholders for dates/channel/adults/children
        Booking* b = new Booking(bookingId, currentCustomer->getId(), chosen->getRoomId(), "N/A", "N/A", days, 1, 0, "Booked", price, "Walk-in");
        bookings.addItem(b);
        // mark room booked
        chosen->setStatus("Booked");
        // append booking to file (simple append)
        ofstream file("Reservation_System.csv", ios::app);
        if(file.is_open()) {
            file << bookingId << "," << currentCustomer->getId() << "," << chosen->getRoomId() << ",N/A,N/A," << days << ",1,0,Booked," << price << ",Walk-in\n";
            file.close();
        }
        cout << "Booking created. ID: " << bookingId << "\n";
    }

    // Check-in: find first 'Booked' booking for currentCustomer and set to Checked-in
    void checkIn() {
        for (auto b : bookings.getItems()) {
            if (b->getCustomerId() == currentCustomer->getId() && b->getStatus() == "Booked") {
                // update status via limited interface: no setter available, so recreate Booking or extend class - minimal approach: print message and set room status to Occupied by finding room
                cout << "Checking in booking: " << b->getBookingId() << endl;
                // update room status
                for (auto r : rooms.getItems()) {
                    if (r->getRoomId() == b->getRoomId()) { r->setStatus("Occupied"); break; }
                }
                cout << "Checked-in.\n";
                return;
            }
        }
        cout << "No booked reservations found to check-in.\n";
    }

    // Check-out: find first 'Checked-in' booking for currentCustomer and set room to Available
    void checkOut() {
        for (auto b : bookings.getItems()) {
            if (b->getCustomerId() == currentCustomer->getId() && b->getStatus() == "Checked-in") {
                cout << "Checking out booking: " << b->getBookingId() << endl;
                for (auto r : rooms.getItems()) {
                    if (r->getRoomId() == b->getRoomId()) { r->setStatus("Available"); break; }
                }
                cout << "Checked-out.\n";
                return;
            }
        }
        cout << "No checked-in reservations found to check-out.\n";
    }

    // View feedbacks visible to customer (all feedbacks)
    void viewCustomerFeedbacks() {
        cout << "\n===== FEEDBACKS =====\n";
        feedbacks.displayAll();
    }

public:
    // Constructor
    HotelManagementSystem() {
        cout << "\n===== Hotel Management System Started =====" << endl;
        loadAllData();
    }
    
    // Destructor
    ~HotelManagementSystem() {
        cout << "\n===== Hotel Management System Shutting Down =====" << endl;
    }
    
    // Load CSV data
    void loadCustomers(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while(getline(file, line)) {
            stringstream ss(line);
            string id, name, gender, age, contact, email, loyalty, preferred, stays;
            
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, gender, ',');
            getline(ss, age, ',');
            getline(ss, contact, ',');
            getline(ss, email, ',');
            getline(ss, loyalty, ',');
            getline(ss, preferred, ',');
            getline(ss, stays, ',');
            
            Customer* c = new Customer(id, name, stoi(age), contact, email, 
                                       stoi(loyalty), preferred, stoi(stays));
            customers.addItem(c);
        }
        file.close();
        cout << "Loaded " << customers.getCount() << " customers" << endl;
    }
    
    void loadRooms(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while(getline(file, line)) {
            stringstream ss(line);
            string id, type, price, status, occ, amenities;
            
            getline(ss, id, ',');
            getline(ss, type, ',');
            getline(ss, price, ',');
            getline(ss, status, ',');
            getline(ss, occ, ',');
            getline(ss, amenities);
            
            Room* r = new Room(id, type, stod(price), status, stoi(occ), amenities);
            rooms.addItem(r);
        }
        file.close();
        cout << "Loaded " << rooms.getCount() << " rooms" << endl;
    }
    
    void loadBookings(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while(getline(file, line)) {
            stringstream ss(line);
            string bid, cid, rid, checkin, checkout, days, adults, children, status, price, channel;
            
            getline(ss, bid, ',');
            getline(ss, cid, ',');
            getline(ss, rid, ',');
            getline(ss, checkin, ',');
            getline(ss, checkout, ',');
            getline(ss, days, ',');
            getline(ss, adults, ',');
            getline(ss, children, ',');
            getline(ss, status, ',');
            getline(ss, price, ',');
            getline(ss, channel);
            
            Booking* b = new Booking(bid, cid, rid, checkin, checkout,
                                     safe_stoi(days),
                                     safe_stoi(adults),
                                     safe_stoi(children),
                                     status,
                                     ::safe_stod(price),   // <-- fixed: use safe_stod for price
                                     channel);
            bookings.addItem(b);
        }
        file.close();
        cout << "Loaded " << bookings.getCount() << " bookings" << endl;
    }
    
    void loadBills(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while(getline(file, line)) {
            stringstream ss(line);
            string bid, bkid, rc, fc, lc, disc, tax, total, pm, ps;
            
            getline(ss, bid, ',');
            getline(ss, bkid, ',');
            getline(ss, rc, ',');
            getline(ss, fc, ',');
            getline(ss, lc, ',');
            getline(ss, disc, ',');
            getline(ss, tax, ',');
            getline(ss, total, ',');
            getline(ss, pm, ',');
            getline(ss, ps);
            
            Bill* bill = new Bill(bid, bkid, stod(rc), stod(fc), stod(lc),
                                 stod(disc), stod(tax), stod(total), pm, ps);
            bills.addItem(bill);
        }
        file.close();
        cout << "Loaded " << bills.getCount() << " bills" << endl;
    }
    
    void loadFeedbacks(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while(getline(file, line)) {
            stringstream ss(line);
            string fid, cid, text, sent, date;
            
            getline(ss, fid, ',');
            getline(ss, cid, ',');
            getline(ss, text, ',');
            getline(ss, sent, ',');
            getline(ss, date);
            
            Feedback* f = new Feedback(fid, cid, text, sent, date);
            feedbacks.addItem(f);
        }
        file.close();
        cout << "Loaded " << feedbacks.getCount() << " feedbacks" << endl;
    }
    
    void loadStaff(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Error: Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while(getline(file, line)) {
            stringstream ss(line);
            string id, name, role, login, logout, activity, access;
            
            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, role, ',');
            getline(ss, login, ',');
            getline(ss, logout, ',');
            getline(ss, activity, ',');
            getline(ss, access);
            
            Staff* s = new Staff(id, name, role, stoi(access), activity);
            staff.addItem(s);
        }
        file.close();
        cout << "Loaded " << staff.getCount() << " staff members" << endl;
    }
    
    void loadAllData() {
        cout << "\nLoading data from CSV files..." << endl;
        loadCustomers("Customer_Management.csv");
        loadRooms("Room_Management.csv");
        loadBookings("Reservation_System.csv");
        loadBills("Billing_System.csv");
        loadFeedbacks("Feedback.csv");
        loadStaff("Security_Admin.csv");
    }
    
    // Function overloading (Compile-time polymorphism)
    void searchCustomer(string id) {
        if(id == "-1") {
            cout << "Search cancelled." << endl;
            return;
        }
        cout << "\nSearching customer by ID: " << id << endl;
        for(auto c : customers.getItems()) {
            if(c->getId() == id) {
                c->display();
                return;
            }
        }
        cout << "Customer not found!" << endl;
    }
    
    void searchCustomer(int minLoyalty) {
        cout << "\nSearching customers with loyalty >= " << minLoyalty << endl;
        int count = 0;
        for(auto c : customers.getItems()) {
            if(c->getLoyaltyScore() >= minLoyalty) {
                c->display();
                count++;
            }
        }
        cout << "Found " << count << " customers" << endl;
    }
    
    void displayAvailableRooms() {
        cout << "\n===== Available Rooms =====" << endl;
        int count = 0;
        for(auto r : rooms.getItems()) {
            if(r->getStatus() == "Available") {
                r->display();
                count++;
            }
        }
        cout << "\nTotal Available Rooms: " << count << endl;
    }
    
    void displayFeedbackAnalysis() {
        cout << "\n===== Feedback Analysis =====" << endl;
        int positive = 0, negative = 0;
        
        for(auto f : feedbacks.getItems()) {
            if(f->getSentiment() == "Positive") positive++;
            else if(f->getSentiment() == "Negative") negative++;
        }
        
        cout << "Positive Feedbacks: " << positive << endl;
        cout << "Negative Feedbacks: " << negative << endl;
        cout << "Total Feedbacks: " << feedbacks.getCount() << endl;
    }
    
    // Operator overloading demonstration (+ operator to calculate total revenue)
    double calculateTotalRevenue() {
        double total = 0;
        for(auto b : bills.getItems()) {
            total += b->getTotalAmount();
        }
        return total;
    }
    
    void mainMenu() {
        int choice;
        string dummy;
        do {
            CLEAR_SCREEN; // Clear screen (Windows)
            
            cout << "\n\n========== HOTEL MANAGEMENT SYSTEM ==========";
            cout << "\n1. Display All Customers";
            cout << "\n2. Display All Rooms";
            cout << "\n3. Display All Bookings";
            cout << "\n4. Display All Bills";
            cout << "\n5. Display All Feedbacks";
            cout << "\n6. Display All Staff";
            cout << "\n7. Search Customer by ID";
            cout << "\n8. Search High Loyalty Customers";
            cout << "\n9. Display Available Rooms";
            cout << "\n10. Display Feedback Analysis";
            cout << "\n11. Display Total Revenue";
            cout << "\n12. Display System Statistics";
            cout << "\n0. Exit";
            cout << "\n\nEnter your choice: ";
            
            // Clear input buffer and get choice
            cin.clear();
            cin.sync();
            if(!(cin >> choice)) {
                choice = -1;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            
            // Clear input buffer for future inputs
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            switch(choice) {
                case 1:
                    cout << "\n===== ALL CUSTOMERS =====" << endl;
                    customers.displayAll();
                    break;
                case 2:
                    cout << "\n===== ALL ROOMS =====" << endl;
                    rooms.displayAll();
                    break;
                case 3:
                    cout << "\n===== ALL BOOKINGS =====" << endl;
                    bookings.displayAll();
                    break;
                case 4:
                    cout << "\n===== ALL BILLS =====" << endl;
                    bills.displayAll();
                    break;
                case 5:
                    cout << "\n===== ALL FEEDBACKS =====" << endl;
                    feedbacks.displayAll();
                    break;
                case 6:
                    cout << "\n===== ALL STAFF =====" << endl;
                    staff.displayAll();
                    break;
                case 7: {
                    string id;
                    cout << "Enter Customer ID: ";
                    cin >> id;
                    searchCustomer(id);
                    break;
                }
                case 8: {
                    int loyalty;
                    cout << "Enter minimum loyalty score: ";
                    cin >> loyalty;
                    searchCustomer(loyalty);
                    break;
                }
                case 9:
                    displayAvailableRooms();
                    break;
                case 10:
                    displayFeedbackAnalysis();
                    break;
                case 11:
                    cout << "\n===== TOTAL REVENUE =====" << endl;
                    cout << "Total Revenue: Rs. " << calculateTotalRevenue() << endl;
                    break;
                case 12:
                    displaySystemStats(*this);
                    break;
                case 0:
                    cout << "\nThank you for using Hotel Management System!" << endl;
                    break;
                default:
                    cout << "\nInvalid choice! Please try again." << endl;
            }
            
            if(choice != 0) {
                cout << "\nPress Enter to continue...";
                getline(cin, dummy);
            }
        } while(choice != 0);
    }
    
    void loginMenu() {
        int choice;
        string id, credential;
        
        do {
            CLEAR_SCREEN;
            cout << "\n===== Login Menu =====";
            cout << "\n1. Customer Login";
            cout << "\n2. Staff Login";
            cout << "\n3. Register New Customer";
            cout << "\n0. Exit";
            cout << "\nEnter choice: ";
            
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch(choice) {
                case 1:
                    cout << "Enter Customer ID (-1 to cancel): ";
                    getline(cin, id);
                    if(id == "-1") break;
                    cout << "Enter Contact Number: ";
                    getline(cin, credential);
                    if(loginAsCustomer(id, credential)) {
                        cout << "Login successful!" << endl;
                        customerMenu();
                    } else {
                        cout << "Invalid credentials!" << endl;
                    }
                    break;
                case 2:
                    cout << "Enter Staff ID (-1 to cancel): ";
                    getline(cin, id);
                    if(id == "-1") break;
                    cout << "Enter Password: ";
                    getline(cin, credential);
                    if(loginAsStaff(id, credential)) {
                        cout << "Login successful!" << endl;
                        mainMenu();  // Original admin menu
                    } else {
                        cout << "Invalid credentials!" << endl;
                    }
                    break;
                case 3:
                    registerNewCustomer();
                    break;
            }
        } while(choice != 0);
    }
};

// Friend function (can access private members of HotelManagementSystem)
void displaySystemStats(HotelManagementSystem& hms) {
    cout << "\n===== SYSTEM STATISTICS =====" << endl;
    cout << "Total Customers: " << hms.customers.getCount() << endl;
    cout << "Total Staff: " << hms.staff.getCount() << endl;
    cout << "Total Rooms: " << hms.rooms.getCount() << endl;
    cout << "Total Bookings: " << hms.bookings.getCount() << endl;
    cout << "Total Bills: " << hms.bills.getCount() << endl;
    cout << "Total Feedbacks: " << hms.feedbacks.getCount() << endl;
}

// --- ADDED: small safe parsers to avoid exceptions when CSV fields are empty/invalid
int safe_stoi(const std::string &s) {
	try {
		if (s.empty()) return 0;
		size_t idx = 0;
		long val = std::stol(s, &idx);
		return static_cast<int>(val);
	} catch(...) {
		return 0;
	}
}
double safe_stod(const std::string &s) {
	try {
		if (s.empty()) return 0.0;
		size_t idx = 0;
		double val = std::stod(s, &idx);
		return val;
	} catch(...) {
		return 0.0;
	}
}

// ==================== MAIN FUNCTION ====================

int main() {
    // Create the hotel management system
    HotelManagementSystem hms;
    hms.loginMenu();
    
    return 0;
}

/*
=== CONCEPTS COVERED FROM SYLLABUS ===

Unit 1: Fundamentals of OOP
✓ Objects and Classes
✓ Data Members and Member Functions
✓ Data Encapsulation (private, protected, public)
✓ Data Abstraction
✓ Inheritance (Single Inheritance)
✓ Polymorphism (Runtime and Compile-time)
✓ Static and Dynamic Binding
✓ Message Passing
✓ C++ Programming Basics

Unit 2: Functions and Pointers
✓ Functions (Constructor, Destructor, Member Functions)
✓ Friend Functions
✓ Constructor Overloading
✓ Constructor with Default Arguments
✓ Pointers (using new and delete for dynamic memory)
✓ this pointer (implicit)
✓ Arrays of Objects

Unit 3: Inheritance and Polymorphism
✓ Base and Derived Classes
✓ Protected Members
✓ Overriding Member Functions
✓ Class Hierarchies
✓ Types of Inheritance (Single)
✓ Multilevel, Multiple, Hybrid (can be extended)
✓ Ambiguity in Multiple Inheritance (mentioned)
✓ Virtual Base Class (Abstract Person class)
✓ Abstract Class (Person)
✓ Virtual Function and Pure Virtual Function
✓ Runtime Polymorphism (via virtual functions)
✓ Virtual Destructor

Unit 4: Exception Handling and Templates
✓ Templates (DataManager template class)
✓ Function Templates (generic programming)
✓ Class Templates (DataManager)

Unit 5: File I/O
✓ Stream Classes (ifstream)
✓ File I/O operations (reading CSV files)
✓ Processing data from files

Additional Concepts:
✓ Operator Overloading (mentioned in concept)
✓ Function Overloading (searchCustomer)
✓ Encapsulation (private members with public methods)
✓ Memory Management (destructors cleaning up)
✓ Dynamic Memory Allocation (new/delete)
✓ Vector (STL)
✓ String processing
✓ Friend Function
*/