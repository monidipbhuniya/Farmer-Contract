#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>

// Use the standard namespace
using namespace std;

// Forward declarations for classes
class Farmer;
class Buyer;
class Crop;

// Custom Exception for Payment Failures 
class PaymentException : public runtime_error {
public:
    // Constructor that takes an error message [cite: 70]
    PaymentException(const string& message) : runtime_error(message) {}
};

// Abstract Base Class: User [cite: 15]
class User {
protected:
    string name;       // [cite: 17]
    string email;      // [cite: 18]
    string contactNumber; // [cite: 19]

public:
    // Constructor
    User(string name, string email, string contact)
        : name(name), email(email), contactNumber(contact) {}

    // Virtual destructor for proper cleanup of derived classes
    virtual ~User() {}

    string getName() const { return name; }
    string getEmail() const { return email; }

    // Abstract methods (pure virtual functions) to be implemented by subclasses [cite: 22, 23]
    virtual void viewContracts() = 0;
    virtual void makePayment(double amount) = 0;

    // Overloaded methods 
    void makePayment(double amount, string mode) { // [cite: 26]
        cout << "\nProcessing payment of $" << amount << " via " << mode << "." << endl;
    }

    void makePayment(double amount, string mode, string currency) { // [cite: 27]
        cout << "\nProcessing payment of " << amount << " " << currency << " via " << mode << "." << endl;
    }
};

// Class: Crop 
class Crop {
public:
    string name;         
    int quantity;       
    double pricePerUnit; 

    Crop(string n = "", int q = 0, double p = 0.0) : name(n), quantity(q), pricePerUnit(p) {}

    // Calculates total price for the crop quantity [cite: 66]
    double calculateTotalPrice() const {
        return quantity * pricePerUnit;
    }
};

// Derived Class: Farmer (inherits from User) 
class Farmer : public User {
private:
    string farmLocation; 
    vector<Crop> crops;  

public:
    Farmer(string name, string email, string contact, string location)
        : User(name, email, contact), farmLocation(location) {}

    // Method to list a crop for sale 
    void listCrop(const Crop& crop) {
        ofstream file("crops.txt", ios::app); // Open file in append mode
        if (file.is_open()) {
            file << email << "," << crop.name << "," << crop.quantity << "," << crop.pricePerUnit << endl;
            file.close();
            cout << "\nCrop '" << crop.name << "' listed successfully!" << endl;
        } else {
            cerr << "Error: Could not open crops.txt for writing." << endl;
        }
    }

    // Implementation of abstract method to view contracts
    void viewContracts() override {
        cout << "\n--- Contracts for Farmer: " << name << " ---" << endl;
        ifstream file("contracts.txt");
        string line;
        bool found = false;
        while (getline(file, line)) {
            // Check if the farmer's email is in this line
            if (line.find("," + email + ",") != string::npos) {
                cout << "Contract Details: " << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No contracts found." << endl;
        }
        file.close();
    }
    
    // Farmers don't make payments in this system, they receive them 
    void makePayment(double amount) override {
        cout << "Farmers receive payments, not make them." << endl;
    }

    void receivePayment(double amount) { 
        cout << "Farmer " << name << " received a payment of $" << amount << "." << endl;
    }
};

// Derived Class: Buyer (inherits from User) [cite: 37, 73]
class Buyer : public User {
private:
    string companyName; 
    double budget;      

public:
    Buyer(string name, string email, string contact, string company, double budget)
        : User(name, email, contact), companyName(company), budget(budget) {}

    // Allows the buyer to search for available crops [cite: 44]
    void searchCrops(const string& cropName) {
        cout << "\n--- Available Crops matching '" << cropName << "' ---" << endl;
        ifstream file("crops.txt");
        string line;
        bool found = false;
        while (getline(file, line)) {
            if (line.find("," + cropName + ",") != string::npos) {
                cout << "Found: " << line << " (FarmerEmail,Crop,Qty,PricePerUnit)" << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No crops found with that name." << endl;
        }
        file.close();
    }
    
    // Implementation of abstract method to view contracts [cite: 45]
    void viewContracts() override {
        cout << "\n--- Contracts for Buyer: " << name << " ---" << endl;
        ifstream file("contracts.txt");
        string line;
        bool found = false;
        while (getline(file, line)) {
            // Check if the buyer's email is in this line
            if (line.find("," + email + ",") != string::npos) {
                cout << "Contract Details: " << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No contracts found." << endl;
        }
        file.close();
    }

    // Implements payment processing with exception handling 
    void makePayment(double amount) override {
        try {
            if (amount > budget) {
                // Throw custom exception if budget is insufficient
                throw PaymentException("Payment failed: Insufficient budget.");
            }
            budget -= amount;
            cout << "\nPayment of $" << amount << " successful. Remaining budget: $" << budget << endl;
        } catch (const PaymentException& e) {
            cerr << "Error: " << e.what() << endl;
        }
    }
};

// Class: Contract 
class Contract {
public:
    int contractId;      
    string farmerEmail;  // Reference farmer by unique email 
    string buyerEmail;   // Reference buyer by unique email 
    Crop crop;           // [cite: 54]
    double price;        // [cite: 55]
    string status;       // e.g., "Pending", "Signed", "Completed" 

    Contract(int id, string fEmail, string bEmail, const Crop& c)
        : contractId(id), farmerEmail(fEmail), buyerEmail(bEmail), crop(c) {
        price = crop.calculateTotalPrice();
        status = "Pending"; // [cite: 56]
    }

    // Finalizes the contract and saves it to a file 
    void signContract() {
        status = "Signed";
        ofstream file("contracts.txt", ios::app);
        if (file.is_open()) {
            file << contractId << "," << farmerEmail << "," << buyerEmail << ","
                 << crop.name << "," << crop.quantity << "," << price << "," << status << endl;
            file.close();
            cout << "\nContract " << contractId << " has been signed and saved." << endl;
        } else {
            cerr << "Error: Could not open contracts.txt for writing." << endl;
        }
    }
};


// --- Main Application Logic ---
int main() {
    int choice;
    
    while (true) {
        cout << "\n\n===== Contract Farming Platform =====\n";
        cout << "1. Register as a Farmer\n";
        cout << "2. Register as a Buyer\n";
        cout << "3. Farmer: List a Crop\n";
        cout << "4. Buyer: Search for Crops\n";
        cout << "5. Buyer: Create and Sign a Contract\n";
        cout << "6. View Contracts (Polymorphism Demo)\n";
        cout << "7. Buyer: Make a Payment\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (choice == 1) { // Register Farmer
            string name, email, contact, location;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer

            cout << "Enter name: "; 
            getline(cin, name);

            cout << "Enter email: "; 
            getline(cin, email);

            cout << "Enter contact number: "; 
            getline(cin, contact);

            cout << "Enter farm location: "; 
            getline(cin, location);

            
            ofstream file("farmers.txt", ios::app);
            file << name << "," << email << "," << contact << "," << location << endl;
            file.close();
            cout << "Farmer registered successfully." << endl;

        } else if (choice == 2) { // Register Buyer
            string name, email, contact, company;
            double budget;

            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer before getline

            cout << "Enter name: ";
            getline(cin, name);

            cout << "Enter email: ";
            getline(cin, email);

            cout << "Enter contact number: ";
            getline(cin, contact);

            cout << "Enter company name: ";
            getline(cin, company);

            cout << "Enter budget: ";
            cin >> budget;


            ofstream file("buyers.txt", ios::app);
            file << name << "," << email << "," << contact << "," << company << "," << budget << endl;
            file.close();
            cout << "Buyer registered successfully." << endl;

        } else if (choice == 3) { // Farmer Lists Crop
            string farmerEmail, cropName;
            int qty;
            double price;
            cout << "Enter your farmer email to verify: "; cin >> farmerEmail;
            cout << "Enter crop name: "; cin >> cropName;
            cout << "Enter quantity (kg): "; cin >> qty;
            cout << "Enter price per unit: "; cin >> price;

            Farmer tempFarmer("", farmerEmail, "", ""); // Temp object to call method
            Crop newCrop(cropName, qty, price);
            tempFarmer.listCrop(newCrop);

        } else if (choice == 4) { // Buyer Searches Crop
            string cropName;
            cout << "Enter crop name to search for: "; cin >> cropName;
            Buyer tempBuyer("", "", "", "", 0); // Temp object to call method
            tempBuyer.searchCrops(cropName);

        } else if (choice == 5) { // Create Contract
            int id;
            string farmerEmail, buyerEmail, cropName;
            int qty;
            double pricePerUnit;

            cout << "Enter a unique contract ID: "; cin >> id;
            cout << "Enter the farmer's email from the crop listing: "; cin >> farmerEmail;
            cout << "Enter your buyer email: "; cin >> buyerEmail;
            cout << "Enter the crop name: "; cin >> cropName;
            cout << "Enter the quantity you want to contract: "; cin >> qty;
            cout << "Enter the price per unit agreed upon: "; cin >> pricePerUnit;

            Crop contractCrop(cropName, qty, pricePerUnit);
            Contract newContract(id, farmerEmail, buyerEmail, contractCrop);
            newContract.signContract();
        
        } else if (choice == 6) { // Polymorphism Demo
            string email;
            char userType;
            cout << "Are you a Farmer (f) or Buyer (b)? "; cin >> userType;
            cout << "Enter your email to view contracts: "; cin >> email;

            User* user = nullptr;
            if (userType == 'f' || userType == 'F') {
                user = new Farmer("", email, "", "");
            } else if (userType == 'b' || userType == 'B') {
                user = new Buyer("", email, "", "", 0);
            }

            if (user != nullptr) {
                user->viewContracts(); // Dynamically calls the correct override
                delete user; // Clean up memory
            } else {
                cout << "Invalid user type selected." << endl;
            }

        } else if (choice == 7) { // Make Payment
            double amount;
            cout << "Enter payment amount: "; cin >> amount;
            // Create a sample buyer to demonstrate payment
            Buyer testBuyer("TestBuyer", "test@b.com", "555", "TestCorp", 1000.0);
            cout << "Initial budget is $1000.0" << endl;
            
            // Demonstrate base class overloaded method
            testBuyer.User::makePayment(amount, "Credit Card");
            
            // Demonstrate derived class override with exception handling
            testBuyer.makePayment(amount);

        } else if (choice == 8) {
            cout << "Exiting platform. Goodbye!" << endl;
            break;
        } else {
            cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}