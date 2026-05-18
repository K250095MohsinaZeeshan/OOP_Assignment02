// Justifications for the required code sections have been added as comments where necessary.

#include <iostream>
#include <string>
#include <iomanip>
#include "IDisplay.h"   // Abstract Class 1
#include "ISearch.h"    // Abstract Class 2
#include "IPay.h"       // Abstract Class 3
#include "IUserActions.h" // Abstract Class 4
using namespace std;

class Engine {
private:
    int horsepower; 
    string fuelType; 
    double capacity; 
    string transmission; 
    bool hybrid;
public:
    Engine() : horsepower(100), fuelType("Petrol"), capacity(1.5), transmission("Manual"), hybrid(false) {}
    Engine(int hp, string f, double c, string t, bool h)
        : horsepower(hp), fuelType(f), capacity(c), transmission(t), hybrid(h) {}
    Engine(const Engine& e) : horsepower(e.horsepower), fuelType(e.fuelType),
        capacity(e.capacity), transmission(e.transmission), hybrid(e.hybrid) {}
    Engine& operator=(const Engine& e) {
        if (this != &e) { 
            horsepower=e.horsepower; 
            fuelType=e.fuelType;
            capacity=e.capacity; 
            transmission=e.transmission; 
            hybrid=e.hybrid; 
        }
        return *this;
    }
    void displayEngine() const {
        cout << "  Engine: " << horsepower << "HP | " << fuelType << " | " << capacity << "L\n";
    }
    // Operator Overloading 1: check if two engines have identical specifications
    bool operator==(const Engine& e) const{
        return horsepower==e.horsepower && fuelType==e.fuelType && capacity==e.capacity;
    }
    // Operator Overloading 2: combine two engines into a hybrid (sum HP)
    Engine operator+(const Engine& e) const {
        return Engine(horsepower+e.horsepower, "Hybrid", capacity, transmission, true);
    }
};
class Marketplace; 
class Admin;  

class Vehicle : public IDisplay, public ISearch {
protected:
    const int vehicleID;
    string brand, model;
    int year;
    double price;
    int mileage;
    bool approved;
    Engine engine;
    static int totalListings;
public:
    Vehicle() : vehicleID(0), year(0), price(0), mileage(0), approved(false) { 
        totalListings++; 
    }
    Vehicle(int id, string b, string m, int y, double p, int mil, Engine e)
        : vehicleID(id), brand(b), model(m), year(y), price(p), mileage(mil), approved(false), engine(e)
        { 
            totalListings++; 
        }
    Vehicle(const Vehicle& v) : vehicleID(v.vehicleID), brand(v.brand), model(v.model),
        year(v.year), price(v.price), mileage(v.mileage), approved(v.approved), engine(v.engine) {}
    virtual ~Vehicle() {}

    virtual void displayDetails() const = 0;  
    virtual void displayDashboard() = 0;

    void updatePrice(double p) { 
        price = p; 
    }
    void approve(){ 
        approved = true; 
    }
    bool isApproved() const{ 
        return approved; 
    }
    double getPrice() override { 
        return price; 
    }
    bool matchesBrand(string b) override { 
        return brand==b; 
    }
    bool matchesModel(string m) override { 
        return model==m; 
    }
    bool matchesPrice(double p) override {
         return price<=p; 
        }
    bool matchesYear(int y)     override { 
        return year>=y;
     }
    bool matchesMileage(int m)  override { 
        return mileage<=m; 
    }
    static int getTotalListings() { 
        return totalListings; }

    // Operator Overloading 3: same brand+model+year means duplicate listing
    bool operator==(const Vehicle& v) const { 
        return brand==v.brand && model==v.model && year==v.year; 
    }

    friend void comparePrices(const Vehicle& v1, const Vehicle& v2);
    friend class Marketplace;  
    friend class Admin;        
};
int Vehicle::totalListings = 0;

/*Friend Function #1: reads private price of two vehicles simultaneously.
 Justification: A neutral standalone utility — making it a member of
 either Vehicle would be asymmetric and expose one-sided logic.*/

void comparePrices(const Vehicle& v1, const Vehicle& v2) {
    cout << "\n  " << v1.brand << " " << v1.model << ": PKR " << fixed << setprecision(0) << v1.price;
    cout << "  vs  " << v2.brand << " " << v2.model << ": PKR " << v2.price << "\n";
    if (v1.price < v2.price) 
    cout << "  >> " << v1.brand << " cheaper by PKR " << (v2.price-v1.price) << "\n";
    else if (v2.price < v1.price) 
    cout << "  >> " << v2.brand << " cheaper by PKR " << (v1.price-v2.price) << "\n";
    else 
    cout << "  >> Same price.\n";
}
class Car : public Vehicle {
private:
    int numDoors; 
    string bodyType; 
    bool sunroof;
public:
    Car() : Vehicle(), numDoors(4), bodyType("Sedan"), sunroof(false) {}
    Car(int id, string b, string m, int y, double p, int mil, Engine e, int d, string bt, bool sr)
        : Vehicle(id,b,m,y,p,mil,e), numDoors(d), bodyType(bt), sunroof(sr) {}
    Car(const Car& c) : Vehicle(c), numDoors(c.numDoors), bodyType(c.bodyType), sunroof(c.sunroof) {}

    void displayDetails() const {
        cout << "-------------------------------------------\n";
        cout << "  [CAR] " << brand << " " << model << " (" << year << ")  ID:" << vehicleID << "\n";
        cout << "  Body:" << bodyType << "  Doors:" << numDoors << "  PKR:" << fixed << setprecision(0) << price << "\n";
        cout << "  Mileage:" << mileage << "km  Approved:" << (approved?"Yes":"No") << "\n";
        engine.displayEngine();
        cout << "-------------------------------------------\n";
    }
    void displayDashboard() override { cout << "  [Car] " << brand << " " << model << "\n"; }

    // Operator Overloading 4: compare two cars by price (ranking / sorting)
    bool operator>(const Car& c) const { 
        return price > c.price; 
    }
};
class Bike : public Vehicle {
private:
    string bikeType; 
    int seatHeight;
public:
    Bike() : Vehicle(), bikeType("Commuter"), seatHeight(800) {}
    Bike(int id, string b, string m, int y, double p, int mil, Engine e, string bt, int sh)
        : Vehicle(id,b,m,y,p,mil,e), bikeType(bt), seatHeight(sh) {}
    Bike(const Bike& bk) : Vehicle(bk), bikeType(bk.bikeType), seatHeight(bk.seatHeight) {}

    void displayDetails() const {
        cout << "-------------------------------------------\n";
        cout << "  [BIKE] " << brand << " " << model << " (" << year << ")  ID:" << vehicleID << "\n";
        cout << "  Type:" << bikeType << "  SeatH:" << seatHeight << "mm  PKR:" << fixed << setprecision(0) << price << "\n";
        cout << "  Mileage:" << mileage << "km  Approved:" << (approved?"Yes":"No") << "\n";
        engine.displayEngine();
        cout << "-------------------------------------------\n";
    }
    void displayDashboard() override { cout << "  [Bike] " << brand << " " << model << "\n"; }

    /* Friend Function #2: reads protected mileage of two Bike objects.
     Justification: mileage is protected in Vehicle. A neutral comparison
     utility needs both objects' raw field — friend avoids adding a
     public getMileage() getter exposed to all callers.*/

    friend void compareMileage(const Bike& b1, const Bike& b2);
};
void compareMileage(const Bike& b1, const Bike& b2) {
    cout << "\n  " << b1.brand << " " << b1.model << ": " << b1.mileage << "km";
    cout << "  vs  " << b2.brand << " " << b2.model << ": " << b2.mileage << "km\n";
    if (b1.mileage < b2.mileage) cout << "  >> " << b1.brand << " has lower mileage (better)\n";
    else if (b2.mileage < b1.mileage) cout << "  >> " << b2.brand << " has lower mileage (better)\n";
    else cout << "  >> Equal mileage.\n";
}

class User : public IDisplay, public IUserActions {
protected:
    int userID; 
    string name, email, phone, password;
    static int totalUsers;
public:
    User() : userID(0), name("Unknown") { totalUsers++; }
    User(int id, string n, string e, string ph, string p)
        : userID(id), name(n), email(e), phone(ph), password(p) { totalUsers++; }
    User(const User& u) : userID(u.userID), name(u.name), email(u.email),
        phone(u.phone), password(u.password) {}
    virtual ~User() {}

    virtual void displayDetails() const{ 
        cout << "  " << name << " | " << email << "\n"; 
    }
    virtual void displayDashboard(){ 
        cout << "  [User] " << name << "\n"; 
    }
    virtual void login() { 
        cout << "  " << name << " logged in.\n"; 
    }
    virtual void logout(){ 
        cout << "  " << name << " logged out.\n"; 
    }
    virtual void updateProfile(string n){ 
        name = n; 
    }
    virtual void changePassword(string p){ 
        password = p; 
    }

    string getName() const { 
        return name; 
    }
    int getID() const { 
        return userID; 
    }
    static int getTotalUsers() { 
        return totalUsers; 
    }
    // Operator Overloading 5: same userID = same account (duplicate / login check)
    bool operator==(const User& u) const { 
        return userID == u.userID; 
    }
    /* Friend Function #3: reads private password for admin audit log.
     Justification: password is private — an audit tool needs full record
    access without adding a public getPassword() anyone could call.*/

    friend void displayUserInfo(const User& u);
    friend class Admin;  
};
int User::totalUsers = 0;

void displayUserInfo(const User& u) {
    cout << "  [Audit] " << u.name << " | " << u.email << " | Pass:" << u.password << "\n";
}
class Message {
private:
    int messageID; 
    string content, date; 
    User *sender, *receiver; 
    bool read;
public:
    Message() : messageID(0), sender(nullptr), receiver(nullptr), read(false) {}
    Message(int id, string c, string d, User* s, User* r)
        : messageID(id), content(c), date(d), sender(s), receiver(r), read(false) {}
    void send() { cout << "  [Sent]: " << content << "\n"; }

    /* Friend Function #4: reads private content + sender for forwarding.
     Justification: forwarding needs both content and sender simultaneously
     from a single Message — a friend avoids multiple public getters.*/

    friend void forwardMessage(const Message& m, User* to);
};
void forwardMessage(const Message& m, User* to) {
    if (!to) return;
    cout << "  [Fwd to " << to->getName() << "] \"" << m.content << "\"";
    if (m.sender) cout << " from " << m.sender->getName();
    cout << "\n";
}
class Review {
private:
    int reviewID, rating; 
    string comment, date; 
    User* reviewer;
public:
    Review() : reviewID(0), rating(0), reviewer(nullptr) {}
    Review(int id, int r, string c, string d, User* u)
        : reviewID(id), rating(r), comment(c), date(d), reviewer(u) {}
    void displayReview() const { cout << "  Review#" << reviewID << " " << rating << "/5: " << comment << "\n"; }
    void editReview(string c)  { comment = c; }
    void updateRating(int r)   { rating = r; }
};
class Buyer : public User {
private:
    Vehicle* favorites[10]; int favCount;
    Message  messages[10];  int msgCount;
public:
    Buyer() : User(), favCount(0), msgCount(0) {}
    Buyer(int id, string n, string e, string ph, string p)
        : User(id,n,e,ph,p), favCount(0), msgCount(0) {}

    void addToFavorites(Vehicle* v) { 
        if(favCount<10) 
        favorites[favCount++]=v; 
    }
    void viewFavorites() const {
        if (!favCount) { 
            cout << "  No favorites.\n"; 
            return; 
        }
        for (int i=0; i<favCount; i++) { 
            cout<<"  ["<<i<<"] "; favorites[i]->displayDetails(); 
        }
    }
    void sendMessage(Message m) { 
        if(msgCount<10) 
        messages[msgCount++]=m; m.send(); 
    }
    Vehicle* getFavorite(int i) { 
        return (i>=0 && i<favCount) ? favorites[i] : nullptr; 
    }
    int getFavCount() const { 
        return favCount; 
    }

    void displayDashboard() override {  
        cout << "\n  [Buyer] " << name << " | Favorites: " << favCount << "\n";
    }
    void displayDetails() const{
         cout << "  Buyer | "; User::displayDetails(); 
        }
};
class Seller : public User {
private:
    Vehicle* listings[20]; 
    int listingCount;
public:
    Seller() : User(), listingCount(0) {}
    Seller(int id, string n, string e, string ph, string p)
        : User(id,n,e,ph,p), listingCount(0) {}

    void addListing(Vehicle* v) { 
        if(listingCount<20) 
        listings[listingCount++]=v; 
    }
    void updateListing(int i, double p) { 
        if(i>=0&&i<listingCount) 
        listings[i]->updatePrice(p); 
    }
    void deleteListing(int i) {
        if(i>=0&&i<listingCount) { 
            listings[i]=listings[listingCount-1]; 
            listingCount--; 
        }
    }
    void viewListings() const {
        if (!listingCount) { 
            cout << "  No listings.\n"; 
            return; 
        }
        for (int i=0; i<listingCount; i++) { 
            cout<<"  ["<<i<<"] "; listings[i]->displayDetails(); 
        }
    }
    Vehicle* getListing(int i) { 
        return (i>=0&&i<listingCount) ? listings[i] : nullptr; 
    }
    int getListingCount() const { 
        return listingCount; 
    }

    void displayDashboard() {  
        cout << "\n  [Seller] " << name << " | Listings: " << listingCount << "\n";
    }
    void displayDetails() const override { 
        cout << "  Seller | "; 
        User::displayDetails(); 
    }
};
class Admin : public User {
private:
    static int totalAdmins; 
    int approvals, removals;
public:
    Admin() : User(), approvals(0), removals(0) { 
        totalAdmins++; 
    }
    Admin(int id, string n, string e, string ph, string p)
        : User(id,n,e,ph,p), approvals(0), removals(0) { 
            totalAdmins++; 
        }

    void approveVehicle(Vehicle* v) { v->approve(); 
        approvals++; 
        cout<<"  Approved!\n"; }
    void removeListing(Seller& s, int i) { 
        s.deleteListing(i);
         removals++; 
        }
    void banUser(User& u) { 
        cout << "  Banned: " << u.name << "\n"; 
    }  
    void auditUser(const User& u) { 
        displayUserInfo(u); 
    }               

    void displayDashboard() override {  
        cout << "\n  [Admin] " << name << " | Approvals:" << approvals << "\n";
    }
    void displayDetails() const{ 
        cout << "  Admin | "; 
        User::displayDetails(); 
    }
    static int getTotalAdmins() {
         return totalAdmins; 
        }
};
int Admin::totalAdmins = 0;

class Payment : public IPay {
private:
    int paymentID;
     Buyer* buyer; 
     Vehicle* vehicle; 
     double amount; 
     string date; 
     bool completed;
public:
    Payment(int id, Buyer* b, Vehicle* v, double a, string d)
        : paymentID(id), buyer(b), vehicle(v), amount(a), date(d), completed(false) {}
    void processPayment() override {
        if (completed) {
             cout << "  Already paid!\n"; 
            return; 
        }
        completed = true;
        cout << "  Payment PKR " << fixed << setprecision(0) << amount << " done!\n";
    }
    void displayPayment() override {
        cout << "  Pay#" << paymentID << " PKR " << fixed << setprecision(0) << amount
             << " | " << date << " | " << (completed?"Done":"Pending") << "\n";
    }
};
class Marketplace {
private:
    Vehicle* vehicles[100]; 
    int vehicleCount;
public:
    Marketplace() : vehicleCount(0) {}
    void addVehicle(Vehicle* v) { 
        if(vehicleCount<100) 
        vehicles[vehicleCount++]=v; 
    }
    void displayAll() const {
        if (!vehicleCount) { 
            cout << "  No vehicles.\n"; 
            return; 
        }
        for (int i=0; i<vehicleCount; i++) { 
            cout<<"  ["<<i<<"] "; 
            vehicles[i]->displayDetails(); 
        }
    }
    void searchAndFilter(string brand="", string model="",
                         double maxP=1e9, int minY=0, int maxM=1000000) {
        bool found = false;
        for (int i=0; i<vehicleCount; i++) {
            if (!brand.empty() && !vehicles[i]->matchesBrand(brand)) continue;
            if (!model.empty() && !vehicles[i]->matchesModel(model)) continue;
            if (!vehicles[i]->matchesPrice(maxP))  continue;
            if (!vehicles[i]->matchesYear(minY))    continue;
            if (!vehicles[i]->matchesMileage(maxM)) continue;
            vehicles[i]->displayDetails(); found = true;  
        }
        if (!found) cout << "  No matches.\n";
    }
    Vehicle* getVehicle(int i) const { 
        return (i>=0&&i<vehicleCount)?vehicles[i]:nullptr; 
    }
};

int main() {
    cout << fixed << setprecision(0);
    Marketplace mp;
    Seller seller(2, "Ali", "ali@sell.com", "0300-0000001", "pass1");
    Buyer  buyer (1, "Amna",  "amna@buy.com",   "0301-0000002", "pass2");
    Admin  admin (0, "Admin", "admin@sys.com",  "0302-0000003", "pass3");

    int choice, id = 1;
    do {
        cout << "\n======================================\n";
        cout << "      CAR MARKETPLACE SYSTEM\n";
        cout << "======================================\n";
        cout << " 1. Add Car         2. Add Bike\n";
        cout << " 3. View All        4. Seller Listings\n";
        cout << " 5. Update Price    6. Delete Listing\n";
        cout << " 7. Search          8. Add Favorite\n";
        cout << " 9. View Favorites 10. Send Message\n";
        cout << "11. Approve        12. Make Payment\n";
        cout << "13. Exit       \n";
        cout << "--------------------------------------\n";
        cout << "Choice: "; cin >> choice;

        if (choice==1) {
            string b,m,bt; 
            int y,mil,d; 
            double p;
            cout<<"Brand: ";
            cin>>b; 
            cout<<"Model: ";
            cin>>m; 
            cout<<"Year: ";
            cin>>y;
            cout<<"Price: ";
            cin>>p; 
            cout<<"Mileage: ";
            cin>>mil;
            cout<<"Body(Sedan/SUV/Hatchback): ";
            cin>>bt; 
            cout<<"Doors: ";
            cin>>d;
            Engine e(1300,"Petrol",1.3,"Manual",false);
            Car* v = new Car(id++,b,m,y,p,mil,e,d,bt,false);
            seller.addListing(v); mp.addVehicle(v); 
            cout<<"  Car added!\n";
        }
        else if (choice==2) {
            string b,m,bt; 
            int y,mil; 
            double p;
            cout<<"Brand: ";
            cin>>b; 
            cout<<"Model: ";
            cin>>m; 
            cout<<"Year: ";
            cin>>y;
            cout<<"Price: ";
            cin>>p; 
            cout<<"Mileage: ";
            cin>>mil;
            cout<<"Type(Sport/Cruiser/Commuter): ";
            cin>>bt;
            Engine e(150,"Petrol",0.15,"Manual",false);
            Bike* v = new Bike(id++,b,m,y,p,mil,e,bt,820);
            seller.addListing(v); 
            mp.addVehicle(v); 
            cout<<"  Bike added!\n";
        }
        else if (choice==3)  {
             cout<<"\n=== Marketplace ===\n";
              mp.displayAll(); }
        else if (choice==4)  { 
            seller.displayDashboard(); 
            seller.viewListings(); }
        else if (choice==5)  {
            int i; double p; cout<<"Index: ";
            cin>>i;
            if(seller.getListing(i)){ 
                cout<<"New Price: ";
                cin>>p; 
                seller.updateListing(i,p); 
                cout<<"  Updated!\n";}
            else cout<<"  Invalid.\n";
        }
        else if (choice==6)  {
            int i; 
            cout<<"Index: ";
            cin>>i;
            if(i>=0&&i<seller.getListingCount()){ 
                seller.deleteListing(i); 
                cout<<"  Deleted!\n";
            }
            else cout<<"  Invalid.\n";
        }
        else if (choice==7)  {
            cin.ignore(); 
            string b,m; 
            double mp2; 
            int my,mm;
            cout<<"Brand(skip=Enter): ";
            getline(cin,b); 
            cout<<"Model(skip=Enter): ";
            getline(cin,m);
            cout<<"MaxPrice(0=skip): ";
            cin>>mp2; 
            if(!mp2) mp2=1e9;
            cout<<"MinYear(0=skip): ";
            cin>>my;
            cout<<"MaxMileage(0=skip): ";
            cin>>mm; 
            if(!mm) mm=1000000;
            mp.searchAndFilter(b,m,mp2,my,mm);
        }
        else if (choice==8)  {
            int i; 
            cout<<"Listing index: ";cin>>i;
            Vehicle* v=seller.getListing(i);
            if(v){ buyer.addToFavorites(v); 
                cout<<"  Added!\n";
            } 
                else 
                cout<<"  Invalid.\n";
        }
        else if (choice==9)  { 
            buyer.displayDashboard(); 
            buyer.viewFavorites(); 
        }
        else if (choice==10) {
            string msg; 
            cin.ignore(); 
            cout<<"Message: ";
            getline(cin,msg);
            Message m(1,msg,"Today",&buyer,&seller); 
            buyer.sendMessage(m);
        }
        else if (choice==11) {
            admin.displayDashboard();
            int i; 
            cout<<"Index to approve: ";
            cin>>i;
            Vehicle* v=seller.getListing(i);
            if(v) admin.approveVehicle(v); 
            else 
            cout<<"  Invalid.\n";
        }
        else if (choice==12) {
            int i; 
            cout<<"Favorite index: ";
            cin>>i;
            Vehicle* v=buyer.getFavorite(i);
            if(v){ Payment p(1,&buyer,v,v->getPrice(),"Today");
                 p.processPayment();
                  p.displayPayment();}
            else cout<<"  Invalid.\n";
        }
    } while (choice != 13);
    cout << "\nTotal vehicles: " << Vehicle::getTotalListings()
         << "  |  Total users: " << User::getTotalUsers() << "\n";
    return 0;
}
