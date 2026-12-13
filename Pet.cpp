#include "Pet.h"

using namespace std;

Pet::Pet(){
    name = "";
    species = "";
    breed = "";
    age = 0;
    microchip = "";
    medicalHistory = "";
    ownerPhone = "";
}

Pet::Pet(const string& Iname,
         const string& Ispecies,
         int Iage,
         const string& Imicrochip) {
    name = Iname;
    species = Ispecies;
    if (Iage>0){
        age = Iage;
    } else {age = 0; }
    microchip = Imicrochip;

    breed = "";
    medicalHistory = "";
    ownerPhone = "";
}

Pet::Pet(const string& Iname,
         const string& Ispecies,
         const string& Ibreed,
         int Iage,
         const string& Imicrochip,
         const string& ImedicalHistory,
         const string& IownerPhone) {
    name = Iname;
    species = Ispecies;
    breed = Ibreed;
    if (Iage >= 0) {
        age = Iage;
    } else {age = 0; }
    microchip = Imicrochip;
    medicalHistory = ImedicalHistory;
    ownerPhone = IownerPhone;
}

string Pet::getName() const { return name; }
string Pet::getSpecies() const { return species; }
string Pet::getBreed() const { return breed; }
int Pet::getAge() const { return age; }
string Pet::getMicrochip() const { return microchip; }
string Pet::getMedicalHistory() const { return medicalHistory; }
string Pet::getOwnerPhone() const { return ownerPhone; }

const vector<Visit>& Pet::getVisits() const { return visits; }
vector<Visit>& Pet::getVisits() { return visits; }

void Pet::setName(const string& newName) {
    if (!newName.empty()) {
        name = newName;
    }
}

void Pet::setSpecies(const string& newSpecies) {
    if (!newSpecies.empty()) {
        species = newSpecies;
    }
}

void Pet::setBreed(const string& newBreed) {
    breed = newBreed;
}

void Pet::setAge(int newAge) {
    if (newAge >= 0) {
        age = newAge;
    }
}

void Pet::setMicrochip(const string& newMicrochip) {
    if (!newMicrochip.empty()) {
        microchip = newMicrochip;
    }
}

void Pet::setMedicalHistory(const string& newHistory) {
    medicalHistory = newHistory;
}

void Pet::setOwnerPhone(const string& newOwnerPhone) {
    if (!newOwnerPhone.empty()) {
        ownerPhone = newOwnerPhone;
    }
}

void Pet::addVisit(const Visit& visit) {
    visits.push_back(visit);
}


bool Pet::operator<(const Pet& other) const {
    return name < other.name;
}

ostream& operator<<(ostream& os, const Pet& pet) {
    os << "=== Pet Card ===\n"
       << "Name: " << pet.name << "\n"
       << "Species: " << pet.species << " | Breed: " << pet.breed << "\n"
       << "Age: " << pet.age << " | Microchip: " << pet.microchip << "\n"
       << "Owner Phone: " << pet.ownerPhone << "\n"
       << "Medical History: " << pet.medicalHistory << "\n"
       << "Visits Count: " << pet.visits.size();
    return os;
}
