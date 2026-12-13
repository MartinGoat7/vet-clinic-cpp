#ifndef OWNER_H_INCLUDED
#define OWNER_H_INCLUDED

#include <string>
#include <vector>
#include <iostream>
#include "Pet.h"

class Owner {
private:
    std::string name;
    std::string phone;
    std::string address;
    std::vector<Pet> pets;

public:
    Owner();
    Owner(const std::string& name,
          const std::string& phone);
    Owner(const std::string& name,
          const std::string& phone,
          const std::string& address);

    std::string getName() const;
    std::string getPhone() const;
    std::string getAddress() const;
    const std::vector<Pet>& getPets() const;
    std::vector<Pet>& getPets();

    void setName(const std::string& name);
    void setPhone(const std::string& phone);
    void setAddress(const std::string& address);

    void addPet(const Pet& pet);
    bool removePetByMicrochip(const std::string& microchip);

    friend std::ostream& operator<<(std::ostream& os, const Owner& owner);
};

#endif // OWNER_H_INCLUDED
