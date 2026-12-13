#include "ClinicManager.h"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

namespace {

const string DEFAULT_DATA_FILE = "clinic_data.txt";

void clearInvalidInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt, int minVal, int maxVal) {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            cout << "Invalid range. Enter a number between " << minVal << " and " << maxVal << ".\n";
        } else {
            cout << "Invalid input. Please enter a valid integer.\n";
            clearInvalidInput();
        }
    }
}

double readNonNegativeDouble(const string& prompt) {
    double value = 0.0;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= 0.0) {
                return value;
            }
            cout << "Value cannot be negative. Try again.\n";
        } else {
            cout << "Invalid input. Please enter a valid number.\n";
            clearInvalidInput();
        }
    }
}

string readLine(const string& prompt, bool allowEmpty = true) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (allowEmpty || !line.empty()) {
            return line;
        }
        cout << "This field cannot be empty. Please try again.\n";
    }
}

void printMainMenu() {
    cout << "\n================ VETERINARY CLINIC MANAGER ================\n";
    cout << " 1. Add owner\n";
    cout << " 2. Edit owner\n";
    cout << " 3. Remove owner\n";
    cout << " 4. Add pet to owner\n";
    cout << " 5. Edit pet\n";
    cout << " 6. Remove pet\n";
    cout << " 7. Add visit to pet\n";
    cout << " 8. Edit visit\n";
    cout << " 9. Remove visit\n";
    cout << "10. Find owner by phone / name\n";
    cout << "11. Find pet by microchip / name\n";
    cout << "12. Display all records\n";
    cout << "13. Sort pets (name / age / visits count)\n";
    cout << "14. Reports & revenue\n";
    cout << "15. Save data to file\n";
    cout << "16. Load data from file\n";
    cout << "17. Load sample data\n";
    cout << " 0. Exit\n";
    cout << "===========================================================\n";
}

void printPetsList(const vector<Pet>& pets, const string& title) {
    cout << "\n--- " << title << " ---\n";
    if (pets.empty()) {
        cout << "No pets found.\n";
        return;
    }
    for (size_t i = 0; i < pets.size(); ++i) {
        cout << "\n[" << i << "]\n" << pets[i] << "\n";
    }
}

void handleFindOwner(ClinicManager& manager) {
    cout << "1. By phone\n2. By name\n";
    int mode = readInt("Choose search mode (1-2): ", 1, 2);
    if (mode == 1) {
        string phone = readLine("Enter owner phone: ", false);
        Owner* owner = manager.findOwnerByPhone(phone);
        if (owner == nullptr) {
            cout << "Owner not found.\n";
        } else {
            cout << "\n" << *owner << "\n";
        }
    } else {
        string namePart = readLine("Enter name or part of name: ", false);
        vector<Owner*> matches = manager.findOwnersByName(namePart);
        if (matches.empty()) {
            cout << "No matching owners found.\n";
        } else {
            for (size_t i = 0; i < matches.size(); ++i) {
                cout << "\n[" << i << "]\n" << *matches[i] << "\n";
            }
        }
    }
}

void handleFindPet(ClinicManager& manager) {
    cout << "1. By microchip\n2. By name\n";
    int mode = readInt("Choose search mode (1-2): ", 1, 2);
    if (mode == 1) {
        string chip = readLine("Enter pet microchip: ", false);
        Pet* pet = manager.findPetByMicrochip(chip);
        if (pet == nullptr) {
            cout << "Pet not found.\n";
        } else {
            cout << "\n" << *pet << "\n";
        }
    } else {
        string namePart = readLine("Enter pet name or part of name: ", false);
        vector<Pet*> matches = manager.findPetsByName(namePart);
        if (matches.empty()) {
            cout << "No matching pets found.\n";
        } else {
            for (size_t i = 0; i < matches.size(); ++i) {
                cout << "\n[" << i << "]\n" << *matches[i] << "\n";
            }
        }
    }
}

void handleSortPets(const ClinicManager& manager) {
    cout << "1. By name\n2. By age\n3. By visits count\n";
    int mode = readInt("Choose sorting criterion (1-3): ", 1, 3);
    if (mode == 1) {
        printPetsList(manager.getAllPetsSortedByName(), "Pets Sorted by Name");
    } else if (mode == 2) {
        printPetsList(manager.getAllPetsSortedByAge(), "Pets Sorted by Age");
    } else {
        printPetsList(manager.getAllPetsSortedByVisitsCount(), "Pets Sorted by Visits Count");
    }
}

void handleReports(const ClinicManager& manager) {
    cout << "\n--- Reports & Revenue ---\n";
    cout << "1. Visits by date\n";
    cout << "2. Visits by period\n";
    cout << "3. Pet medical history\n";
    cout << "4. Visits by diagnosis\n";
    cout << "5. Pets without visits\n";
    cout << "6. Revenue for date\n";
    cout << "7. Revenue for period\n";
    cout << "8. Most common diagnoses\n";

    int choice = readInt("Select report (1-8): ", 1, 8);
    switch (choice) {
        case 1: {
            string date = readLine("Enter date (YYYY-MM-DD): ", false);
            manager.reportVisitsByDate(date);
            break;
        }
        case 2: {
            string startDate = readLine("Enter start date (YYYY-MM-DD): ", false);
            string endDate = readLine("Enter end date (YYYY-MM-DD): ", false);
            manager.reportVisitsByPeriod(startDate, endDate);
            break;
        }
        case 3: {
            string chip = readLine("Enter pet microchip: ", false);
            manager.reportPetHistory(chip);
            break;
        }
        case 4: {
            string diag = readLine("Enter diagnosis keyword: ", false);
            manager.reportVisitsByDiagnosis(diag);
            break;
        }
        case 5: {
            manager.reportPetsWithoutVisits();
            break;
        }
        case 6: {
            string date = readLine("Enter date (YYYY-MM-DD): ", false);
            cout << "Total revenue on " << date << ": "
                 << manager.calculateRevenueForDate(date) << "\n";
            break;
        }
        case 7: {
            string startDate = readLine("Enter start date (YYYY-MM-DD): ", false);
            string endDate = readLine("Enter end date (YYYY-MM-DD): ", false);
            cout << "Total revenue (" << startDate << " to " << endDate << "): "
                 << manager.calculateRevenueForPeriod(startDate, endDate) << "\n";
            break;
        }
        case 8: {
            manager.reportMostCommonDiagnoses();
            break;
        }
        default:
            break;
    }
}

} // namespace

int main() {
    ClinicManager manager;

    if (!manager.loadFromFile(DEFAULT_DATA_FILE)) {
        manager.seedSampleData();
    }

    int choice = -1;
    while (true) {
        printMainMenu();
        choice = readInt("Enter your choice (0-17): ", 0, 17);

        switch (choice) {
            case 1: {
                string name = readLine("Owner name: ", false);
                string phone = readLine("Phone number: ", false);
                string address = readLine("Address: ", true);
                Owner owner(name, phone, address);
                if (manager.addOwner(owner)) {
                    cout << "Owner added successfully.\n";
                } else {
                    cout << "Failed to add owner (empty name or duplicate/empty phone).\n";
                }
                break;
            }
            case 2: {
                string phone = readLine("Existing owner phone: ", false);
                string newName = readLine("New name (leave empty to keep current): ", true);
                string newAddress = readLine("New address: ", true);
                if (manager.editOwner(phone, newName, newAddress)) {
                    cout << "Owner updated.\n";
                } else {
                    cout << "Owner not found.\n";
                }
                break;
            }
            case 3: {
                string phone = readLine("Owner phone to remove: ", false);
                if (manager.removeOwner(phone)) {
                    cout << "Owner removed.\n";
                } else {
                    cout << "Owner not found.\n";
                }
                break;
            }
            case 4: {
                string ownerPhone = readLine("Owner phone: ", false);
                string name = readLine("Pet name: ", false);
                string species = readLine("Species (Dog, Cat, Bird...): ", false);
                string breed = readLine("Breed: ", true);
                int age = readInt("Age (years): ", 0, 150);
                string chip = readLine("Microchip ID: ", false);
                string history = readLine("Medical history: ", true);

                Pet pet(name, species, breed, age, chip, history, ownerPhone);
                if (manager.addPetToOwner(ownerPhone, pet)) {
                    cout << "Pet added successfully.\n";
                } else {
                    cout << "Failed to add pet (check owner phone, fields, or unique microchip).\n";
                }
                break;
            }
            case 5: {
                string chip = readLine("Pet microchip to edit: ", false);
                string name = readLine("New name (leave empty to keep): ", true);
                string species = readLine("New species (leave empty to keep): ", true);
                string breed = readLine("New breed: ", true);
                int age = readInt("New age (years): ", 0, 150);
                string history = readLine("New medical history: ", true);

                if (manager.editPet(chip, name, species, breed, age, history)) {
                    cout << "Pet updated.\n";
                } else {
                    cout << "Pet not found or invalid data.\n";
                }
                break;
            }
            case 6: {
                string chip = readLine("Pet microchip to remove: ", false);
                if (manager.removePet(chip)) {
                    cout << "Pet removed.\n";
                } else {
                    cout << "Pet not found.\n";
                }
                break;
            }
            case 7: {
                string chip = readLine("Pet microchip: ", false);
                string date = readLine("Visit date (YYYY-MM-DD): ", false);
                string diagnosis = readLine("Diagnosis: ", false);
                string services = readLine("Services performed: ", true);
                double price = readNonNegativeDouble("Price: ");
                string treatment = readLine("Prescribed treatment: ", true);

                Visit visit(date, diagnosis, services, price, treatment, chip);
                if (manager.addVisitToPet(chip, visit)) {
                    cout << "Visit recorded.\n";
                } else {
                    cout << "Failed to add visit (check microchip, date format, diagnosis, or price).\n";
                }
                break;
            }
            case 8: {
                string chip = readLine("Pet microchip: ", false);
                int idx = readInt("Visit index to edit (0-based): ", 0, 100000);
                string date = readLine("New date (YYYY-MM-DD): ", false);
                string diagnosis = readLine("New diagnosis (leave empty to keep): ", true);
                string services = readLine("New services: ", true);
                double price = readNonNegativeDouble("New price: ");
                string treatment = readLine("New treatment: ", true);

                if (manager.editVisit(chip, static_cast<size_t>(idx), date, diagnosis, services, price, treatment)) {
                    cout << "Visit updated.\n";
                } else {
                    cout << "Failed to update visit (check microchip, index, date, or price).\n";
                }
                break;
            }
            case 9: {
                string chip = readLine("Pet microchip: ", false);
                int idx = readInt("Visit index to remove (0-based): ", 0, 100000);
                if (manager.removeVisit(chip, static_cast<size_t>(idx))) {
                    cout << "Visit removed.\n";
                } else {
                    cout << "Failed to remove visit.\n";
                }
                break;
            }
            case 10:
                handleFindOwner(manager);
                break;
            case 11:
                handleFindPet(manager);
                break;
            case 12:
                manager.displayAllRecords();
                break;
            case 13:
                handleSortPets(manager);
                break;
            case 14:
                handleReports(manager);
                break;
            case 15: {
                string filename = readLine("Filename (default: " + DEFAULT_DATA_FILE + "): ", true);
                if (filename.empty()) {
                    filename = DEFAULT_DATA_FILE;
                }
                if (manager.saveToFile(filename)) {
                    cout << "Saved to " << filename << ".\n";
                } else {
                    cout << "Error saving file.\n";
                }
                break;
            }
            case 16: {
                string filename = readLine("Filename (default: " + DEFAULT_DATA_FILE + "): ", true);
                if (filename.empty()) {
                    filename = DEFAULT_DATA_FILE;
                }
                if (manager.loadFromFile(filename)) {
                    cout << "Loaded from " << filename << ".\n";
                } else {
                    cout << "Error loading file.\n";
                }
                break;
            }
            case 17:
                manager.seedSampleData();
                cout << "Sample data loaded.\n";
                break;
            case 0:
                manager.saveToFile(DEFAULT_DATA_FILE);
                cout << "Data saved to " << DEFAULT_DATA_FILE << ". Goodbye!\n";
                return 0;
            default:
                break;
        }
    }
}
