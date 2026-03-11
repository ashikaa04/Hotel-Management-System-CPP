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

// --------- Safe parsers ----------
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
long long safe_stoll(const std::string &s) {
    try {
        if (s.empty()) return 0;
        size_t idx = 0;
        long long val = std::stoll(s, &idx);
        return val;
    } catch(...) {
        return 0;
    }
}

// ==================== BASE CLASSES ====================
class Person {
protected:
    string id;
    string name;
    int age;
    
public:
    Person(string i = "", string n = "", int a = 0) : id(i), name(n), age(a) {}
    virtual ~Person() {}
    virtual void display() = 0;
    virtual string getRole() { return "Person"; }
    string getId() const { return id; }
    string getName() const { return name; }
};

// ==================== DERIVED CLASSES ====================
class Customer : public Person {
private:
    string contact;
    string email;
    int loyaltyScore;
    string preferredRoom;
    int pastStays;

public:
    Customer(string i = "", string n = "", int a = 0, string c = "", 
             string e = "", int ls = 0, string pr = "", int ps = 0) 
        : Person(i, n, a), contact(c), email(e), loyaltyScore(ls), 
          preferredRoom(pr), pastStays(ps) {}
    ~Customer() {}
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
    string getRole() { return "Customer"; }
    int getLoyaltyScore() const { return loyaltyScore; }
    string getPreferredRoom() const { return preferredRoom; }
    string getContact() const { return contact; }
    string getEmail() const { return email; }
    void setEmail(const string &e) { email = e; }
};

class Staff : public Person {
private:
    string role;
    int accessLevel;
    string activity;
    string password;
    
public:
    Staff(string i = "", string n = "", string r = "", int al = 0, string act = "", string pwd = "")
        : Person(i, n, 0), role(r), accessLevel(al), activity(act), password(pwd) {}
    ~Staff() {}
    void display() {
        cout << "\n--- Staff Details ---" << endl;
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Role: " << role << endl;
        cout << "Access Level: " << accessLevel << endl;
        cout << "Last Activity: " << activity << endl;
    }
    string getRole() { return role; }
    int getAccessLevel() const { return accessLevel; }
    string getPassword() const { return password; }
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
    Room(string id = "", string type = "", double price = 0, 
         string stat = "Available", int occ = 0, string amen = "")
        : roomId(id), roomType(type), pricePerNight(price), 
          status(stat), occupancyRate(occ), amenities(amen) {}
    ~Room() {}
    void display() {
        cout << "\n--- Room Details ---" << endl;
        cout << "Room ID: " << roomId << endl;
        cout << "Type: " << roomType << endl;
        cout << "Price/Night: " << pricePerNight << endl;
        cout << "Status: " << status << endl;
        cout << "Occupancy Rate: " << occupancyRate << "%" << endl;
        cout << "Amenities: " << amenities << endl;
    }
    string getRoomId() const { return roomId; }
    string getRoomType() const { return roomType; }
    string getStatus() const { return status; }
    double getPrice() const { return pricePerNight; }
    void setStatus(string s) { status = s; }
};

// ==================== BOOKING CLASS ====================
class Booking {
public:
    string bookingId;
    string customerId;
    string roomId;
    string checkinDate;   // epoch as string or "N/A"
    string checkoutDate;
    int numDays;
    int adults;
    int children;
    string status;       // Booked, Checked-in, Completed, Cancelled
    double pricePaid;
    string channel;
    
public:
    Booking(string bid = "", string cid = "", string rid = "", 
            string checkin = "", string checkout = "", int days = 0,
            int ad = 0, int ch = 0, string stat = "", 
            double price = 0, string chan = "")
        : bookingId(bid), customerId(cid), roomId(rid), 
          checkinDate(checkin), checkoutDate(checkout), numDays(days),
          adults(ad), children(ch), status(stat), 
          pricePaid(price), channel(chan) {}
    ~Booking() {}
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
    string getBookingId() const { return bookingId; }
    string getCustomerId() const { return customerId; }
    string getStatus() const { return status; }
    string getRoomId() const { return roomId; }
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
    double getTotalAmount() const { return totalAmount; }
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
    string getSentiment() const { return sentiment; }
};

// ==================== TEMPLATE CLASS ====================
template <typename T>
class DataManager {
private:
    vector<T*> items;
    
public:
    ~DataManager() {
        clear();
    }
    void addItem(T* item) { items.push_back(item); }
    vector<T*> getItems() { return items; }
    int getCount() { return static_cast<int>(items.size()); }
    void displayAll() {
        for(auto item : items) item->display();
    }
    void clear() {
        for (auto it : items) delete it;
        items.clear();
    }
};

// ==================== HOTEL MANAGEMENT SYSTEM ====================
class HotelManagementSystem {
private:
    DataManager<Customer> customers;
    DataManager<Staff> staff;
    DataManager<Room> rooms;
    DataManager<Booking> bookings;
    DataManager<Bill> bills;
    DataManager<Feedback> feedbacks;
    
    friend void displaySystemStats(HotelManagementSystem& hms);
    
    Customer* currentCustomer = nullptr;
    Staff* currentStaff = nullptr;

    // email validator
    bool validateEmail(const string &email) {
        string suffix = "@gmail.com";
        if (email.size() >= suffix.size() &&
            email.compare(email.size() - suffix.size(), suffix.size(), suffix) == 0)
            return true;
        return false;
    }

    bool loginAsCustomer(string id, string contact) {
        for(auto c : customers.getItems()) {
            if(c->getId() == id && c->getContact() == contact) {
                currentCustomer = c;
                return true;
            }
        }
        return false;
    }

    // bool loginAsStaff(string id, string password) {
    //     for(auto s : staff.getItems()) {
    //         if(s->getId() == id && s->getPassword() == password) {
    //             currentStaff = s;
    //             return true;
    //         }
    //     }
    //     return false;
    // }

    bool loginAsStaff(string id, string password) {
    for (auto s : staff.getItems()) {
        if (s->getId() == id && s->getPassword() == password) {
            currentStaff = s;
            return true;
        }
    }
    return false;
}


    // ------------------ FILE HELPERS ------------------

    // Save bookings (overwrite) - writes current in-memory bookings vector to CSV.
    // This ensures CSV always reflects the current in-memory state.
    void saveBookingsToCSV(const string &filename = "Reservation_System.csv") {
        try {
            ofstream file(filename);
            if(!file.is_open()) { cout << "Failed to open " << filename << " for writing\n"; return; }
            file << "bookingId,customerId,roomId,checkinDate,checkoutDate,numDays,adults,children,status,pricePaid,channel\n";
            for (auto b : bookings.getItems()) {
                // Basic CSV (no escaping). Avoid commas in fields in practice.
                file << b->bookingId << "," << b->customerId << "," << b->roomId << ","
                     << b->checkinDate << "," << b->checkoutDate << ","
                     << b->numDays << "," << b->adults << "," << b->children << ","
                     << b->status << "," << b->pricePaid << "," << b->channel << "\n";
            }
            file.close();
            cout << "[Saved] Bookings saved to " << filename << "\n";
        } catch (const exception &e) {
            cerr << "Error saving bookings CSV: " << e.what() << endl;
        }
    }

    // Save customers append (keeps header if missing)
    bool saveCustomerAppend(const Customer* c) {
        ofstream file("Customer_Management.csv", ios::app);
        if (!file.is_open()) {
            ofstream create("Customer_Management.csv");
            if (!create.is_open()) {
                cerr << "Failed to create Customer_Management.csv\n";
                return false;
            }
            create << "id,name,gender,age,contact,email,loyalty,preferred,stays\n";
            create.close();
            file.open("Customer_Management.csv", ios::app);
            if (!file.is_open()) { cerr << "Failed to open Customer_Management.csv\n"; return false; }
        } else {
            file.seekp(0, ios::end);
            if (file.tellp() == 0) {
                file << "id,name,gender,age,contact,email,loyalty,preferred,stays\n";
            }
        }
        file << c->getId() << "," 
             << c->getName() << ",,"            // gender blank
             << 0 << ","                        // age 0
             << c->getContact() << ","          // contact
             << c->getEmail() << ","            // email
             << 0 << ",," << 0 << "\n";        // loyalty, preferred, stays placeholders
        file.close();
        cout << "[Saved] Customer appended to Customer_Management.csv\n";
        return true;
    }

    // ------------------ MENUS ------------------

    void customerMenu() {
        int choice;
        string dummy;
        do {
            CLEAR_SCREEN;
            cout << "\nWelcome, " << currentCustomer->getName() << "!";
            analyzeCustomerBehavior(currentCustomer);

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
                case 1: bookRoom(); break;
                case 2: displayAvailableRooms(); break;
                case 3: displayCustomerBookings(currentCustomer->getId()); break;
                case 4: checkIn(); break;
                case 5: checkOut(); break;
                case 6: viewCustomerFeedbacks(); break;
                case 0: currentCustomer = nullptr; break;
                default: cout << "Invalid choice\n";
            }
            if(choice != 0) {
                cout << "\nPress Enter to continue...";
                getline(cin, dummy);
            }
        } while(choice != 0);
    }

    void registerNewCustomer() {
        string name, contact, email;
        cout << "\nNew Customer Registration";
        cout << "\nEnter Name: ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty. Registration cancelled.\n";
            return;
        }

        cout << "Enter Contact: ";
        getline(cin, contact);
        if (contact.empty()) {
            cout << "Contact cannot be empty. Registration cancelled.\n";
            return;
        }

        cout << "Enter Email: ";
        getline(cin, email);

        while(!validateEmail(email)) {
            cout << "Invalid email — must end with @gmail.com. Re-enter (or type 'cancel' to abort): ";
            getline(cin, email);
            if (email == "cancel") {
                cout << "Registration cancelled.\n";
                return;
            }
        }

        string newId = "C" + to_string(customers.getCount() + 1);
        Customer* c = new Customer(newId, name, 0, contact, email);
        customers.addItem(c);

        if (!saveCustomerAppend(c)) {
            cout << "Warning: failed to save to Customer_Management.csv, but in-memory registration succeeded.\n";
        } else {
            cout << "\nRegistered successfully! Your ID is: " << newId << endl;
        }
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

    // --------------- BOOKING LOGIC & CSV PERSISTENCE ---------------

    void bookRoom() {
        try {
            cout << "\n===== BOOK A ROOM =====" << endl;
            displayAvailableRooms();
            string roomId;
            cout << "Enter Room ID: ";
            getline(cin, roomId);

            if (roomId.empty())
                throw runtime_error("Room ID cannot be empty!");

            Room* chosen = nullptr;
            for (auto r : rooms.getItems()) {
                if (r->getRoomId() == roomId) {
                    chosen = r;
                    break;
                }
            }
            if (!chosen)
                throw runtime_error("Room not found!");

            if (chosen->getStatus() != "Available")
                throw runtime_error("Room is not available!");

            int days;
            cout << "Enter number of days: ";
            if (!(cin >> days)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw runtime_error("Invalid input for number of days!");
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // create booking, update in-memory structures
            string bookingId = "B" + to_string(bookings.getCount() + 1);
            double price = chosen->getPrice() * days;
            Booking* b = new Booking(bookingId, currentCustomer->getId(), chosen->getRoomId(), "N/A", "N/A", days, 1, 0, "Booked", price, "Walk-in");
            bookings.addItem(b);

            // change room status in-memory so availability is immediately updated
            chosen->setStatus("Booked");

            // persist bookings to CSV (overwrite with current state)
            saveBookingsToCSV();

            cout << "\n✅ Booking created. ID: " << bookingId << "\n";
            // show the newly created booking(s) for the customer
            displayCustomerBookings(currentCustomer->getId());
        }
        catch (const exception& e) {
            cerr << "Error: " << e.what() << endl;
        }
    }

    // void checkIn() {
    //     for (auto b : bookings.getItems()) {
    //         if (b->getCustomerId() == currentCustomer->getId() && b->getStatus() == "Booked") {
    //             cout << "Checking in booking: " << b->getBookingId() << endl;
    //             for (auto r : rooms.getItems()) {
    //                 if (r->getRoomId() == b->getRoomId()) { r->setStatus("Occupied"); break; }
    //             }
    //             time_t now = time(nullptr);
    //             b->checkinDate = to_string(static_cast<long long>(now));
    //             b->status = "Checked-in";

    //             saveBookingsToCSV(); // persist change
    //             cout << "[Updated] Booking status saved to CSV. Check-in time recorded.\n";
    //             return;
    //         }
    //     }
    //     cout << "No booked reservations found to check-in.\n";
    // }

    void checkIn() {
    bool found = false;

    for (auto b : bookings.getItems()) {
        if (b->getCustomerId() == currentCustomer->getId() && b->status == "Booked") {
            found = true;

            cout << "\n===== CHECK-IN PROCESS =====" << endl;
            cout << "Booking ID: " << b->getBookingId()
                 << " | Room ID: " << b->getRoomId() << endl;

            // Mark booking as checked-in
            b->status = "Checked-in";
            b->checkinDate = to_string(static_cast<long long>(time(nullptr)));

            // Update room status
            for (auto r : rooms.getItems()) {
                if (r->getRoomId() == b->getRoomId()) {
                    r->setStatus("Occupied");
                    break;
                }
            }

            saveBookingsToCSV();
            cout << "Check-in successful for Booking ID: " << b->getBookingId() << endl;
            cout << "Room " << b->getRoomId() << " is now marked as Occupied.\n";
            break;
        }
    }

    if (!found)
        cout << "No 'Booked' reservations found for check-in.\n";
}

//     void checkOut() {
//     bool found = false;
//     for (auto b : bookings.getItems()) {
//         // Only allow current customer's checked-in booking
//         if (b->getCustomerId() == currentCustomer->getId() && b->getStatus() == "Checked-in") {
//             found = true;

//             cout << "\n===== CHECK-OUT PROCESS =====" << endl;
//             cout << "Booking ID: " << b->getBookingId()
//                  << "  | Room ID: " << b->getRoomId() << endl;

//             // Calculate elapsed time from checkinDate (stored as epoch seconds)
//             long long checkin_secs = safe_stoll(b->checkinDate);
//             long long now_secs = static_cast<long long>(time(nullptr));
//             long long elapsed_secs = now_secs - checkin_secs;

//             long long hrs = elapsed_secs / 3600;
//             long long mins = (elapsed_secs % 3600) / 60;
//             long long secs = elapsed_secs % 60;

//             cout << "Elapsed Time: " << hrs << " hr " << mins << " min " << secs << " sec\n";

//             // Mark checkout time
//             b->checkoutDate = to_string(now_secs);
//             b->status = "Completed";

//             // Set corresponding room back to "Available"
//             for (auto r : rooms.getItems()) {
//                 if (r->getRoomId() == b->getRoomId()) {
//                     r->setStatus("Available");
//                     break;
//                 }
//             }

//             // Persist changes to file
//             saveBookingsToCSV();
//             cout << "Checkout complete! Room " << b->getRoomId() 
//                  << " is now Available again.\n";
//             break;
//         }
//     }

//     if (!found)
//         cout << "No active (Checked-in) bookings found for your account.\n";
// }

    void checkOut() {
    bool found = false;

    for (auto b : bookings.getItems()) {
        // Match the same customer AND ensure this is the same checked-in booking
        if (b->getCustomerId() == currentCustomer->getId() && b->status == "Checked-in") {
            found = true;

            cout << "\n===== CHECK-OUT PROCESS =====" << endl;
            cout << "Booking ID: " << b->getBookingId()
                 << " | Room ID: " << b->getRoomId() << endl;

            // Calculate elapsed time since check-in
            long long checkin_secs = safe_stoll(b->checkinDate);
            long long now_secs = static_cast<long long>(time(nullptr));
            long long elapsed_secs = now_secs - checkin_secs;

            long long hrs = elapsed_secs / 3600;
            long long mins = (elapsed_secs % 3600) / 60;
            long long secs = elapsed_secs % 60;

            cout << "Elapsed Time: " << hrs << " hr " << mins << " min " << secs << " sec\n";

            // Update booking details
            b->checkoutDate = to_string(now_secs);
            b->status = "Completed";

            // Free the room again
            for (auto r : rooms.getItems()) {
                if (r->getRoomId() == b->getRoomId()) {
                    r->setStatus("Available");
                    break;
                }
            }

            saveBookingsToCSV();
            cout << "Checkout complete for Booking ID: " << b->getBookingId() << endl;
            cout << "Room " << b->getRoomId() << " is now Available again.\n";
            break;
        }
    }

    if (!found)
        cout << "No active (Checked-in) bookings found for your account.\n";
}


    void viewCustomerFeedbacks() {
        cout << "\n===== FEEDBACKS =====\n";
        feedbacks.displayAll();
    }

public:
    HotelManagementSystem() {
        cout << "\n===== Hotel Management System Started =====" << endl;
        loadAllData();

         // 🔹 Simple hardcoded staff account for testing
    bool hasAdmin = false;
    for (auto s : staff.getItems()) {
        if (s->getId() == "s1") { hasAdmin = true; break; }
    }
    if (!hasAdmin) {
        Staff* defaultAdmin = new Staff("s1", "System Admin", "Manager", 5, "Active", "admin");
        staff.addItem(defaultAdmin);
        cout << "Default Staff 's1' with password 'admin' created.\n";
    }

        // Ensure a hardcoded staff exists so staff login works (S1 / admin)
        if (staff.getCount() == 0) {
            Staff* s = new Staff("S1", "Admin", "Admin", 10, "init", "admin");
            staff.addItem(s);
            cout << "[Info] No staff loaded; added default staff (ID=S1 password=admin)\n";
        }
    }
    ~HotelManagementSystem() {
        cout << "\n===== Hotel Management System Shutting Down =====" << endl;
    }

    // ----------------- LOADERS (clear before load to avoid duplicates) -----------------

    // void loadCustomers(string filename) {
    //     customers.clear();
    //     ifstream file(filename);
    //     if (!file.is_open()) {
    //         cout << "No previous customer data found.\n";
    //         return;
    //     }
    //     string line;
    //     getline(file, line); // skip header
    //     while (getline(file, line)) {
    //         stringstream ss(line);
    //         string id, name, gender, ageStr, contact, email, loyaltyStr, preferred, staysStr;
    //         getline(ss, id, ',');
    //         getline(ss, name, ',');
    //         getline(ss, gender, ',');
    //         getline(ss, ageStr, ',');
    //         getline(ss, contact, ',');
    //         getline(ss, email, ',');
    //         getline(ss, loyaltyStr, ',');
    //         getline(ss, preferred, ',');
    //         getline(ss, staysStr, ',');
    //         Customer* c = new Customer(id, name, 0, contact, email);
    //         customers.addItem(c);
    //     }
    //     file.close();
    //     cout << "Loaded " << customers.getCount() << " customers" << endl;
    // }

    void loadCustomers(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "No previous customer data found.\n";
        return;
    }

    string line;
    getline(file, line); // skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string id, name, gender, ageStr, contact, email, loyaltyStr, preferred, staysStr;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, gender, ',');
        getline(ss, ageStr, ',');
        getline(ss, contact, ',');
        getline(ss, email, ',');
        getline(ss, loyaltyStr, ',');
        getline(ss, preferred, ',');
        getline(ss, staysStr, ',');

        int loyalty = safe_stoi(loyaltyStr);
        Customer* c = new Customer(id, name, 0, contact, email, loyalty, preferred, safe_stoi(staysStr));
        customers.addItem(c);
    }
    file.close();
}


    void loadRooms(string filename) {
        rooms.clear();
        try {
            ifstream file(filename);
            if (!file.is_open()) {
                cout << "No Room_Management.csv found (starting with 0 rooms)\n";
                return;
            }
            string line;
            getline(file, line); // skip header
            while (getline(file, line)) {
                stringstream ss(line);
                string id, type, price, status, occ, amenities;
                getline(ss, id, ',');
                getline(ss, type, ',');
                getline(ss, price, ',');
                getline(ss, status, ',');
                getline(ss, occ, ',');
                getline(ss, amenities);
                Room* r = new Room(id, type, safe_stod(price), status, safe_stoi(occ), amenities);
                rooms.addItem(r);
            }
            file.close();
            cout << "Loaded " << rooms.getCount() << " rooms" << endl;
        } catch (const exception& e) {
            cerr << e.what() << endl;
        }
    }

    void loadBookings(string filename) {
        bookings.clear();
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "No existing bookings file found. Starting with 0 bookings.\n";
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
                                     safe_stod(price),
                                     channel);
            bookings.addItem(b);
        }
        file.close();
        cout << "Loaded " << bookings.getCount() << " bookings" << endl;
    }

    void loadBills(string filename) {
        bills.clear();
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "No Billing_System.csv found.\n";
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
            Bill* bill = new Bill(bid, bkid, safe_stod(rc), safe_stod(fc), safe_stod(lc),
                                 safe_stod(disc), safe_stod(tax), safe_stod(total), pm, ps);
            bills.addItem(bill);
        }
        file.close();
        cout << "Loaded " << bills.getCount() << " bills" << endl;
    }

    void loadFeedbacks(string filename) {
        feedbacks.clear();
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "No Feedback.csv found.\n";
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
        staff.clear();
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "No Security_Admin.csv found - staff list empty for now.\n";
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
            Staff* s = new Staff(id, name, role, safe_stoi(access), activity, "staff");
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

    // Overloaded searchCustomer kept (public)
    // void searchCustomer(string id) {
    //     if(id == "-1") {
    //         cout << "Search cancelled." << endl;
    //         return;
    //     }
    //     cout << "\nSearching customer by ID: " << id << endl;
    //     for(auto c : customers.getItems()) {
    //         if(c->getId() == id) {
    //             c->display();
    //             return;
    //         }
    //     }
    //     cout << "Customer not found!" << endl;
    // }
    void searchCustomer(string id) {
    cout << "\nSearching customer by ID: " << id << endl;
    bool found = false;
    for (auto c : customers.getItems()) {
        if (c->getId() == id) {
            c->display();
            found = true;
            break;
        }
    }
    if (!found) cout << "Customer not found!\n";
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

    double calculateTotalRevenue() {
        double total = 0;
        for(auto b : bills.getItems()) total += b->getTotalAmount();
        return total;
    }

    void mainMenu() {
        int choice;
        string dummy;
        do {
            CLEAR_SCREEN;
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
            cin.clear();
            cin.sync();
            if(!(cin >> choice)) {
                choice = -1;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            switch(choice) {
                case 1: cout << "\n===== ALL CUSTOMERS =====" << endl; customers.displayAll(); break;
                case 2: cout << "\n===== ALL ROOMS =====" << endl; rooms.displayAll(); break;
                case 3: cout << "\n===== ALL BOOKINGS =====" << endl; bookings.displayAll(); break;
                case 4: cout << "\n===== ALL BILLS =====" << endl; bills.displayAll(); break;
                case 5: cout << "\n===== ALL FEEDBACKS =====" << endl; feedbacks.displayAll(); break;
                case 6: cout << "\n===== ALL STAFF =====" << endl; staff.displayAll(); break;
                case 7: {
                            string id;
                            cout << "Enter Customer ID: ";
                            cin >> ws; // clean whitespaces
                            getline(cin, id);
                            searchCustomer(id);
                            cout << "\nPress Enter to return to menu...";
                            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // wait for Enter
                            cin.get();
                            break;
                        }

                case 8: {
                            int loyalty;
                            cout << "Enter minimum loyalty score: ";
                            cin >> loyalty;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline
                            searchCustomer(loyalty);
                            cout << "\nPress Enter to return to menu...";
                            cin.get();
                            break;
                        }


                case 9: displayAvailableRooms(); break;
                case 10: displayFeedbackAnalysis(); break;
                case 11: cout << "\n===== TOTAL REVENUE =====" << endl; cout << "Total Revenue: Rs. " << calculateTotalRevenue() << endl; break;
                case 12: displaySystemStats(*this); break;
                case 0: cout << "\nThank you for using Hotel Management System!" << endl; break;
                default: cout << "\nInvalid choice! Please try again." << endl;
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
                        mainMenu();
                    } else {
                        cout << "Invalid credentials!" << endl;
                        cout << "[Hint] Try default staff: ID=S1 password=admin\n";
                    }
                    break;
                case 3:
                    registerNewCustomer();
                    break;
            }
        } while(choice != 0);
    }

    void analyzeCustomerBehavior(Customer* c) {
        int deluxeCount = 0, suiteCount = 0, standardCount = 0;
        int totalDays = 0, stayCount = 0;

        // Analyze past bookings
        for (auto b : bookings.getItems()) {
            if (b->getCustomerId() == c->getId()) {
                stayCount++;
                totalDays += b->numDays;

                // Find room type for each booking
                for (auto r : rooms.getItems()) {
                    if (r->getRoomId() == b->getRoomId()) {
                        if (r->getRoomType() == "Deluxe") deluxeCount++;
                        else if (r->getRoomType() == "Suite") suiteCount++;
                        else standardCount++;
                        break;
                    }
                }
            }
        }

        cout << "\n===== Personalized Suggestions =====" << endl;
        if (stayCount == 0) {
            cout << "Welcome! Book your first room to get personalized offers.\n";
            return;
        }

        double avgStay = (double)totalDays / stayCount;

        string favRoom = "Standard";
        if (deluxeCount >= suiteCount && deluxeCount >= standardCount) favRoom = "Deluxe";
        else if (suiteCount >= deluxeCount && suiteCount >= standardCount) favRoom = "Suite";

        cout << "Customer ID: " << c->getId() << " (" << c->getName() << ")\n";
        cout << "You often book: " << favRoom << " rooms.\n";
        cout << "Average stay duration: " << avgStay << " days.\n";

        if (favRoom == "Deluxe")
            cout << "Suggestion: You might enjoy our new *Luxury Weekend Deluxe* offer!\n";
        else if (favRoom == "Suite")
            cout << "Suggestion: Check out *Exclusive Suite Discounts* for loyal guests.\n";
        else
            cout << "Suggestion: Try upgrading to *Deluxe Rooms* for added comfort.\n";
    }
};

// Friend function
void displaySystemStats(HotelManagementSystem& hms) {
    cout << "\n===== SYSTEM STATISTICS =====" << endl;
    cout << "Total Customers: " << hms.customers.getCount() << endl;
    cout << "Total Staff: " << hms.staff.getCount() << endl;
    cout << "Total Rooms: " << hms.rooms.getCount() << endl;
    cout << "Total Bookings: " << hms.bookings.getCount() << endl;
    cout << "Total Bills: " << hms.bills.getCount() << endl;
    cout << "Total Feedbacks: " << hms.feedbacks.getCount() << endl;
}

int main() {
    try {
        HotelManagementSystem hms;
        hms.loginMenu();
    }
    catch (const exception& e) {
        cerr << "An error occurred: " << e.what() << endl;
    }
    return 0;
}
