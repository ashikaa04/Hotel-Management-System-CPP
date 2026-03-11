// hotel_ai_system.cpp
// Integrated Hotel Management System with simple AI features:
// 1) Room recommendation (customer-side) - top 3 scored rooms
// 2) Dynamic pricing prediction (staff) - adjusts in-memory room prices
// 3) Customer behavior analysis - shown to customer & staff
// 4) Intelligent check-in/check-out alerts (staff) - conflict detection
//
// Keep CSV files in same folder (Room_Management.csv, Reservation_System.csv, etc.)
// Compile: g++ -std=c++17 hotel_ai_system.cpp -o hotel_ai_system

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include <limits>
#include <map>
#include <algorithm>
#include <cmath> // <-- ADDED: provide round()/std::round
#if defined(_WIN32) || defined(_WIN64)
    #include <cstdlib>
    #define CLEAR_SCREEN system("cls")
#else
    #define CLEAR_SCREEN system("clear")
#endif
using namespace std;

// ---------- Safe parsers ----------
int safe_stoi(const string &s) {
    try { if (s.empty()) return 0; size_t idx=0; long v=stol(s,&idx); return (int)v; }
    catch(...) { return 0; }
}
double safe_stod(const string &s) {
    try { if (s.empty()) return 0.0; size_t idx=0; double v=stod(s,&idx); return v; }
    catch(...) { return 0.0; }
}
long long safe_stoll(const string &s) {
    try { if (s.empty()) return 0; size_t idx=0; long long v=stoll(s,&idx); return v; }
    catch(...) { return 0; }
}

// ========== Classes ==========
class Person {
protected:
    string id;
    string name;
    int age;
public:
    Person(string i="", string n="", int a=0) : id(i), name(n), age(a) {}
    virtual ~Person() {}
    virtual void display() = 0;
    string getId() const { return id; }
    string getName() const { return name; }
};

class Customer : public Person {
private:
    string contact;
    string email;
    int loyaltyScore;
    string preferredRoom;
    int pastStays;
public:
    Customer(string i="", string n="", int a=0, string c="", string e="", int ls=0, string pr="", int ps=0)
        : Person(i,n,a), contact(c), email(e), loyaltyScore(ls), preferredRoom(pr), pastStays(ps) {}
    void display() {
        cout << "\n--- Customer ---\nID: " << id << "\nName: " << name << "\nContact: " << contact << "\nEmail: " << email << "\nLoyalty: " << loyaltyScore << "\n";
    }
    string getContact() const { return contact; }
    string getEmail() const { return email; }
    int getLoyaltyScore() const { return loyaltyScore; }
    string getPreferredRoom() const { return preferredRoom; }
};

class Staff : public Person {
private:
    string role;
    int accessLevel;
    string activity;
    string password;
public:
    Staff(string i="", string n="", string r="", int al=0, string act="", string pwd="")
        : Person(i,n,0), role(r), accessLevel(al), activity(act), password(pwd) {}
    void display() {
        cout << "\n--- Staff ---\nID: " << id << "\nName: " << name << "\nRole: " << role << "\nAccess: " << accessLevel << "\nActivity: " << activity << "\n";
    }
    string getPassword() const { return password; }
};

class Room {
public:
    string roomId;
    string roomType;
    double pricePerNight;
    string status; // Available, Booked, Occupied
    int occupancyRate; // not used heavily here
    string amenities;
    Room(string id="", string type="", double price=0.0, string stat="Available", int occ=0, string amen="")
        : roomId(id), roomType(type), pricePerNight(price), status(stat), occupancyRate(occ), amenities(amen) {}
    void display() {
        cout << "\nRoom ID: " << roomId << " | Type: " << roomType << " | Price: " << pricePerNight << " | Status: " << status << "\nAmenities: " << amenities << "\n";
    }
};

class Booking {
public:
    string bookingId;
    string customerId;
    string roomId;
    string checkinDate; // epoch seconds as string or "N/A" (set at checkin)
    string checkoutDate;
    int numDays;
    int adults;
    int children;
    string status; // Booked, Checked-in, Completed
    double pricePaid;
    string channel;
    Booking(string bid="", string cid="", string rid="", string cin="N/A", string cout="N/A", int days=0, int ad=0, int ch=0, string stat="Booked", double price=0.0, string chan="Walk-in")
        : bookingId(bid), customerId(cid), roomId(rid), checkinDate(cin), checkoutDate(cout), numDays(days), adults(ad), children(ch), status(stat), pricePaid(price), channel(chan) {}
    void display() {
        cout << "\nBooking ID: " << bookingId << " | Cust: " << customerId << " | Room: " << roomId << " | Status: " << status << "\nCheck-in: " << checkinDate << " | Check-out: " << checkoutDate << " | Days: " << numDays << " | Paid: " << pricePaid << "\n";
    }
};

class Bill {
private:
    string billId;
    string bookingId;
    double totalAmount;
    string paymentStatus;
public:
    Bill(string bid="", string bkid="", double total=0.0, string ps="Unpaid") : billId(bid), bookingId(bkid), totalAmount(total), paymentStatus(ps) {}
    double getTotal() const { return totalAmount; }
    void display() { cout << "\nBill ID: " << billId << " | Booking: " << bookingId << " | Total: " << totalAmount << " | Status: " << paymentStatus << "\n"; }
};

class Feedback {
private:
    string fid, cid, text, sentiment, date;
public:
    Feedback(string f="", string c="", string t="", string s="", string d="") : fid(f), cid(c), text(t), sentiment(s), date(d) {}
    string getSentiment() const { return sentiment; }
    void display() { cout << "\nFeedback (" << fid << ") by " << cid << ": " << text << " | Sentiment: " << sentiment << "\n"; }
};

// Simple templated DataManager
template<typename T>
class DataManager {
private:
    vector<T*> items;
public:
    ~DataManager() { clear(); }
    void addItem(T* it) { items.push_back(it); }
    vector<T*> & getItems() { return items; }
    int getCount() const { return (int)items.size(); }
    void displayAll() { for(auto p: items) p->display(); }
    void clear() { for(auto p: items) delete p; items.clear(); }
};

// ========== HotelManagementSystem ==========
class HotelManagementSystem {
private:
    DataManager<Customer> customers;
    DataManager<Staff> staff;
    DataManager<Room> rooms;
    DataManager<Booking> bookings;
    DataManager<Bill> bills;
    DataManager<Feedback> feedbacks;

    Customer* currentCustomer = nullptr;
    Staff* currentStaff = nullptr;

    // helper to make sure staff exists with id "s1" / password "admin"
    void ensureDefaultStaff() {
        bool found=false;
        for(auto s: staff.getItems()) if (s->getId()=="s1") { found=true; break; }
        if (!found) {
            Staff* admin = new Staff("s1","System Admin","Manager",5,"Active","admin");
            staff.addItem(admin);
            cout << "[Info] Default staff created: ID='s1' password='admin'\n";
        }
    }

    // ---------- file loaders ----------
    void loadCustomers(const string &filename="Customer_Management.csv") {
        customers.clear();
        ifstream f(filename);
        if(!f.is_open()) { /* no file, start empty */ return; }
        string line; getline(f,line); // header
        while(getline(f,line)) {
            stringstream ss(line);
            string id,name,gender,age,contact,email,loyalty,preferred,stays;
            getline(ss,id,','); getline(ss,name,','); getline(ss,gender,','); getline(ss,age,',');
            getline(ss,contact,','); getline(ss,email,','); getline(ss,loyalty,','); getline(ss,preferred,','); getline(ss,stays,',');
            Customer* c = new Customer(id,name,0,contact,email,safe_stoi(loyalty),preferred,safe_stoi(stays));
            customers.addItem(c);
        }
        f.close();
    }
    void loadRooms(const string &filename="Room_Management.csv") {
        rooms.clear();
        ifstream f(filename);
        if(!f.is_open()) { return; }
        string line; getline(f,line);
        while(getline(f,line)) {
            stringstream ss(line);
            string id,type,price,status,occ,amen;
            getline(ss,id,','); getline(ss,type,','); getline(ss,price,','); getline(ss,status,','); getline(ss,occ,','); getline(ss,amen);
            Room* r = new Room(id,type,safe_stod(price),status,safe_stoi(occ),amen);
            rooms.addItem(r);
        }
        f.close();
    }
    void loadBookings(const string &filename="Reservation_System.csv") {
        bookings.clear();
        ifstream f(filename);
        if(!f.is_open()) return;
        string line; getline(f,line);
        while(getline(f,line)) {
            stringstream ss(line);
            string bid,cid,rid,cinD,coutD,days,ad,child,status,price,chan;
            getline(ss,bid,','); getline(ss,cid,','); getline(ss,rid,','); getline(ss,cinD,','); getline(ss,coutD,',');
            getline(ss,days,','); getline(ss,ad,','); getline(ss,child,','); getline(ss,status,','); getline(ss,price,','); getline(ss,chan);
            Booking* b = new Booking(bid,cid,rid,cinD,coutD,safe_stoi(days),safe_stoi(ad),safe_stoi(child),status,safe_stod(price),chan);
            bookings.addItem(b);
        }
        f.close();
    }
    void loadBills(const string &filename="Billing_System.csv") {
        bills.clear();
        ifstream f(filename);
        if(!f.is_open()) return;
        string line; getline(f,line);
        while(getline(f,line)) {
            stringstream ss(line);
            string bid,bkid,rc,fc,lc,disc,tax,total,pm,ps;
            getline(ss,bid,','); getline(ss,bkid,','); getline(ss,rc,','); getline(ss,fc,','); getline(ss,lc,',');
            getline(ss,disc,','); getline(ss,tax,','); getline(ss,total,','); getline(ss,pm,','); getline(ss,ps);
            Bill* bl = new Bill(bid,bkid,safe_stod(total),ps);
            bills.addItem(bl);
        }
        f.close();
    }
    void loadFeedbacks(const string &filename="Feedback.csv") {
        feedbacks.clear();
        ifstream f(filename);
        if(!f.is_open()) return;
        string line; getline(f,line);
        while(getline(f,line)) {
            stringstream ss(line);
            string fid,cid,text,sent,date;
            getline(ss,fid,','); getline(ss,cid,','); getline(ss,text,','); getline(ss,sent,','); getline(ss,date);
            Feedback* fb = new Feedback(fid,cid,text,sent,date);
            feedbacks.addItem(fb);
        }
        f.close();
    }
    void loadStaff(const string &filename="Security_Admin.csv") {
        staff.clear();
        ifstream f(filename);
        if(!f.is_open()) return;
        string line; getline(f,line);
        while(getline(f,line)) {
            stringstream ss(line);
            string id,name,role,login,logout,activity,access;
            getline(ss,id,','); getline(ss,name,','); getline(ss,role,','); getline(ss,login,','); getline(ss,logout,','); getline(ss,activity,','); getline(ss,access);
            Staff* s = new Staff(id,name,role,safe_stoi(access),activity,"staff");
            staff.addItem(s);
        }
        f.close();
    }

    void loadAllData() {
        cout << "Loading CSV data...\n";
        loadCustomers(); loadRooms(); loadBookings(); loadBills(); loadFeedbacks(); loadStaff();
        ensureDefaultStaff();
    }

    // ---------- file savers ----------
    void saveBookingsToCSV(const string &filename="Reservation_System.csv") {
        ofstream f(filename);
        if(!f.is_open()) { cout << "[Error] Could not open " << filename << " for writing\n"; return; }
        f << "bookingId,customerId,roomId,checkinDate,checkoutDate,numDays,adults,children,status,pricePaid,channel\n";
        for(auto b : bookings.getItems()) {
            f << b->bookingId << "," << b->customerId << "," << b->roomId << "," << b->checkinDate << "," << b->checkoutDate << "," << b->numDays << "," << b->adults << "," << b->children << "," << b->status << "," << b->pricePaid << "," << b->channel << "\n";
        }
        f.close();
        cout << "[Saved] Bookings -> " << filename << "\n";
    }
    bool saveCustomerAppend(const Customer* c, const string &filename="Customer_Management.csv") {
        ofstream f(filename, ios::app);
        if(!f.is_open()) {
            ofstream create(filename);
            if(!create.is_open()) { cerr << "[Error] create customer file failed\n"; return false; }
            create << "id,name,gender,age,contact,email,loyalty,preferred,stays\n"; create.close();
            f.open(filename, ios::app);
            if(!f.is_open()) { cerr << "[Error] open after create failed\n"; return false; }
        }
        f << c->getId() << "," << c->getName() << ",," << 0 << "," << c->getContact() << "," << c->getEmail() << "," << c->getLoyaltyScore() << ",,\n";
        f.close();
        cout << "[Saved] Customer appended\n"; return true;
    }

    // ---------- login ----------
    bool loginAsCustomer(const string &id, const string &contact) {
        for(auto c: customers.getItems()) if(c->getId()==id && c->getContact()==contact) { currentCustomer = c; return true; }
        return false;
    }
    bool loginAsStaff(const string &id, const string &password) {
        for(auto s: staff.getItems()) if (s->getId()==id && s->getPassword()==password) { currentStaff = s; return true; }
        return false;
    }

    // ---------- AI FEATURES ----------

    // 1) Room Recommendation Engine: score rooms for a customer and show top N
    vector<pair<Room*, double>> scoreAvailableRoomsForCustomer(Customer* c) {
        vector<pair<Room*, double>> scored;
        if(!c) return scored;
        string pref = c->getPreferredRoom();
        double loyalty = c->getLoyaltyScore();
        for(auto r : rooms.getItems()) {
            if(r->status != "Available") continue;
            double score = 0.0;
            // give points if matches preferred type
            if(!pref.empty() && r->roomType == pref) score += 30;
            // price preference - cheaper rooms slightly favored for low loyalty, premium for high loyalty
            if (loyalty >= 50) {
                if (r->roomType == "Suite") score += 25;
                else if (r->roomType == "Deluxe") score += 15;
            } else {
                score += max(0.0, 10.0 - (r->pricePerNight / 1000.0)); // small bias to cheaper
            }
            // amenities
            if(r->amenities.find("Sea")!=string::npos) score += 8;
            if(r->amenities.find("Breakfast")!=string::npos) score += 5;
            // occupancy (less used) - prefer rooms less frequently occupied? small factor
            score += (100 - r->occupancyRate) * 0.01;
            scored.push_back({r,score});
        }
        // sort by score desc
        sort(scored.begin(), scored.end(), [](const pair<Room*,double>& a, const pair<Room*,double>& b){
            return a.second > b.second;
        });
        return scored;
    }

    void recommendRooms(Customer* c, int topN=3) {
        cout << "\n===== ROOM RECOMMENDATIONS =====\n";
        auto scored = scoreAvailableRoomsForCustomer(c);
        if(scored.empty()) { cout << "No available rooms to recommend.\n"; return; }
        int show = min((int)scored.size(), topN);
        for(int i=0;i<show;i++) {
            Room* r = scored[i].first;
            cout << i+1 << ") RoomID: " << r->roomId << " | Type: " << r->roomType << " | Price: " << r->pricePerNight << " | Score: " << scored[i].second << "\n";
        }
    }

    // 2) Dynamic Pricing Prediction (simple): compute demand for each room type from recent bookings and update in-memory price
    void predictDynamicPricing() {
        cout << "\n===== DYNAMIC PRICING PREDICTION =====\n";
        // Count bookings per roomType in last N bookings (or last 30 days if checkin stored)
        map<string,int> typeCount;
        map<string,int> typeTotal;
        for(auto r : rooms.getItems()) typeTotal[r->roomType]++; // how many rooms of that type exist

        // We use last 60 bookings as proxy for demand
        vector<Booking*> recent = bookings.getItems();
        int limit = 60;
        int start = max(0, (int)recent.size() - limit);
        for(int i=start;i<(int)recent.size();++i) {
            Booking* b = recent[i];
            // consider only Booked or Checked-in (demand)
            if(b->status == "Booked" || b->status == "Checked-in") {
                // find room type
                for(auto r : rooms.getItems()) {
                    if(r->roomId == b->roomId) {
                        typeCount[r->roomType]++;
                        break;
                    }
                }
            }
        }

        // compute suggested multiplier: more demand => +10-25% ; low demand => -5-10%
        for(auto r : rooms.getItems()) {
            string t = r->roomType;
            int count = typeCount[t];
            int total = max(1, typeTotal[t]);
            double demandRatio = (double)count / (double)total; // bookings per room
            double multiplier = 1.0;
            if (demandRatio > 2.0) multiplier = 1.20; // very high demand
            else if (demandRatio > 1.0) multiplier = 1.10;
            else if (demandRatio > 0.5) multiplier = 1.05;
            else if (demandRatio < 0.2) multiplier = 0.95;
            else multiplier = 1.0;
            double oldPrice = r->pricePerNight;
            double newPrice = std::round(oldPrice * multiplier); // <-- QUALIFIED round
            cout << "Room " << r->roomId << " (" << t << "): old " << oldPrice << " -> suggested " << newPrice << " (mult=" << multiplier << " demandRatio=" << demandRatio << ")\n";
            // Apply in-memory price change so staff sees adjusted prices and bookings use these prices
            r->pricePerNight = newPrice;
        }
        cout << "[Dynamic pricing applied in-memory]\n";
    }

    // 3) Enhanced Customer Behavior Analysis (extend existing). We'll return a small struct or print it.
    struct BehaviorSummary { string preferredType; double avgStay; int totalBookings; int loyalty; };
    BehaviorSummary analyzeBehavior(Customer* c) {
        BehaviorSummary s = {"N/A", 0.0, 0, 0};
        if(!c) return s;
        map<string,int> typeCount;
        int totalDays=0, bookingsCount=0;
        for(auto b: bookings.getItems()) {
            if(b->customerId == c->getId()) {
                bookingsCount++;
                totalDays += b->numDays;
                // get room type
                for(auto r: rooms.getItems()) {
                    if(r->roomId == b->roomId) { typeCount[r->roomType]++; break; }
                }
            }
        }
        s.totalBookings = bookingsCount;
        s.loyalty = c->getLoyaltyScore();
        if(bookingsCount > 0) s.avgStay = (double)totalDays / bookingsCount;
        // preferred type
        string pref="N/A"; int best=0;
        for(auto &p:typeCount) if(p.second>best){best=p.second; pref=p.first;}
        s.preferredType = pref;
        return s;
    }
    void showBehaviorToCustomer(Customer* c) {
        cout << "\n===== Your Behavior Summary =====\n";
        auto s = analyzeBehavior(c);
        cout << "Total bookings: " << s.totalBookings << " | Avg stay: " << s.avgStay << " days | Preferred type: " << s.preferredType << " | Loyalty: " << s.loyalty << "\n";
        if (s.preferredType != "N/A") {
            cout << "Suggestion: Based on your history, consider upgrading to " << (s.preferredType=="Suite" ? "a premium suite package" : "a deluxe package") << ".\n";
        } else cout << "Book one room to get personalized suggestions!\n";
    }
    void showBehaviorToStaff(const string &customerId) {
        // staff can request by customer id
        Customer* target=nullptr;
        for(auto c: customers.getItems()) if(c->getId()==customerId){ target=c; break; }
        if(!target) { cout << "Customer not found.\n"; return; }
        auto s = analyzeBehavior(target);
        cout << "\n===== Customer Behavior (Staff view) =====\n";
        cout << "Customer: " << target->getName() << " | ID: " << target->getId() << " | Total bookings: " << s.totalBookings << " | Avg stay: " << s.avgStay << " | Preferred: " << s.preferredType << " | Loyalty: " << s.loyalty << "\n";
        // staff actionable:
        if (s.loyalty > 50) cout << "Action: Offer 15% loyalty discount for next booking.\n";
        else if (s.totalBookings >= 3) cout << "Action: Offer small free breakfast upgrade.\n";
        else cout << "Action: Encourage signup for loyalty program.\n";
    }

    // 4) Intelligent check-in/check-out alerts with conflict resolution
void detectCheckinConflicts() {
    cout << "\n===== CHECK-IN / CHECK-OUT ALERTS =====\n";
    map<string, vector<Booking*>> byRoom;

    // group active bookings by room
    for (auto b : bookings.getItems()) {
        if (b->status == "Booked" || b->status == "Checked-in")
            byRoom[b->roomId].push_back(b);
    }

    bool any = false;
    vector<Booking*> cancelList;

    for (auto &p : byRoom) {
        auto &list = p.second;
        if (list.size() > 1) {
            any = true;
            cout << "\nConflict detected for Room " << p.first << " (" << list.size()
                 << " active bookings)\n";
            // sort by bookingId numeric part (older first)
            sort(list.begin(), list.end(), [](Booking* a, Booking* b) {
                int na = safe_stoi(a->bookingId.substr(1));
                int nb = safe_stoi(b->bookingId.substr(1));
                return na < nb;
            });

            cout << "Order of bookings (older first):\n";
            for (auto b : list) {
                cout << "  → Booking " << b->bookingId
                     << " | Customer " << b->customerId
                     << " | Status: " << b->status
                     << " | Days: " << b->numDays << "\n";
            }

            // earliest booking keeps the room, rest flagged for cancel
            if (list.size() > 1) {
                for (size_t i = 1; i < list.size(); ++i) cancelList.push_back(list[i]);
                cout << "Room will remain with Customer "
                     << list[0]->customerId
                     << " (first booked).\n";
            }
        }
    }

    // detect overstays
    time_t now = time(nullptr);
    for (auto b : bookings.getItems()) {
        if (b->status == "Checked-in" && b->checkinDate != "N/A" && !b->checkinDate.empty()) {
            long long cin_secs = safe_stoll(b->checkinDate);
            long long elapsed = (long long)now - cin_secs;
            long long booked_secs = (long long)b->numDays * 24LL * 3600LL;
            if (elapsed > booked_secs + 6 * 3600) {
                any = true;
                cout << "Overstay alert: Booking " << b->bookingId
                     << " (Customer " << b->customerId
                     << ") exceeded stay by "
                     << ((elapsed - booked_secs) / 3600) << " hrs\n";
            }
        }
    }

    if (!any) {
        cout << "No conflicts or alerts detected.\n";
        return;
    }

    // --- offer staff option to cancel conflicting bookings ---
    if (!cancelList.empty()) {
        cout << "\nWould you like to cancel the most recent conflicting bookings? (y/n): ";
        char ans;
        cin >> ans;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (ans == 'y' || ans == 'Y') {
            for (auto b : cancelList) {
                cout << "Cancelling Booking " << b->bookingId
                     << " (Customer " << b->customerId << ")\n";
                b->status = "Cancelled";
                Room* r = findRoomById(b->roomId);
                if (r && r->status != "Occupied")
                    r->status = "Available";
            }
            saveBookingsToCSV();
            cout << "[Resolved] Conflicting bookings cancelled.\n";
        } else {
            cout << "No cancellations performed.\n";
        }
    }
}


    // ---------- Utility helpers ----------
    Room* findRoomById(const string &rid) {
        for(auto r : rooms.getItems()) if(r->roomId==rid) return r;
        return nullptr;
    }

    // ---------- Core operations (booking / check-in / check-out) ----------
    void bookRoomFlow() {
        try {
            cout << "\n===== BOOK A ROOM =====\n";
            displayAvailableRooms();
            // recommend before booking
            recommendRooms(currentCustomer, 3);

            string roomId;
            cout << "Enter Room ID to book (-1 to cancel): ";
            getline(cin, roomId);
            if(roomId == "-1") { cout << "Cancelled.\n"; return; }
            if(roomId.empty()) { cout << "No Room ID entered.\n"; return; }
            Room* chosen = findRoomById(roomId);
            if(!chosen) { cout << "Room not found.\n"; return; }
            if(chosen->status != "Available") { cout << "Room not available.\n"; return; }

            int days;
            cout << "Enter number of days: ";
            if(!(cin >> days)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); cout << "Invalid days\n"; return; }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');

            // create booking
            string bookingId = "B" + to_string(bookings.getCount() + 1);
            double price = chosen->pricePerNight * days;
            Booking* b = new Booking(bookingId, currentCustomer->getId(), chosen->roomId, "N/A", "N/A", days, 1, 0, "Booked", price, "Walk-in");
            bookings.addItem(b);

            // update room status and persist
            chosen->status = "Booked";
            saveBookingsToCSV();

            cout << "✅ Booking created: " << bookingId << " | Room: " << chosen->roomId << " | Price: " << price << "\n";
            // show user's bookings
            displayCustomerBookings(currentCustomer->getId());
        } catch(const exception &e) { cerr << "Error booking: " << e.what() << "\n"; }
    }

    void checkInFlow() {
        bool found=false;
        for(auto b : bookings.getItems()) {
            if(b->customerId == currentCustomer->getId() && b->status == "Booked") {
                found=true;
                cout << "Checking in booking " << b->bookingId << " Room " << b->roomId << "\n";
                b->status = "Checked-in";
                b->checkinDate = to_string((long long)time(nullptr));
                // set room occupied
                Room* r = findRoomById(b->roomId);
                if(r) r->status = "Occupied";
                saveBookingsToCSV();
                cout << "Checked-in. Recorded epoch: " << b->checkinDate << "\n";
                break;
            }
        }
        if(!found) cout << "No 'Booked' reservations found for you to check-in.\n";
    }

    void checkOutFlow() {
        bool found=false;
        for(auto b : bookings.getItems()) {
            if(b->customerId == currentCustomer->getId() && b->status == "Checked-in") {
                found=true;
                cout << "Processing check-out for booking " << b->bookingId << " Room " << b->roomId << "\n";
                // compute elapsed time
                long long cin_secs = safe_stoll(b->checkinDate);
                long long now_secs = (long long)time(nullptr);
                long long elapsed = now_secs - cin_secs;
                long long hrs = elapsed / 3600; long long mins = (elapsed % 3600) / 60; long long secs = elapsed % 60;
                cout << "Elapsed since check-in: " << hrs << " hr " << mins << " min " << secs << " sec\n";

                // set checkout info
                b->checkoutDate = to_string(now_secs);
                b->status = "Completed";
                // free room
                Room* r = findRoomById(b->roomId);
                if(r) r->status = "Available";
                saveBookingsToCSV();
                cout << "Checked-out. Room " << b->roomId << " now Available.\n";
                break;
            }
        }
        if(!found) cout << "No active checked-in booking found for you.\n";
    }

    void displayCustomerBookings(const string &customerId) {
        cout << "\n===== BOOKINGS for " << customerId << " =====\n";
        int cnt=0;
        for(auto b : bookings.getItems()) {
            if(b->customerId == customerId) { b->display(); cnt++; }
        }
        if(cnt==0) cout << "No bookings.\n";
    }

    // ---------- Menus ----------
    void customerMenu() {
        int choice;
        string dummy;
        do {
            CLEAR_SCREEN;
            cout << "\nWelcome, " << currentCustomer->getName() << "!\n";
            // show behavior summary
            showBehaviorToCustomer(currentCustomer);

            cout << "\n1) Book a Room\n2) View Available Rooms\n3) View My Bookings\n4) Check-in\n5) Check-out\n6) View Feedbacks\n0) Logout\nEnter choice: ";
            if(!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); choice=-1; }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            switch(choice) {
                case 1: bookRoomFlow(); break;
                case 2: displayAvailableRooms(); break;
                case 3: displayCustomerBookings(currentCustomer->getId()); break;
                case 4: checkInFlow(); break;
                case 5: checkOutFlow(); break;
                case 6: feedbacks.displayAll(); break;
                case 0: currentCustomer=nullptr; break;
                default: cout << "Invalid choice\n";
            }
            if(choice != 0) { cout << "\nPress Enter to continue..."; getline(cin,dummy); }
        } while(choice != 0);
    }

    void staffMenu() {
        int choice;
        string dummy;
        do {
            CLEAR_SCREEN;
            cout << "\nWelcome STAFF: " << currentStaff->getName() << "\n";
            cout << "1) Display All Customers\n2) Display All Rooms (current prices)\n3) Display All Bookings\n4) Dynamic Pricing Prediction (apply in-memory)\n5) Detect Check-in Conflicts & Alerts\n6) View Customer Behavior (by ID)\n0) Logout\nEnter choice: ";
            if(!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); choice=-1; }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            switch(choice) {
                case 1: customers.displayAll(); break;
                case 2: rooms.displayAll(); break;
                case 3: bookings.displayAll(); break;
                case 4: predictDynamicPricing(); break;
                case 5: detectCheckinConflicts(); break;
                case 6: {
                    string cid;
                    cout << "Enter Customer ID: ";
                    getline(cin,cid);
                    showBehaviorToStaff(cid);
                    break;
                }
                case 0: currentStaff=nullptr; break;
                default: cout << "Invalid\n";
            }
            if(choice != 0) { cout << "\nPress Enter to continue..."; getline(cin,dummy); }
        } while(choice != 0);
    }

    void mainMenu() {
        int choice;
        do {
            CLEAR_SCREEN;
            cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
            cout << "1) Display All Customers\n2) Display All Rooms\n3) Display All Bookings\n4) Display All Bills\n5) Display All Feedbacks\n6) Display All Staff\n7) Search Customer by ID\n8) Search High Loyalty Customers\n9) Display Available Rooms\n10) Display Feedback Analysis\n11) Total Revenue\n12) System Statistics\n0) Exit\nEnter choice: ";
            if(!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); choice=-1; }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            switch(choice) {
                case 1: customers.displayAll(); break;
                case 2: rooms.displayAll(); break;
                case 3: bookings.displayAll(); break;
                case 4: bills.displayAll(); break;
                case 5: feedbacks.displayAll(); break;
                case 6: staff.displayAll(); break;
                case 7: {
                    string id; cout << "Enter ID: "; getline(cin,id);
                    searchCustomer(id);
                    break;
                }
                case 8: {
                    int L; cout << "Min loyalty: "; cin >> L; cin.ignore(numeric_limits<streamsize>::max(),'\n');
                    searchCustomer(L);
                    break;
                }
                case 9: displayAvailableRooms(); break;
                case 10: displayFeedbackAnalysis(); break;
                case 11: {
                    cout << "Total Revenue: Rs. " << calculateTotalRevenue() << "\n";
                    break;
                }
                case 12: displaySystemStats(); break;
                case 0: cout << "Exiting...\n"; break;
                default: cout << "Invalid\n";
            }
            if(choice != 0) { cout << "\nPress Enter to continue..."; string d; getline(cin,d); }
        } while(choice != 0);
    }

    // helper display/search functions used above
    void displayAvailableRooms() {
        cout << "\n===== Available Rooms =====\n";
        int cnt=0;
        for(auto r: rooms.getItems()) if(r->status=="Available"){ r->display(); cnt++; }
        cout << "\nTotal Available: " << cnt << "\n";
    }
    void searchCustomer(const string &id) {
        cout << "\nSearching " << id << "...\n";
        bool found=false;
        for(auto c: customers.getItems()) {
            if(c->getId()==id){ c->display(); found=true; break; }
        }
        if(!found) cout << "Not found\n";
    }
    void searchCustomer(int minLoyalty) {
        cout << "\nCustomers with loyalty >= " << minLoyalty << ":\n";
        int cnt=0;
        for(auto c: customers.getItems()) if(c->getLoyaltyScore() >= minLoyalty){ c->display(); cnt++; }
        cout << "Found: " << cnt << "\n";
    }
    void displayFeedbackAnalysis() {
        int pos=0, neg=0;
        for(auto f: feedbacks.getItems()){
            if(f->getSentiment()=="Positive") pos++; else if(f->getSentiment()=="Negative") neg++;
        }
        cout << "\nFeedbacks: + " << pos << " | - " << neg << " | Total: " << feedbacks.getCount() << "\n";
    }
    double calculateTotalRevenue() {
        double t=0.0; for(auto b: bills.getItems()) t += b->getTotal(); return t;
    }
    void displaySystemStats() {
        cout << "\nSystem Stats:\nCustomers: " << customers.getCount() << "\nStaff: " << staff.getCount() << "\nRooms: " << rooms.getCount() << "\nBookings: " << bookings.getCount() << "\nBills: " << bills.getCount() << "\nFeedbacks: " << feedbacks.getCount() << "\n";
    }

    // Constructor used to prepare data
public:
    HotelManagementSystem() {
        cout << "\n[HMS] Starting...\n";
        loadAllData();
    }
    ~HotelManagementSystem() {
        cout << "\n[HMS] Shutting down...\n";
    }

    // public login menu -> dispatch to customerMenu or staffMenu or mainMenu
    void loginMenu() {
        int choice;
        do {
            CLEAR_SCREEN;
            cout << "\n=== Login Menu ===\n1) Customer Login\n2) Staff Login\n3) Register New Customer\n4) Admin Login\n0) Exit\nChoose: ";
            if(!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); choice=-1; }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            if(choice==1) {
                string id, contact;
                cout << "Enter Customer ID: "; getline(cin,id);
                cout << "Enter Contact: "; getline(cin,contact);
                if(loginAsCustomer(id,contact)) { cout << "Login ok\n"; customerMenu(); }
                else cout << "Invalid cust credentials\n";
            } else if(choice==2) {
                string id, pwd;
                cout << "Enter Staff ID: "; getline(cin,id);
                cout << "Enter Password: "; getline(cin,pwd);
                if(loginAsStaff(id,pwd)) { cout << "Staff login ok\n"; staffMenu(); }
                else { cout << "Invalid staff credentials. Hint ID='s1' pwd='admin'\n"; }
            } else if(choice==3) {
                // register
                string name, contact, email;
                cout << "Name: "; getline(cin,name);
                cout << "Contact: "; getline(cin,contact);
                cout << "Email (must end with @gmail.com): "; getline(cin,email);
                if(email.size() < 10 || email.substr(email.size()-10) != "@gmail.com") { cout << "Invalid email\n"; continue; }
                string newId = "C" + to_string(customers.getCount()+1);
                Customer* c = new Customer(newId, name, 0, contact, email, 0, "", 0);
                customers.addItem(c);
                saveCustomerAppend(c);
                cout << "Registered. Your ID: " << newId << "\n";
            } else if(choice==4) {
                // ADMIN LOGIN (requires password for admin account s1)
                string pwd;
                cout << "Admin Login required. Enter admin password: ";
                getline(cin, pwd);
                if (loginAsStaff(string("s1"), pwd)) {
                    cout << "Admin login ok\n";
                    mainMenu(); // show admin/main menu content
                } else {
                    cout << "Invalid admin password. Hint: ID='s1' pwd='admin'\n";
                }
             } else if(choice==0) {
                 cout << "Bye\n";
             } else {
                 cout << "Invalid choice\n";
             }
            cout << "\nPress Enter to continue..."; string d; getline(cin,d);
        } while(choice != 0);
    }
};

// ========== main ==========
int main() {
    try {
        HotelManagementSystem hms;
        hms.loginMenu();
    } catch(const exception &e) {
        cerr << "Fatal: " << e.what() << "\n";
    }
    return 0;
}
