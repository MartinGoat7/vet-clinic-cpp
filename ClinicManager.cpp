#include "ClinicManager.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>

using namespace std;

ClinicManager::ClinicManager() {
    owners.clear();
}

bool ClinicManager::isMicrochipUnique(const string& microchip) const {
    if (microchip.empty()) {
        return false;
    }

    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            if (ownerPets[j].getMicrochip() == microchip) {
                return false;
            }
        }
    }
    return true;
}

bool ClinicManager::isPhoneUnique(const string& phone) const {
    if (phone.empty()) {
        return false;
    }

    for (size_t i = 0; i < owners.size(); ++i) {
        if (owners[i].getPhone() == phone) {
            return false;
        }
    }
    return true;
}

bool ClinicManager::isValidDate(const string& date) const {
    if (date.size() != 10) {
        return false;
    }
    if (date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }

    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }
    return true;
}


bool ClinicManager::addOwner(const Owner& owner) {
    if (owner.getName().empty() || !isPhoneUnique(owner.getPhone())) {
        return false;
    }
    owners.push_back(owner);
    return true;
}

bool ClinicManager::editOwner(const string& phone, const string& newName, const string& newAddress) {
    Owner* owner = findOwnerByPhone(phone);
    if (owner == nullptr) {
        return false;
    }
    if (!newName.empty()) {
        owner->setName(newName);
    }
    owner->setAddress(newAddress);
    return true;
}

bool ClinicManager::removeOwner(const string& phone) {
    vector<Owner>::iterator it = find_if(owners.begin(), owners.end(),
        [&phone](const Owner& o) {
            return o.getPhone() == phone;
        });

    if (it == owners.end()) {
        return false;
    }
    owners.erase(it);
    return true;
}

Owner* ClinicManager::findOwnerByPhone(const string& phone) {
    vector<Owner>::iterator it = find_if(owners.begin(), owners.end(),
        [&phone](const Owner& o) {
            return o.getPhone() == phone;
        });

    if (it == owners.end()) {
        return nullptr;
    }
    return &(*it);
}

vector<Owner*> ClinicManager::findOwnersByName(const string& namePart) {
    vector<Owner*> result;
    for (size_t i = 0; i < owners.size(); ++i) {
        if (owners[i].getName().find(namePart) != string::npos) {
            result.push_back(&owners[i]);
        }
    }
    return result;
}


bool ClinicManager::addPetToOwner(const string& ownerPhone, const Pet& pet) {
    Owner* owner = findOwnerByPhone(ownerPhone);
    if (owner == nullptr) {
        return false;
    }
    if (pet.getName().empty() || pet.getSpecies().empty() || pet.getAge() < 0) {
        return false;
    }
    if (!isMicrochipUnique(pet.getMicrochip())) {
        return false;
    }

    Pet copyPet = pet;
    copyPet.setOwnerPhone(ownerPhone);
    owner->addPet(copyPet);
    return true;
}

bool ClinicManager::editPet(const string& microchip,
                            const string& newName,
                            const string& newSpecies,
                            const string& newBreed,
                            int newAge,
                            const string& newHistory) {
    Pet* pet = findPetByMicrochip(microchip);
    if (pet == nullptr || newAge < 0) {
        return false;
    }
    if (!newName.empty()) {
        pet->setName(newName);
    }
    if (!newSpecies.empty()) {
        pet->setSpecies(newSpecies);
    }
    pet->setBreed(newBreed);
    pet->setAge(newAge);
    pet->setMedicalHistory(newHistory);
    return true;
}

bool ClinicManager::removePet(const string& microchip) {
    for (size_t i = 0; i < owners.size(); ++i) {
        if (owners[i].removePetByMicrochip(microchip)) {
            return true;
        }
    }
    return false;
}

Pet* ClinicManager::findPetByMicrochip(const string& microchip) {
    for (size_t i = 0; i < owners.size(); ++i) {
        vector<Pet>& ownerPets = owners[i].getPets();
        vector<Pet>::iterator it = find_if(ownerPets.begin(), ownerPets.end(),
            [&microchip](const Pet& p) {
                return p.getMicrochip() == microchip;
            });

        if (it != ownerPets.end()) {
            return &(*it);
        }
    }
    return nullptr;
}

vector<Pet*> ClinicManager::findPetsByName(const string& namePart) {
    vector<Pet*> result;
    for (size_t i = 0; i < owners.size(); ++i) {
        vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            if (ownerPets[j].getName().find(namePart) != string::npos) {
                result.push_back(&ownerPets[j]);
            }
        }
    }
    return result;
}


bool ClinicManager::addVisitToPet(const string& microchip, const Visit& visit) {
    Pet* pet = findPetByMicrochip(microchip);
    if (pet == nullptr) {
        return false;
    }
    if (!isValidDate(visit.getDate()) || visit.getDiagnosis().empty() || visit.getPrice() < 0.0) {
        return false;
    }

    Visit copyVisit = visit;
    copyVisit.setPetMicrochip(microchip);
    pet->addVisit(copyVisit);
    return true;
}

bool ClinicManager::editVisit(const string& microchip,
                              size_t visitIndex,
                              const string& newDate,
                              const string& newDiagnosis,
                              const string& newServices,
                              double newPrice,
                              const string& newTreatment) {
    Pet* pet = findPetByMicrochip(microchip);
    if (pet == nullptr) {
        return false;
    }

    vector<Visit>& visits = pet->getVisits();
    if (visitIndex >= visits.size() || !isValidDate(newDate) || newPrice < 0.0) {
        return false;
    }

    visits[visitIndex].setDate(newDate);
    if (!newDiagnosis.empty()) {
        visits[visitIndex].setDiagnosis(newDiagnosis);
    }
    visits[visitIndex].setServices(newServices);
    visits[visitIndex].setPrice(newPrice);
    visits[visitIndex].setTreatment(newTreatment);
    return true;
}

bool ClinicManager::removeVisit(const string& microchip, size_t visitIndex) {
    Pet* pet = findPetByMicrochip(microchip);
    if (pet == nullptr) {
        return false;
    }

    vector<Visit>& visits = pet->getVisits();
    if (visitIndex >= visits.size()) {
        return false;
    }

    visits.erase(visits.begin() + static_cast<long>(visitIndex));
    return true;
}


void ClinicManager::displayAllRecords() const {
    if (owners.empty()) {
        cout << "No clinic records found.\n";
        return;
    }

    for (size_t i = 0; i < owners.size(); ++i) {
        cout << "\n========================================\n";
        cout << owners[i] << "\n";

        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            cout << "  ------------------------------------\n";
            cout << "  " << ownerPets[j] << "\n";

            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                cout << "    [" << k << "] "
                     << petVisits[k].getDate() << " | "
                     << petVisits[k].getDiagnosis() << " | "
                     << petVisits[k].getPrice() << "\n";
            }
        }
    }
}


vector<Pet> ClinicManager::getAllPetsSortedByName() const {
    vector<Pet> allPets;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            allPets.push_back(ownerPets[j]);
        }
    }

    sort(allPets.begin(), allPets.end());
    return allPets;
}

vector<Pet> ClinicManager::getAllPetsSortedByAge() const {
    vector<Pet> allPets;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            allPets.push_back(ownerPets[j]);
        }
    }

    sort(allPets.begin(), allPets.end(),
        [](const Pet& a, const Pet& b) {
            return a.getAge() < b.getAge();
        });
    return allPets;
}

vector<Pet> ClinicManager::getAllPetsSortedByVisitsCount() const {
    vector<Pet> allPets;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            allPets.push_back(ownerPets[j]);
        }
    }

    sort(allPets.begin(), allPets.end(),
        [](const Pet& a, const Pet& b) {
            return a.getVisits().size() > b.getVisits().size();
        });
    return allPets;
}

void ClinicManager::reportVisitsByDate(const string& date) const {
    cout << "\n--- Visits on date: " << date << " ---\n";
    int count = 0;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                if (petVisits[k].getDate() == date) {
                    cout << petVisits[k] << "\n\n";
                    ++count;
                }
            }
        }
    }
    if (count == 0) {
        cout << "No visits found for this date.\n";
    }
}

void ClinicManager::reportVisitsByPeriod(const string& startDate, const string& endDate) const {
    cout << "\n--- Visits for period: " << startDate << " - " << endDate << " ---\n";
    int count = 0;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                const string& d = petVisits[k].getDate();
                if (d >= startDate && d <= endDate) {
                    cout << petVisits[k] << "\n\n";
                    ++count;
                }
            }
        }
    }
    if (count == 0) {
        cout << "No visits found for this period.\n";
    }
}

void ClinicManager::reportPetHistory(const string& microchip) const {
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            if (ownerPets[j].getMicrochip() == microchip) {
                cout << "\n--- Pet Medical History ---\n";
                cout << ownerPets[j] << "\n";
                const vector<Visit>& petVisits = ownerPets[j].getVisits();
                if (petVisits.empty()) {
                    cout << "No visits recorded.\n";
                } else {
                    for (size_t k = 0; k < petVisits.size(); ++k) {
                        cout << "\nVisit #" << k << ":\n" << petVisits[k] << "\n";
                    }
                }
                return;
            }
        }
    }
    cout << "Pet not found with microchip: " << microchip << "\n";
}

void ClinicManager::reportVisitsByDiagnosis(const string& diagnosisPart) const {
    cout << "\n--- Visits with diagnosis containing: \"" << diagnosisPart << "\" ---\n";
    int count = 0;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                if (petVisits[k].getDiagnosis().find(diagnosisPart) != string::npos) {
                    cout << petVisits[k] << "\n\n";
                    ++count;
                }
            }
        }
    }
    if (count == 0) {
        cout << "No visits found with matching diagnosis.\n";
    }
}

void ClinicManager::reportPetsWithoutVisits() const {
    cout << "\n--- Pets Without Visits ---\n";
    int count = 0;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            if (ownerPets[j].getVisits().empty()) {
                cout << ownerPets[j] << "\n\n";
                ++count;
            }
        }
    }
    if (count == 0) {
        cout << "Every pet has at least one visit.\n";
    }
}

double ClinicManager::calculateRevenueForDate(const string& date) const {
    double total = 0.0;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                if (petVisits[k].getDate() == date) {
                    total += petVisits[k].getPrice();
                }
            }
        }
    }
    return total;
}

double ClinicManager::calculateRevenueForPeriod(const string& startDate, const string& endDate) const {
    double total = 0.0;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                const string& d = petVisits[k].getDate();
                if (d >= startDate && d <= endDate) {
                    total += petVisits[k].getPrice();
                }
            }
        }
    }
    return total;
}

void ClinicManager::reportMostCommonDiagnoses() const {
    map<string, int> counts;
    for (size_t i = 0; i < owners.size(); ++i) {
        const vector<Pet>& ownerPets = owners[i].getPets();
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const vector<Visit>& petVisits = ownerPets[j].getVisits();
            for (size_t k = 0; k < petVisits.size(); ++k) {
                counts[petVisits[k].getDiagnosis()]++;
            }
        }
    }

    cout << "\n--- Most Common Diagnoses ---\n";
    if (counts.empty()) {
        cout << "No diagnosis data available.\n";
        return;
    }

    vector<pair<string, int>> sortedDiag(counts.begin(), counts.end());
    sort(sortedDiag.begin(), sortedDiag.end(),
        [](const pair<string, int>& a, const pair<string, int>& b) {
            return a.second > b.second;
        });

    for (size_t i = 0; i < sortedDiag.size(); ++i) {
        cout << (i + 1) << ". " << sortedDiag[i].first << " - " << sortedDiag[i].second << "\n";
    }
}

bool ClinicManager::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    out << owners.size() << "\n";
    for (size_t i = 0; i < owners.size(); ++i) {
        const Owner& o = owners[i];
        out << "OWNER|" << o.getName() << "|" << o.getPhone() << "|" << o.getAddress() << "\n";

        const vector<Pet>& ownerPets = o.getPets();
        out << ownerPets.size() << "\n";
        for (size_t j = 0; j < ownerPets.size(); ++j) {
            const Pet& p = ownerPets[j];
            out << "PET|" << p.getName() << "|" << p.getSpecies() << "|"
                << p.getBreed() << "|" << p.getAge() << "|"
                << p.getMicrochip() << "|" << p.getMedicalHistory() << "|"
                << p.getOwnerPhone() << "\n";

            const vector<Visit>& petVisits = p.getVisits();
            out << petVisits.size() << "\n";
            for (size_t k = 0; k < petVisits.size(); ++k) {
                const Visit& v = petVisits[k];
                out << "VISIT|" << v.getDate() << "|" << v.getDiagnosis() << "|"
                    << v.getServices() << "|" << v.getPrice() << "|"
                    << v.getTreatment() << "|" << v.getPetMicrochip() << "\n";
            }
        }
    }

    out.close();
    return true;
}


bool ClinicManager::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    owners.clear();
    string line;
    size_t ownersCount = 0;

    if (!getline(in, line)) {
        return false;
    }
    ownersCount = static_cast<size_t>(stoul(line));

    for (size_t i = 0; i < ownersCount; ++i) {
        if (!getline(in, line)) {
            return false;
        }
        stringstream ssOwner(line);
        string tag, name, phone, address;
        getline(ssOwner, tag, '|');
        getline(ssOwner, name, '|');
        getline(ssOwner, phone, '|');
        getline(ssOwner, address, '|');

        Owner owner(name, phone, address);

        if (!getline(in, line)) {
            return false;
        }
        size_t petsCount = static_cast<size_t>(stoul(line));

        for (size_t j = 0; j < petsCount; ++j) {
            if (!getline(in, line)) {
                return false;
            }
            stringstream ssPet(line);
            string pTag, pName, pSpecies, pBreed, pAgeStr, pChip, pHistory, pOwnerPhone;
            getline(ssPet, pTag, '|');
            getline(ssPet, pName, '|');
            getline(ssPet, pSpecies, '|');
            getline(ssPet, pBreed, '|');
            getline(ssPet, pAgeStr, '|');
            getline(ssPet, pChip, '|');
            getline(ssPet, pHistory, '|');
            getline(ssPet, pOwnerPhone, '|');

            int pAge = pAgeStr.empty() ? 0 : stoi(pAgeStr);
            Pet pet(pName, pSpecies, pBreed, pAge, pChip, pHistory, pOwnerPhone);

            if (!getline(in, line)) {
                return false;
            }
            size_t visitsCount = static_cast<size_t>(stoul(line));

            for (size_t k = 0; k < visitsCount; ++k) {
                if (!getline(in, line)) {
                    return false;
                }
                stringstream ssVisit(line);
                string vTag, vDate, vDiag, vServ, vPriceStr, vTreat, vChip;
                getline(ssVisit, vTag, '|');
                getline(ssVisit, vDate, '|');
                getline(ssVisit, vDiag, '|');
                getline(ssVisit, vServ, '|');
                getline(ssVisit, vPriceStr, '|');
                getline(ssVisit, vTreat, '|');
                getline(ssVisit, vChip, '|');

                double vPrice = vPriceStr.empty() ? 0.0 : stod(vPriceStr);
                Visit visit(vDate, vDiag, vServ, vPrice, vTreat, vChip);
                pet.addVisit(visit);
            }

            owner.addPet(pet);
        }

        owners.push_back(owner);
    }

    in.close();
    return true;
}


void ClinicManager::seedSampleData() {
    owners.clear();

    Owner o1("Ivan Petrov", "0888123456", "Sofia, Lozenets");
    Pet p1("Rex", "Dog", "German Shepherd", 4, "CHIP001", "Annual vaccines up to date", "0888123456");
    p1.addVisit(Visit("2026-10-12", "Vaccination", "Rabies + DHPPi", 65.0, "None", "CHIP001"));
    p1.addVisit(Visit("2026-11-20", "Ear infection", "Ear swab & cleaning", 45.0, "Antibiotic drops 7 days", "CHIP001"));

    Pet p2("Mimi", "Cat", "British Shorthair", 2, "CHIP002", "Indoor cat", "0888123456");

    o1.addPet(p1);
    o1.addPet(p2);

    Owner o2("Elena Dimitrova", "0899654321", "Sofia, Center");
    Pet p3("Bobi", "Dog", "Beagle", 6, "CHIP003", "Mild allergies", "0899654321");
    p3.addVisit(Visit("2026-11-28", "Allergic dermatitis", "Dermatological exam", 50.0, "Antihistamine + special shampoo", "CHIP003"));
    o2.addPet(p3);

    owners.push_back(o1);
    owners.push_back(o2);
}

