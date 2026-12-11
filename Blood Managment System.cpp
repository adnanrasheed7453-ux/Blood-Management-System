
#include <iostream>
#include <string>
#include <fstream>
#include <limits> 
#include <cctype>  

using namespace std;

const int MAX = 100;


int donorID[MAX];
string donorName[MAX];
int donorAge[MAX];
string donorGender[MAX];
string donorBlood[MAX];
string donorCity[MAX];
string donorPhone[MAX];
int donorDays[MAX];
string donorAvailability[MAX];
int donorCount = 0;


int custID[MAX];
string custName[MAX];
int custAge[MAX];
string custGender[MAX];
string custBlood[MAX];
string custCity[MAX];
string custPhone[MAX];
int customerCount = 0;


int getValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        } else {
            cout << "Invalid input! Please enter numbers only.\n";
            cin.clear(); 
            cin.ignore(1000, '\n'); 
        }
    }
}


bool isDuplicateDonorID(int id) {
    for (int i = 0; i < donorCount; i++) {
        if (donorID[i] == id) return true;
    }
    return false;
}

bool isDuplicateCustID(int id) {
    for (int i = 0; i < customerCount; i++) {
        if (custID[i] == id) return true;
    }
    return false;
}


bool isValidBloodGroup(string bg) {
    string validGroups[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    for (int i = 0; i < 8; i++) {
        if (bg == validGroups[i]) return true;
    }
    return false;
}


bool isValidPhone(string phone) {
    if (phone.length() != 11) return false;
    for (int i = 0; i < phone.length(); i++) {
        if (!isdigit(phone[i])) return false;
    }
    return true;
}


string toLowerCase(string str) {
    for (int i = 0; i < str.length(); i++) {
        str[i] = tolower(str[i]);
    }
    return str;
}


string trimSpace(string str) {
    int start = 0;
    int end = str.length() - 1;
    while (start <= end && isspace(str[start])) start++;
    while (end >= start && isspace(str[end])) end--;
    if (end < start) return ""; 
    return str.substr(start, end - start + 1);
}


void mainMenu();
void addDonor();
void viewDonors();
void searchDonor();
void updateDonor();
void deleteDonor();
void registerCustomer();
void viewCustomers();
void searchCustomer();
void realTimeMatching();
void bloodDonation();
void updateDonationDays();
void statistics();
void saveDonors();
void loadDonors();
void saveCustomers();
void loadCustomers();
void saveData();

// Main Function
int main() {
    loadDonors();
    loadCustomers();
    updateDonationDays(); 
    
    mainMenu();
    
    return 0;
}


void mainMenu() {
    int choice;
    do {
        cout << "\n========================================\n";
        cout << "        BLOOD MANAGEMENT SYSTEM         \n";
        cout << "========================================\n";
        cout << "1. Add New Donor\n";
        cout << "2. View All Donors\n";
        cout << "3. Search Donor\n";
        cout << "4. Update Donor\n";
        cout << "5. Delete Donor\n";
        cout << "6. Register Customer\n";
        cout << "7. View Customers\n";
        cout << "8. Search Customer\n";
        cout << "9. Real-Time Blood Matching\n";
        cout << "10. Blood Donation\n";
        cout << "11. Save Data\n";
        cout << "12. Statistics\n";
        cout << "13. Exit\n";
        cout << "========================================\n";
        
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: addDonor(); break;
            case 2: viewDonors(); break;
            case 3: searchDonor(); break;
            case 4: updateDonor(); break;
            case 5: deleteDonor(); break;
            case 6: registerCustomer(); break;
            case 7: viewCustomers(); break;
            case 8: searchCustomer(); break;
            case 9: realTimeMatching(); break;
            case 10: bloodDonation(); break;
            case 11: saveData(); break;
            case 12: statistics(); break;
            case 13: 
                saveData(); 
                cout << "Exiting program. Goodbye!\n"; 
                break;
            default: cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 13);
}

void addDonor() {
    if (donorCount >= MAX) {
        cout << "Memory full! Cannot add more donors.\n";
        return;
    }
    cout << "\n--- Add New Donor ---\n";
    
    int tempID;
    do {
        tempID = getValidInt("Enter Donor ID: ");
        if (isDuplicateDonorID(tempID)) {
            cout << "Error: Donor ID already exists! Please enter a unique ID.\n";
        }
    } while (isDuplicateDonorID(tempID));
    donorID[donorCount] = tempID;

    cout << "Enter Name: ";
    cin >> ws;
    getline(cin, donorName[donorCount]);
    
    do {
        donorAge[donorCount] = getValidInt("Enter Age (18 to 65): ");
        if (donorAge[donorCount] < 18 || donorAge[donorCount] > 65) {
            cout << "Invalid Age! Donor age must be between 18 and 65.\n";
        }
    } while (donorAge[donorCount] < 18 || donorAge[donorCount] > 65);

    cout << "Enter Gender: ";
    cin >> ws;
    getline(cin, donorGender[donorCount]);
    
    do {
        cout << "Enter Blood Group (e.g., A+, O-, B+): ";
        cin >> ws;
        getline(cin, donorBlood[donorCount]);
        if (!isValidBloodGroup(donorBlood[donorCount])) {
            cout << "Invalid Blood Group! Please enter a standard format (e.g., A+, AB-).\n";
        }
    } while (!isValidBloodGroup(donorBlood[donorCount]));

    cout << "Enter City: ";
    getline(cin, donorCity[donorCount]);
    donorCity[donorCount] = toLowerCase(trimSpace(donorCity[donorCount])); 
    
    
    do {
        cout << "Enter Phone (11 digits): ";
        getline(cin, donorPhone[donorCount]);
        if (!isValidPhone(donorPhone[donorCount])) {
            cout << "Invalid Phone Number! Must be exactly 11 digits without any letters.\n";
        }
    } while (!isValidPhone(donorPhone[donorCount]));

    donorDays[donorCount] = getValidInt("Enter Last Donation Days (0 if new): ");
    
    if (donorDays[donorCount] >= 90 || donorDays[donorCount] == 0) {
        donorAvailability[donorCount] = "YES";
    } else {
        donorAvailability[donorCount] = "NO";
    }
    
    donorCount++;
    cout << "Donor added successfully!\n";
}


void viewDonors() {
    cout << "\n--- All Donors Record ---\n";
    if (donorCount == 0) {
        cout << "No donors found.\n";
        return;
    }
    for (int i = 0; i < donorCount; i++) {
        cout << "ID: " << donorID[i] << " | Name: " << donorName[i] 
             << " | Blood: " << donorBlood[i] << " | Phone: " << donorPhone[i]
             << " | City: " << donorCity[i] << " | Available: " << donorAvailability[i] << endl;
    }
}


void searchDonor() {
    int searchChoice;
    cout << "\n--- Search Donor ---\n";
    cout << "1. Search by ID\n2. Search by Name\n";
    cout << "3. Search by Blood Group\n4. Search by City\n";
    
    searchChoice = getValidInt("Enter choice: ");

    bool found = false;

    if (searchChoice == 1) {
        int id = getValidInt("Enter ID: ");
        for (int i = 0; i < donorCount; i++) {
            if (donorID[i] == id) {
                cout << "Found: " << donorName[i] << " | Blood: " << donorBlood[i] << endl;
                found = true;
            }
        }
    } else if (searchChoice == 2) {
        string name;
        cout << "Enter Name: ";
        cin >> ws; getline(cin, name);
        for (int i = 0; i < donorCount; i++) {
            if (donorName[i] == name) {
                cout << "Found: ID " << donorID[i] << " | Blood: " << donorBlood[i] << endl;
                found = true;
            }
        }
    } else if (searchChoice == 3) {
        string blood;
        cout << "Enter Blood Group: ";
        cin >> ws; getline(cin, blood);
        for (int i = 0; i < donorCount; i++) {
            if (donorBlood[i] == blood) {
                cout << "Found: " << donorName[i] << " | City: " << donorCity[i] << endl;
                found = true;
            }
        }
    } else if (searchChoice == 4) {
        string city;
        cout << "Enter City: ";
        cin >> ws; getline(cin, city);
        city = toLowerCase(trimSpace(city)); // search input ko bhi normalize karo taake match ho
        for (int i = 0; i < donorCount; i++) {
            if (donorCity[i] == city) {
                cout << "Found: " << donorName[i] << " | Blood: " << donorBlood[i] << endl;
                found = true;
            }
        }
    } else {
        cout << "Invalid choice!\n";
        return;
    }

    if (!found) {
        cout << "No matching donor found.\n";
    }
}


void updateDonor() {
    bool found = false;
    cout << "\n--- Update Donor ---\n";
    int id = getValidInt("Enter Donor ID to update: ");

    for (int i = 0; i < donorCount; i++) {
        if (donorID[i] == id) {
            
            do {
                cout << "Enter New Phone (11 digits): ";
                cin >> ws; getline(cin, donorPhone[i]);
                if (!isValidPhone(donorPhone[i])) {
                    cout << "Invalid Phone Number! Must be exactly 11 digits.\n";
                }
            } while (!isValidPhone(donorPhone[i]));

            cout << "Enter New City: ";
            getline(cin, donorCity[i]);
            donorCity[i] = toLowerCase(trimSpace(donorCity[i])); 
            
            donorDays[i] = getValidInt("Enter Last Donation Days: ");
            
            if (donorDays[i] >= 90) {
                donorAvailability[i] = "YES";
            } else {
                donorAvailability[i] = "NO";
            }
            cout << "Donor updated successfully!\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Donor ID not found.\n";
    }
}


void deleteDonor() {
    bool found = false;
    cout << "\n--- Delete Donor ---\n";
    int id = getValidInt("Enter Donor ID to delete: ");

    for (int i = 0; i < donorCount; i++) {
        if (donorID[i] == id) {
            found = true;
            
            for (int j = i; j < donorCount - 1; j++) {
                donorID[j] = donorID[j + 1];
                donorName[j] = donorName[j + 1];
                donorAge[j] = donorAge[j + 1];
                donorGender[j] = donorGender[j + 1];
                donorBlood[j] = donorBlood[j + 1];
                donorCity[j] = donorCity[j + 1];
                donorPhone[j] = donorPhone[j + 1];
                donorDays[j] = donorDays[j + 1];
                donorAvailability[j] = donorAvailability[j + 1];
            }
            donorCount--;
            cout << "Donor deleted successfully!\n";
            break;
        }
    }
    if (!found) {
        cout << "Donor ID not found.\n";
    }
}


void registerCustomer() {
    if (customerCount >= MAX) {
        cout << "Memory full! Cannot add more customers.\n";
        return;
    }
    cout << "\n--- Register Customer ---\n";
    
    
    int tempID;
    do {
        tempID = getValidInt("Enter Customer ID: ");
        if (isDuplicateCustID(tempID)) {
            cout << "Error: Customer ID already exists! Please enter a unique ID.\n";
        }
    } while (isDuplicateCustID(tempID));
    custID[customerCount] = tempID;

    cout << "Enter Name: ";
    cin >> ws; getline(cin, custName[customerCount]);
    

    do {
        custAge[customerCount] = getValidInt("Enter Age (1 to 120): ");
        if (custAge[customerCount] < 1 || custAge[customerCount] > 120) {
            cout << "Invalid Age! Please enter a realistic age between 1 and 120.\n";
        }
    } while (custAge[customerCount] < 1 || custAge[customerCount] > 120);

    cout << "Enter Gender: ";
    cin >> ws; getline(cin, custGender[customerCount]);
    
    
    do {
        cout << "Enter Blood Group Needed (e.g., A+, O-): ";
        cin >> ws; getline(cin, custBlood[customerCount]);
        if (!isValidBloodGroup(custBlood[customerCount])) {
            cout << "Invalid Blood Group! Please enter a standard format.\n";
        }
    } while (!isValidBloodGroup(custBlood[customerCount]));

    cout << "Enter City: ";
    getline(cin, custCity[customerCount]);
    
    
    do {
        cout << "Enter Phone (11 digits): ";
        getline(cin, custPhone[customerCount]);
        if (!isValidPhone(custPhone[customerCount])) {
            cout << "Invalid Phone Number! Must be exactly 11 digits without letters.\n";
        }
    } while (!isValidPhone(custPhone[customerCount]));
    
    customerCount++;
    cout << "Customer registered successfully!\n";
}


void viewCustomers() {
    cout << "\n--- All Customers Record ---\n";
    if (customerCount == 0) {
        cout << "No customers found.\n";
        return;
    }
    for (int i = 0; i < customerCount; i++) {
        cout << "ID: " << custID[i] << " | Name: " << custName[i] 
             << " | Needed Blood: " << custBlood[i] << " | Phone: " << custPhone[i] 
             << " | City: " << custCity[i] << endl;
    }
}


void searchCustomer() {
    bool found = false;
    cout << "\n--- Search Customer ---\n";
    int id = getValidInt("Enter Customer ID: ");

    for (int i = 0; i < customerCount; i++) {
        if (custID[i] == id) {
            cout << "Customer Found!\n";
            cout << "Name: " << custName[i] << "\nBlood Needed: " << custBlood[i] << "\nPhone: " << custPhone[i] << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Customer not found.\n";
    }
}


void realTimeMatching() {
    string reqBlood, reqCity;
    bool found = false;
    
    cout << "\n--- Real-Time Blood Matching ---\n";
    cout << "Enter Required Blood Group: ";
    cin >> ws; getline(cin, reqBlood);
    cout << "Enter City: ";
    getline(cin, reqCity);
    reqCity = toLowerCase(trimSpace(reqCity)); 

    cout << "\n--- Matching Available Donors ---\n";
    for (int i = 0; i < donorCount; i++) {
        if (donorBlood[i] == reqBlood && donorCity[i] == reqCity && donorAvailability[i] == "YES") {
            cout << "Donor ID: " << donorID[i] << " | Name: " << donorName[i] << " | Phone: " << donorPhone[i] << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "No Matching Donor Found in " << reqCity << ".\n";
    }
}

void bloodDonation() {
    bool found = false;
    cout << "\n--- Process Blood Donation ---\n";
    int id = getValidInt("Enter Donor ID who is donating today: ");

    for (int i = 0; i < donorCount; i++) {
        if (donorID[i] == id) {
            if (donorAvailability[i] == "YES") {
                donorAvailability[i] = "NO";
                donorDays[i] = 0;
                cout << "Donation successful! Donor is now marked unavailable for 90 days.\n";
            } else {
                cout << "Donor is not available to donate yet (needs 90 days). Current days: " << donorDays[i] << "\n";
            }
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Donor ID not found.\n";
    }
}

void updateDonationDays() {
    for (int i = 0; i < donorCount; i++) {
        donorDays[i] = donorDays[i] + 1;
        if (donorDays[i] >= 90) {
            donorAvailability[i] = "YES";
        }
    }
}

void statistics() {
    int available = 0, unavailable = 0;
    
    for (int i = 0; i < donorCount; i++) {
        if (donorAvailability[i] == "YES") {
            available++;
        } else {
            unavailable++;
        }
    }

    cout << "\n--- SYSTEM STATISTICS ---\n";
    cout << "Total Donors: " << donorCount << endl;
    cout << "Available Donors: " << available << endl;
    cout << "Unavailable Donors: " << unavailable << endl;
    cout << "Total Customers: " << customerCount << endl;
}

void saveData() {
    saveDonors();
    saveCustomers();
    cout << "All data saved successfully to files.\n";
}

void saveDonors() {
    ofstream file("donors.txt");
    for (int i = 0; i < donorCount; i++) {
        file << donorID[i] << endl;
        file << donorName[i] << endl;
        file << donorAge[i] << endl;
        file << donorGender[i] << endl;
        file << donorBlood[i] << endl;
        file << donorCity[i] << endl;
        file << donorPhone[i] << endl;
        file << donorDays[i] << endl;
        file << donorAvailability[i] << endl;
    }
    file.close();
}

void loadDonors() {
    ifstream file("donors.txt");
    donorCount = 0;
    while (file >> donorID[donorCount]) {
        file >> ws; getline(file, donorName[donorCount]);
        file >> donorAge[donorCount];
        file >> ws; getline(file, donorGender[donorCount]);
        getline(file, donorBlood[donorCount]);
        getline(file, donorCity[donorCount]);
        donorCity[donorCount] = toLowerCase(trimSpace(donorCity[donorCount])); // purana data bhi normalize ho jaye
        getline(file, donorPhone[donorCount]);
        file >> donorDays[donorCount];
        file >> ws; getline(file, donorAvailability[donorCount]);
        donorCount++;
    }
    file.close();
}

void saveCustomers() {
    ofstream file("customers.txt");
    for (int i = 0; i < customerCount; i++) {
        file << custID[i] << endl;
        file << custName[i] << endl;
        file << custAge[i] << endl;
        file << custGender[i] << endl;
        file << custBlood[i] << endl;
        file << custCity[i] << endl;
        file << custPhone[i] << endl;
    }
    file.close();
}

void loadCustomers() {
    ifstream file("customers.txt");
    customerCount = 0;
    while (file >> custID[customerCount]) {
        file >> ws; getline(file, custName[customerCount]);
        file >> custAge[customerCount];
        file >> ws; getline(file, custGender[customerCount]);
        getline(file, custBlood[customerCount]);
        getline(file, custCity[customerCount]);
        getline(file, custPhone[customerCount]);
        customerCount++;
    }
    file.close();
}
