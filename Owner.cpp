#include "Owner.h"

using namespace std;

Owner::Owner() {
    name = "";
    phone = "";
    address = "";
}

Owner::Owner(const string& Iname, const string& Iphone) {
    name = Iname;
    phone = Iphone;
    address = "";
}

Owner::Owner(const string& Iname,
             const string& Iphone,
             const string& Iaddress) {
    name = Iname;
    phone = Iphone;
    address = Iaddress;
}

string Owner::getName() const { return name; }
string Owner::getPhone() const { return phone; }
string Owner::getAddress() const { return address; }

const vector<Pet>& Owner::getPets() const { return pets; }
vector<Pet>& Owner::getPets() { return pets; }

void Owner::setName(const string& newName) {
    if (!newName.empty()) {
        name = newName;
    }
}

void Owner::setPhone(const string& newPhone) {
    if (!newPhone.empty()) {
        phone = newPhone;
    }
}

void Owner::setAddress(const string& newAddress) {
    address = newAddress;
}

void Owner::addPet(const Pet& pet) {
    pets.push_back(pet);
}

bool Owner::removePetByMicrochip(const string& microchip) {
    for (size_t i = 0; i < pets.size(); ++i) {
        if (pets[i].getMicrochip() == microchip) {
            pets.erase(pets.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

ostream& operator<<(ostream& os, const Owner& owner) {
    os << "=== Owner ===\n"
       << "Name: " << owner.name << "\n"
       << "Phone: " << owner.phone << "\n"
       << "Address: " << owner.address << "\n"
       << "Pets Count: " << owner.pets.size();
    return os;
}
